"""fcarm.py DUMPDIR OUTDIR [--match=N] [--j=3]: a replay's matches on the PC's build and on the MiSTer's under qemu, which
must run alike: every byte of what fcstat.py dumps (the fighters, the clock, the numbers, the switches, the camera) the
same in every game frame, but for pointers into each program. A PC and a MiSTer play each other online, so a difference
here is a desync there: a shot off the screen's left end stayed out on the ARM (port/data/arm_u32.tsv).

FCR_BUILD: the PC's build (its rounding the MiSTer's: CVSPRO_FMAC on); FCR_ARM: the MiSTer's (build-mister: cvspro
unstripped, arc.o or the game's own); FCR_ARMNM: an nm that reads it. The docker image cvspro-mister-qemu and the stub libGL
(OUTDIR/libpndstub.so, made here) are tools/maint/mister_qemu_gates.sh's.
"""
import os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import fcstat, syms

PORT = os.path.dirname(os.path.dirname(HERE)).replace("\\", "/")
ARM = os.environ.get("FCR_ARM", PORT + "/build-mister")
ARM_NM = os.environ.get("FCR_ARMNM", "C:/devkitPro/devkitARM/bin/arm-none-eabi-nm.exe")
IMAGE = "cvspro-mister-qemu"
WORDS = [n for n, _ in fcstat.DUMP]


def docker(args, **kw):
    return subprocess.run(["docker", "run", "--rm"] + args, env=dict(os.environ, MSYS_NO_PATHCONV="1"), **kw)


def program(symbols):
    """the addresses a program's own pointers fall in"""
    a = sorted(symbols.port.values())
    return a[0], a[-1] + 0x10000


def run_arm(text, out, symbols):
    os.makedirs(out, exist_ok=True)
    open(out + "/script.txt", "w", newline="\n").write(text)
    rom = os.path.abspath(os.environ["CVSPRO_ROM"]).replace("\\", "/")
    env = {"QEMU_LD_PREFIX": "/usr/arm-linux-gnueabihf", "CVSPRO_LIBGL": "/stub/libpndstub.so", "CVSPRO_CLOCK": "946684800",
           "CVSPRO_HUNT": "/w/script.txt", "CVSPRO_FREEPLAY": "1", "CVSPRO_FRAMES": "200000", "CVSPRO_SOUND": "0",
           "CVSPRO_HUNT_SYMS": ",".join("%s=0x%X" % (n, symbols.port[n]) for n in fcstat.NAMES),
           "CVSPRO_HUNT_DUMP": ",".join("%s:0x%X" % d for d in fcstat.DUMP), "CVSPRO_HUNT_TRACE": "/w/trace.bin"}
    args = [x for k, v in env.items() for x in ("-e", k + "=" + v)]
    with open(out + "/run.log", "w") as log:
        # timeout in the container: qemu's other threads outlive a crash of the game's
        return docker(["-v", ARM + ":/exe:ro", "-v", os.path.dirname(rom) + ":/rom:ro", "-v", os.path.dirname(out) + ":/stub:ro",
                       "-v", out + ":/w", "-w", "/w"] + args + [IMAGE, "timeout", "-s", "KILL", "900", "qemu-arm", "/exe/cvspro",
                       fcstat.game.GAME["flag"], "/rom/" + os.path.basename(rom)], stdout=log, stderr=subprocess.STDOUT).returncode


def compare(a, b, pa, pb):
    """the first game frame that differs, and its words"""
    for t in range(min(len(a), len(b))):
        d = []
        for n in WORDS:
            x, y = a[t][n], b[t][n]
            if x == y:
                continue
            for o in range(0, len(x), 4):
                u, v = int.from_bytes(x[o:o + 4], "little"), int.from_bytes(y[o:o + 4], "little")
                if u != v and not (pa[0] <= u < pa[1] and pb[0] <= v < pb[1]):
                    d.append("%s+%03X: pc %08X arm %08X" % (n, o, u, v))
        if d:
            return t, d
    return None


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    opts = dict(a[2:].split("=", 1) for a in sys.argv[1:] if a.startswith("--") and "=" in a)
    out = os.path.abspath(args[1]).replace("\\", "/")
    os.makedirs(out, exist_ok=True)
    exe = os.path.join(fcstat.BUILD, "cvspro.exe")
    fcstat.set_up(exe)
    pc = fcstat.SYMS
    syms.NM = ARM_NM
    arm = syms.Symbols(fcstat.DECOMP, ARM + "/cvspro", ARM + "/" + fcstat.game.GAME["obj"])
    docker(["-v", PORT + "/tools/maint:/src:ro", "-v", out + ":/out", IMAGE, "arm-linux-gnueabihf-gcc", "-O1", "-shared", "-fPIC",
            "-o", "/out/libpndstub.so", "/src/pndstub.c"], check=True)
    matches = fcstat.read_matches(args[0], int(opts["match"]) if "match" in opts else None)
    lag = int(opts.get("lag", 2))
    texts = [fcstat.script(m, lag) for m in matches]
    fcstat.SYMS = arm
    arm_texts = [fcstat.script(m, lag) for m in matches]
    fcstat.SYMS = pc
    bad = 0

    def one(k):
        d = "%s/match_%d" % (out, matches[k].n)
        fcstat.run_port(texts[k], d + "_pc", exe)
        code = run_arm(arm_texts[k], d + "_arm", arm)
        a, b = fcstat.port_frames(d + "_pc/trace.bin"), fcstat.port_frames(d + "_arm/trace.bin")
        return matches[k], code, a, b, compare(a, b, program(pc), program(arm))

    with ThreadPoolExecutor(int(opts.get("j", 3))) as pool:
        for m, code, a, b, first in pool.map(one, range(len(matches))):
            # a round that ended otherwise than the recording's (it was made with the emulator's rounding) leaves the next
            # one's state for fighters that aren't there: both may stop at it, at the same frame
            both = code != 0 and "crash:" in open("%s/match_%d_pc/run.log" % (out, m.n), errors="replace").read()
            if first is None and len(a) == len(b) and (code == 0 or both):
                print("match %d stage %d: alike for %d game frames%s" % (m.n, m.stage, len(a),
                      ", where the recording no longer fits either" if both else ""))
                for side in ("pc", "arm"):      # up to 500 MB a replay: kept only where the two differ
                    os.remove("%s/match_%d_%s/trace.bin" % (out, m.n, side))
                continue
            bad += 1
            print("match %d stage %d: pc %d game frames, arm %d (exit %d)" % (m.n, m.stage, len(a), len(b), code))
            if first is not None:
                print("  first differs at game frame %d: %s" % (first[0], "; ".join(first[1][:6])))
            sys.stdout.flush()
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
