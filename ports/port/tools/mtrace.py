"""Reads a memory trace (port/sys/mem_trace.c) and says what rollback's smallest state is, name by name.

  mtrace.py DIR EXE SYMBOLS [DIR...]   (Python 3)
  mtrace.py game EXE                   the game's code for CVSPRO_MTRACE_GAME (the build's programs beside EXE)
  mtrace.py names OUT DIR SYMS [DIR SYMS]...  the state list for CVSPRO_STATE_MIN, from each program's merged trace
                                       (DIR's ranges_undo.txt and drawn.txt, made with MTRACE_NODRAW=1; SYMS: the
                                       traced build's gen/PROGRAM/state_syms.txt). OUT port/naomi/state_min.c writes
                                       the built-in list, one for both programs; port/naomi/state_min_cvs.c the
                                       original Capcom vs. SNK's, one for its four

DIR has the trace (mtrace.txt and mtrace_N.bin); more than one DIR is merged (a byte that's state in any run is
state). EXE is the traced build (its names, by nm). SYMBOLS is the decomp's symbols.txt, which names main RAM.

A byte is state when it was read before anything wrote it in some frame (live) and changed in some frame that
isn't a barrier. Writes in barrier frames (a file read) don't count: rollback never goes back past one.
Writes nm can't name go under the region with an offset.
Prints a summary and writes DIR/state.tsv (each name's state bytes), DIR/ranges.txt (the state's byte ranges,
gaps of MTRACE_GAP bytes (16) or less filled) and DIR/ranges_undo.txt: the same without main RAM, which the undo log
keeps, and with the live bytes that only file reads changed, so that a rollback can go back past a read.
MTRACE_NODRAW=1 (a trace from a CVSPRO_GAMEZ build, which marks what the game's drawing did) leaves out the bytes only
the drawing carries from frame to frame: written while drawing and never read outside it by the game's code before
it writes them. Frames run again undrawn (CVSPRO_RESIM_NODRAW) must neither keep nor compare those. The bytes kept
that the drawing writes too (a work's matrix, whose bytes another kind of work keeps its own data in) get "nosum"
lines in ranges_undo.txt: kept, but out of the checksum.
"""
import bisect
import os
import re
import subprocess
import sys
from collections import defaultdict

WF, LIVE_G, LIVE_H, WNB, CHNB, WANY, RANY, WB = 1, 2, 4, 8, 16, 32, 64, 128
P_DW, P_GLIVE = 0x01, 0x40          # mem_trace.c's drawing flags (mtrace_ph_N.bin)
NOSUM = {}                          # MTRACE_NODRAW: each region's bytes the drawing writes
NM = os.environ.get("NM", "C:/msys64/mingw32/bin/nm.exe")
OBJDUMP = os.environ.get("OBJDUMP_PE", "C:/msys64/mingw32/bin/objdump.exe")


def game_code(exe):
    """the programs' code in EXE, as offsets from mtrace_frame: each program's relocatable (arc.o and the rest,
    beside EXE in the build) placed by its first routine"""
    build = os.path.dirname(exe)
    names = defaultdict(list)
    frame = None
    for line in subprocess.run([NM, exe], capture_output=True, text=True, check=True).stdout.splitlines():
        f = line.split()
        if len(f) == 3 and f[1] in "tT":
            names[f[2]].append(int(f[0], 16))
            if f[2].lstrip("_") == "mtrace_frame":
                frame = int(f[0], 16)
    spans = []
    for o in ("arc", "test", "us", "dc", "cvs1", "cvs1test", "cvs1dc", "cvs1us", "cvs1eu"):
        path = os.path.join(build, o + ".o")
        if not os.path.exists(path):
            continue
        heads = subprocess.run([OBJDUMP, "-h", path], capture_output=True, text=True, check=True).stdout.splitlines()
        size = next(int(l.split()[2], 16) for l in heads if len(l.split()) > 2 and l.split()[1] == ".text")
        syms = []
        for line in subprocess.run([NM, path], capture_output=True, text=True, check=True).stdout.splitlines():
            f = line.split()
            if len(f) == 3 and f[1] in "tT" and not f[2].startswith((".", "__sub_")):
                syms.append((int(f[0], 16), f[2]))
        at, first = min(syms)
        spans += [(a - at, a - at + size) for a in names[first]]
    spans.sort()
    merged = []
    for lo, hi in spans:
        if merged and lo <= merged[-1][1]:
            merged[-1][1] = max(merged[-1][1], hi)
        else:
            merged.append([lo, hi])
    return ",".join("%X-%X" % (lo - frame, hi - frame) for lo, hi in merged)


# a byte of mtrace_ph_N.bin to 1 where the drawing wrote it, and to what is left of its flags (all, or all but the
# live ones, where only the drawing carries it)
DRAWN = bytes(1 if p & P_DW else 0 for p in range(256))
DROPPED = bytes(0xFF & ~(LIVE_G | LIVE_H) if p & P_DW and not p & P_GLIVE else 0xFF for p in range(256))


def both(a, b, op):
    """a and b, bytes of one length, put together by op (a million bytes in no time, which a loop over them isn't)"""
    return op(int.from_bytes(a, "little"), int.from_bytes(b, "little")).to_bytes(len(a), "little")


def merge(into, more):
    into[:] = both(into, more, int.__or__)


def read_trace(d):
    regions, named = [], []
    for line in open(os.path.join(d, "mtrace.txt")):
        f = line.split()
        if f[0] == "region":
            regions.append((int(f[1]), int(f[2], 16), int(f[3]), " ".join(f[4:])))
        elif f[0] == "named":
            named.append((int(f[1], 16), int(f[2]), " ".join(f[3:])))
    flags = {}
    nodraw = os.environ.get("MTRACE_NODRAW") == "1"
    for i, lo, n, name in regions:
        fl = bytearray(open(os.path.join(d, "mtrace_%d.bin" % i), "rb").read())
        if nodraw:
            ph = open(os.path.join(d, "mtrace_ph_%d.bin" % i), "rb").read()
            mask = NOSUM.setdefault(name, bytearray(len(ph)))
            merge(mask, ph.translate(DRAWN))
            fl = bytearray(both(fl, ph.translate(DROPPED), int.__and__))
        flags[name] = (lo, fl)
    return flags, named


def exe_names(exe, port_lo):
    """the exe's data names by address, moved to where the run had them"""
    out = subprocess.run([NM, "-n", exe], capture_output=True, text=True, check=True).stdout.splitlines()
    names = []
    for line in out:
        f = line.split()
        if len(f) == 3 and f[1] in "dDbBrR":
            names.append((int(f[0], 16), f[2].lstrip("_")))
    base = next(a for a, n in names if n == "host_span_data_begin")
    delta = port_lo - base
    return sorted((a + delta, n) for a, n in names)


def ram_names(path):
    names = {}
    for line in open(path):
        f = line.split()
        if len(f) >= 2:
            names.setdefault(int(f[0], 16) - 0x0C000000, f[1])
    return sorted(names.items())


def namer(table):
    addrs = [a for a, _ in table]

    def name(a):
        i = bisect.bisect_right(addrs, a) - 1
        if i < 0:
            return None, 0
        return table[i][1], a - table[i][0]
    return name


# the game's arrays (pl_work.h) whose every slot is alike: a slot holds any kind of work, so what the drawing writes in
# one it may write in any. How many slots: their size is not the same in both games
POOLS = {"Global_work": 300, "player_work": 2}

# a word of each slot that only the drawing reads, but the game writes: a pool work's model (obj). The Dreamcast's two
# languages show some names with other models, and may play each other
MODELS = {"Global_work": 0x78}
# and what is read from the two languages' own files, only to be drawn: the win quote's lines; and the queues of text to
# draw, which the drawing adds to as well
TEXTS = {"win_mes_tbl", "win_mes_lines", "str_cnt", "str2_cnt"}

# the buffers the game hands Sega's and CRI's libraries (the common textures, the sprites, the memory card's disk, the
# controllers, and the Dreamcast's streams and its disc's folders). The port's own libraries don't use them, so nothing
# ever reads or writes them
SCRATCH = {"common_tex_work", "sprite_work", "vms_disk_work", "peri_send_buff", "peri_recv_buff", "adxt_work0",
           "adxt_work1", "adxt_work2", "gdfs_work", "gdfs_dirbuf"}


def base(key):
    """a variable's C name, of its MODULE:NAME#N"""
    return key.split(":")[1].split("#")[0]


def program_names(trace, syms_txt):
    """One program's variables with state in them: id -> [size, key, the offsets in it the drawing writes]; and its
    other bss variables: id -> [size, key]."""
    rows = {"d": [], "b": []}
    for line in open(syms_txt):
        f = line.split()
        rows[f[1]].append((int(f[2], 16), int(f[3], 16), f[0], f[4]))
    for k in rows:
        rows[k].sort()
    starts = {k: [r[0] for r in rows[k]] for k in rows}

    def variables(name):
        """each byte of a file of ranges that is in a program's variable: (kind, its index, the byte's place in it)"""
        for line in open(os.path.join(trace, name)):
            f = line.split()
            f = f[1:] if f[0] == "nosum" else f
            region, off, n = " ".join(f[:-2]), int(f[-2], 16), int(f[-1])
            if not region.startswith("program"):
                continue        # main RAM is the undo log's, and the port keeps its own
            k = "b" if region == "program bss" else "d"
            for at in range(off, off + n):
                i = bisect.bisect_right(starts[k], at) - 1
                if i >= 0 and at < rows[k][i][0] + rows[k][i][1]:
                    yield k, i, at - rows[k][i][0]
    kept = {}
    for k, i, _ in variables("ranges_undo.txt"):
        _, size, ident, key = rows[k][i]
        if ident not in kept:
            kept[ident] = [size, key, set()]
            if base(key) in SCRATCH:
                sys.exit("%s has state in it: take it out of SCRATCH" % key)
    for k, i, at in variables("drawn.txt"):
        if rows[k][i][2] in kept:
            kept[rows[k][i][2]][2].add(at)
    for size, key, drawn in kept.values():
        pool = size // POOLS.get(base(key), size)
        if base(key) in POOLS:
            drawn |= {at % pool + s for at in drawn for s in range(0, size, pool)}
        if base(key) in MODELS:
            drawn |= set(range(MODELS[base(key)], size, pool))
        if base(key) in TEXTS:
            drawn |= set(range(size))
    return kept, {ident: [size, key] for _, size, ident, key in rows["b"] if ident not in kept}


def carry_over(kept, programs, list_c):
    """adds the variables Pro's list has and these PROGRAMS have too, but no trace of theirs changed: the stages' and
    the rest that their matches didn't reach"""
    sizes = {}
    for _, syms_txt in programs:
        for line in open(syms_txt):
            f = line.split()
            sizes[f[0]] = (max(int(f[3], 16), sizes.get(f[0], (0,))[0]), f[4])
    drawn = defaultdict(set)
    for nosum, ident, at, n in re.findall(r'"(nosum )?sym (\w+) (\w+) (\d+)\\n"', open(list_c).read()):
        drawn[ident] |= set(range(int(at, 16), int(at, 16) + int(n))) if nosum else set()
    more = [ident for ident in drawn if ident in sizes and ident not in kept]
    for ident in more:
        size, key = sizes[ident]
        kept[ident] = [size, key, {at for at in drawn[ident] if at < size}]
    print("%d variables from %s" % (len(more), list_c))


def names(out, programs):
    """Writes the list of variables for naomi_state.c, one for all PROGRAMS (each a merged trace's folder and its
    build's state_syms.txt); a variable's id is the same in both programs, on every build and host.

    - Any variable with state in it is kept whole, since a trace only sees the fields its own fights used.
    - Words the drawing writes (in POOLS, at the same place in every slot) get "nosum": kept but not checksummed,
      because replayed frames aren't drawn.
    - SCRATCH variables get "skip sym ID". naomi_state.c keeps every other bss variable anyway, unchecksummed, for
      stages and characters no trace played.
    - If OUT ends in .c, the list is written as C (port/naomi/state_min.c)."""
    kept, skipped = {}, {}
    for trace, syms_txt in programs:
        mine, others = program_names(trace, syms_txt)
        for ident, (size, key, drawn) in mine.items():
            was = kept.setdefault(ident, [0, key, set()])
            was[0] = max(was[0], size)
            was[2] |= drawn
        skipped.update({ident: key for ident, (_, key) in others.items() if base(key) in SCRATCH})
        rest = [size for size, key in others.values() if base(key) not in SCRATCH]
        print("%s: %d variables with state, %d bytes; %d more in bss, %d bytes; %d left out, %d bytes" % (
            syms_txt, len(mine), sum(v[0] for v in mine.values()), len(rest), sum(rest),
            len(others) - len(rest), sum(v[0] for v in others.values()) - sum(rest)))
    if out.endswith("_cvs.c"):
        carry_over(kept, programs, out.replace("_cvs.c", ".c"))
    lines = []
    for ident, (size, key, drawn) in sorted(kept.items(), key=lambda v: v[1][1]):
        words = [any(at in drawn for at in range(w * 4, w * 4 + 4)) for w in range((size + 3) // 4)]
        w = 0
        while w < len(words):
            e = w
            while e + 1 < len(words) and words[e + 1] == words[w]:
                e += 1
            lines.append(("%ssym %s %X %d" % ("nosum " if words[w] else "", ident, w * 4,
                                              min(e * 4 + 4, size) - w * 4), key.split("#")[0].replace(":", ".c's ")))
            w = e + 1
    lines += [("skip sym %s" % ident, key.split("#")[0].replace(":", ".c's "))
              for ident, key in sorted(skipped.items(), key=lambda v: v[1])]
    with open(out, "w", newline="\n") as f:
        if out.endswith(".c"):
            cvs = out.endswith("_cvs.c")
            f.write("/* %s  The variables rollback saves (naomi_state.c), for %s\n"
                    "   Dreamcast's. Made by port/tools/mtrace.py names from traces of matches: don't edit by hand */\n\n"
                    '#include "naomi_state.h"\n\nconst char state_min_%stext[] =\n'
                    % (("state_min_cvs.c", "the original's arcade version and its", "cvs_") if cvs
                       else ("state_min.c", "the arcade version and the", "")))
            was = None
            for text, name in lines:
                f.write('    "%s\\n"%s\n' % (text, "" if name == was else "    /* %s */" % name))
                was = name
            f.write("    ;\n")
        else:
            f.writelines(text + "\n" for text, _ in lines)
    print("%d lines" % len(lines))


def main():
    if len(sys.argv) == 3 and sys.argv[1] == "game":
        print(game_code(sys.argv[2]))
        return 0
    if len(sys.argv) >= 5 and len(sys.argv) % 2 == 1 and sys.argv[1] == "names":
        names(sys.argv[2], list(zip(sys.argv[3::2], sys.argv[4::2])))
        return 0
    if len(sys.argv) < 4:
        print(__doc__)
        return 1
    d, exe, syms = sys.argv[1], sys.argv[2], sys.argv[3]
    flags, named = read_trace(d)
    for extra in sys.argv[4:]:
        more, _ = read_trace(extra)
        for k, (lo, fl) in more.items():
            merge(flags[k][1], fl)
    exe_name = namer(exe_names(exe, flags["port data"][0]))
    ram_name = namer(ram_names(syms))
    per = defaultdict(lambda: [0, 0, 0, 0, 0])   # state, state by the game, live but constant, scratch, unseen
    ranges, ranges2 = [], []
    print("%-14s %9s %9s %9s %9s %9s %9s" % ("region", "size", "live", "state", "game", "scratch", "unseen"))
    # the port's own data: only what the port says is the game's (the regions today's state keeps, named in the
    # trace), unless MTRACE_PORT=all; the rest is drawing and timing, which a frame run again rightly leaves different
    port_all = os.environ.get("MTRACE_PORT") == "all"
    keep = {}
    for region, (lo, fl) in flags.items():
        if region.startswith("port") and not port_all:
            k = keep[region] = bytearray(len(fl))
            for a, n, _ in named:
                for j in range(max(a - lo, 0), min(a + n - lo, len(fl))):
                    k[j] = 1
    for region, (lo, fl) in flags.items():
        tot = [0] * 5
        run = run2 = None
        km = keep.get(region)
        for j, x in enumerate(fl):
            live = x & (LIVE_G | LIVE_H)
            change = x & (WNB | CHNB)
            cat = [bool(live and change), bool(x & LIVE_G and change), bool(live and not change),
                   bool(x & WNB and not live), bool(x & CHNB and not x & WANY)]
            if not any(cat) and not (live and x & WB):
                if run is not None:
                    ranges.append((region, run, j))
                    run = None
                if run2 is not None:
                    ranges2.append((region, run2, j))
                    run2 = None
                continue
            kept = cat[0] and (km is None or km[j])
            if kept and run is None:
                run = j
            elif not kept and run is not None:
                ranges.append((region, run, j))
                run = None
            loads = (kept or bool(live and x & WB)) and (km is None or km[j]) and region != "ram"
            if loads and run2 is None:
                run2 = j
            elif not loads and run2 is not None:
                ranges2.append((region, run2, j))
                run2 = None
            if region == "ram":
                nm, off = ram_name(j)
            else:
                nm, off = exe_name(lo + j)
            key = (region, nm or "?")
            for k in range(5):
                per[key][k] += cat[k]
                tot[k] += cat[k]
        if run is not None:
            ranges.append((region, run, len(fl)))
        if run2 is not None:
            ranges2.append((region, run2, len(fl)))
        print("%-14s %9d %9d %9d %9d %9d %9d" % (region, len(fl), tot[0] + tot[2], tot[0], tot[1], tot[3], tot[4]))
    total = sum(v[0] for v in per.values())
    print("state: %d bytes (%.1f KB) in %d ranges" % (total, total / 1024, len(ranges)))
    with open(os.path.join(d, "state.tsv"), "w") as f:
        f.write("region\tname\tstate\tgame\tlive_const\tscratch\tunseen\n")
        for (region, nm), v in sorted(per.items(), key=lambda kv: -kv[1][0]):
            f.write("%s\t%s\t%d\t%d\t%d\t%d\t%d\n" % (region, nm, *v))
    gap = int(os.environ.get("MTRACE_GAP", "16"))
    for name, rs in (("ranges.txt", ranges), ("ranges_undo.txt", ranges2)):
        merged = []
        for region, a, b in rs:
            if merged and merged[-1][0] == region and a - merged[-1][2] <= gap:
                merged[-1][2] = b
            else:
                merged.append([region, a, b])
        with open(os.path.join(d, name), "w") as f:
            for region, a, b in merged:
                mask = NOSUM.get(region) if name == "ranges_undo.txt" else None
                while a < b:
                    c, ns = a + 1, mask is not None and mask[a]
                    while c < b and (mask is not None and mask[c]) == ns:
                        c += 1
                    f.write("%s%s %X %d\n" % ("nosum " if ns else "", region, a, c - a))
                    a = c
        print("%s: %d ranges, %d bytes (gaps of %d bytes or less filled)"
              % (name, len(merged), sum(b - a for _, a, b in merged), gap))
    if NOSUM:
        # every byte of the programs' data the drawing wrote, for names (those the state keeps whole)
        with open(os.path.join(d, "drawn.txt"), "w") as f:
            for region, mask in NOSUM.items():
                if not region.startswith("program"):
                    continue
                a = 0
                while a < len(mask):
                    if not mask[a]:
                        a += 1
                        continue
                    c = a
                    while c < len(mask) and mask[c]:
                        c += 1
                    f.write("%s %X %d\n" % (region, a, c - a))
                    a = c
    print("top names by state bytes:")
    for (region, nm), v in sorted(per.items(), key=lambda kv: -kv[1][0])[:40]:
        if v[0]:
            print("  %-12s %-40s %7d" % (region, nm, v[0]))
    return 0


if __name__ == "__main__":
    sys.exit(main())
