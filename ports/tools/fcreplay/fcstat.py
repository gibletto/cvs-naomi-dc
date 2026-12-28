"""Statcheck for the port against a Flycast Dojo replay: each match in the replay's SCRD archives (fcrun.py)
is played again in the port, from power on through a select whose teams, grooves and stage are Flycast's, and
each round from Flycast's work as it starts (both fighters, the system's, the camera's, the effects' and their
lists, the random numbers), with both players' switches each game frame as Flycast's game read them. Each
round stops at its first game frame where a fighter, the clock or the random numbers differ, and prints what.

  python -I tools/fcreplay/fcstat.py SCRDDIR OUTDIR [--match=N] [--exe=cvspro.exe] [--lag=2] [--j=4]
      [--write=FILE]   the (first) match's script written to FILE, the executable's addresses in it, and not run:
                       a replay to watch (FCR_NM: the executable's nm; FCR_BUILD: its build, with arc.o)
      [--trace=FILE [--rollback=N]]  no run: the (first) match compared with a trace made elsewhere (a netplay
                       pair's side); --rollback: a side that showed frames from a guess at the other's input,
                       whose differences must end within N game frames: a longer run that ends in the round is
                       "back in step" (a long guess, as in a mash on a bad line: the netplay checksums say whether
                       the sides agreed), one still differing at the round's end "lasting"
CVSPRO_DECOMP: the decomp, built (build/cvs.map, symbols.txt, include/); FCR_GAME=capsnk: the original's (game.py); FCR_BUILD: the port's build (the fcr one,
-DCVSPRO_FMAC=OFF, as Flycast Dojo rounds); CVSPRO_ROM: the image, or the folder with the CHD and the PIC.
"""
import glob, json, os, re, struct, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import scrd  # noqa: E402
import game  # noqa: E402
import syms  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(HERE))
DECOMP = os.environ.get("CVSPRO_DECOMP", os.path.dirname(ROOT))
BUILD = os.environ.get("FCR_BUILD", os.path.join(ROOT, "build-fcr"))
PLW, SIDES = game.offsets("pl_work.h", ["sizeof( PLAYER_WORK )"])[0], 2           # a side's team plays in its one PLAYER_WORK
TEAM = game.offsets("pl_work.h", ["offsetof( PLAYER_WORK, %s" % n for n in ("team_pl_type )", "my_stage_num ) + 1")])           # team_pl_type .. my_stage_num, the select's choices
SW = 0x3C                       # a side's SW_WORK
CAM = 0x194                     # the camera (SCR_WORK), to its wait_timer
SEL = (0x78, 0xA0)              # SystemWork.sel_pl_type .. sel_ratio: the same teams, as the order select reads them
DUMP = [("player_work", PLW * SIDES), ("SystemWork", 0x160), ("Psw", SW * SIDES), ("Krnd0", 4), ("scr_work", CAM)]
TIMER = 0x1C                    # SystemWork.game_timer0: moves each frame the game runs
KEYS = [("start", 0x8000), ("service", 0x4000), ("up", 0x2000), ("down", 0x1000), ("left", 0x0800), ("right", 0x0400),
        ("b1", 0x0200), ("b2", 0x0100), ("b3", 0x0080), ("b4", 0x0040), ("b5", 0x0020), ("b6", 0x0010),
        ("b7", 0x0008), ("b8", 0x0004)]
KEPT = 0xFFF0                   # the buttons compared: those past the sixth, which the game doesn't read, aren't sent in netplay
KEY_COPIES = {"atck_lever", "pad_sw", "pl_sw_buff", "pl_sp_buff", "pl_io_buff", "atck_sw", "atck_sp_sw", "atck_io_sw"}
# not the fight: the select's and the arcade's records, and what only the drawing reads
IGNORE = {"score", "win_score", "cont_credit", "cont_remain", "gp_point", "rank", "pl_disp_rank", "pl_sc_rank",
          "pl_vs_rank", "rank_type", "stage_tbl_type", "mode_tbl_type", "cpu_tbl_type", "my_stage_num", "tile"}
# the rest of the game's work that a round runs on, copied in as it starts: named variables from .. to
GLOBAL_RANGES = [("scr_work", "ScreenWork"), ("stage_type", "stage_type"), ("Global_work", "Work_free_ctr"),
                 ("score_wait", "scene_cam_no"), ("time_over_flag", "sys_grd_break"), ("Pal_timer", "Pal_turbo"),
                 ("hurry_flag", "hurry_flag"), ("atemi_ok_flag", "gp_guard_timer"), ("afterimg_buf", "bg_layer"),
                 # the camera's first frames after power-on, which it lets pass
                 ("scr_wait_cnt", "scr_wait_cnt"),
                 # the computer's: its script's place, its level
                 ("a0", "em_dmm"), ("lv_point", "lv_hold")]
POOLS = ["Global_work", "player_work"]


def globals_():
    """GLOBAL_RANGES' names"""
    return [n for a, n in SYMS.arcade if any(SYMS.addr(lo) <= a <= SYMS.addr(hi) for lo, hi in GLOBAL_RANGES)]


def holders(r):
    """The other names whose words point into the works (the modules' own statics: a bonus's works, an
    effect's), copied in with them."""
    pools = [(SYMS.addr(n), SYMS.addr(n) + SYMS.size(n)) for n in POOLS]
    out = []
    for a, n in SYMS.arcade:
        if n in GLOBALS or n in ("player_work", "SystemWork", "Psw", "Krnd0") or not scrd.FROM <= a < syms.FILES:
            continue
        size = SYMS.size(n)
        if size > 0x4000:
            continue
        raw = r.get(SYMS.addr(n), size)
        for at in range(0, size - 3, 4):
            v = struct.unpack_from("<I", raw, at)[0]
            if any(lo <= v < hi for lo, hi in pools):
                out.append(n)
                break
    return out


SYMS = None
GLOBALS = []


def fields():
    """PLAYER_WORK's fields as the game has them: [offset, size, name, kind] (p pointer, f float, i other)."""
    out = []
    names = game.members("pl_work.h", "PLAYER_WORK")
    at = game.offsets("pl_work.h", ["offsetof( PLAYER_WORK, %s )" % n for n, _ in names])
    floats = r"(Float|VEC\d|MATRIX|NLCOLOR%s)\b" % ("|SPEED|SDOT|FIXED|XYZ" if "CVS1" in game.GAME["macros"] else "")
    for (name, decl), off in zip(names, at):
        out.append([off, 0, name, "p" if "*" in decl else "f" if re.match(floats, decl) else "i"])
    for i, f in enumerate(out):
        f[1] = (out[i + 1][0] if i + 1 < len(out) else PLW) - f[0]
    return out


PL_FIELDS = fields()
# the words of a PLAYER_WORK that several small fields share: never a pointer, whatever they add up to
PACKED = {f[0] & ~3 for f in PL_FIELDS if f[1] < 4}


def keys(now):
    return "+".join(n for n, b in KEYS if now & b) or "-"


def steps(r, sw):
    """r_no_0 .. r_no_4 of SystemWork"""
    return tuple(r.u(sw + i, 1) for i in range(5))


class Round:
    def __init__(self, start):
        self.start, self.frames = start, []     # frames: dumps by name, each game frame from the sync's


class Match:
    def __init__(self, n):
        self.n, self.rounds, self.team, self.stage = n, [], None, None


def read_matches(scrd_dir, want=None):
    """Each match (a run of rounds within one fight scene) and its rounds: from the frame the round's works
    are made (r_no_4 2, before body_sync; a match's later rounds go from body_exit to body_round, 4, at once) each
    game frame (SystemWork's game_timer0 moved) until the round's end (body_exit, 8) or the scene's."""
    ns = dict((n, SYMS.addr(n)) for n in NAMES)
    matches, match, rnd, last, i = [], None, None, None, 0
    for path in sorted(glob.glob(os.path.join(scrd_dir, "game_*.scrd")), key=lambda p: int(re.findall(r"\d+", p)[-1])):
        for head, ram in scrd.frames(path):
            r = scrd.Ram(ram)
            st = steps(r, ns["SystemWork"])
            fight = st[0] == 2 and st[2] == 2 and st[3] == 2
            if rnd is not None and (not fight or st[4] == 8):
                match.rounds.append(rnd)
                rnd = None
            if match is not None and not fight:
                if match.rounds:
                    matches.append(match)
                match = None
            if fight and match is None:
                match = Match(0)
            # the clock moves as a game frame ends: Dojo's frames before it moves again are the next one, half done
            clock = r.u(ns["SystemWork"] + TIMER)
            new, last = clock != last, clock
            if fight and new and rnd is None and st[4] == (4 if match.rounds else 2):
                rnd = Round(i)
                if not match.rounds:
                    match.team = r.get(ns["player_work"] + TEAM[0], TEAM[1] - TEAM[0]), \
                        r.get(ns["player_work"] + PLW + TEAM[0], TEAM[1] - TEAM[0])
                    match.sel = r.get(ns["SystemWork"] + SEL[0], SEL[1] - SEL[0])
                    match.stage = r.u(ns["stage_type"], 1)
            if rnd is not None and new:
                d = {name: r.get(ns[name], size) for name, size in DUMP}
                d["head"] = head
                if not rnd.frames:
                    d["globals"] = dict((g, r.get(SYMS.addr(g), SYMS.size(g))) for g in GLOBALS + holders(r))
                rnd.frames.append(d)
            i += 1
    if rnd is not None:
        match.rounds.append(rnd)
    if match is not None and match.rounds:
        matches.append(match)
    for n, m in enumerate(matches):
        m.n = n
    return [m for m in matches if want is None or m.n == want]


def word_pokes(name, raw, port):
    """Pokes for a block a word at a time (then halves and bytes), the arcade's pointers as the port's;
    a pointer the port has no place for is left as the port's."""
    out, unknown, at = [], 0, 0
    while at < len(raw):
        n = 4 if len(raw) - at >= 4 and at % 4 == 0 else 2 if len(raw) - at >= 2 and at % 2 == 0 else 1
        v = int.from_bytes(raw[at:at + n], "little")
        if n == 4 and 0x0C000000 <= v < 0x0E000000 and not (name == "player_work" and at in PACKED):
            v = SYMS.translate(v)
            if v is None:
                unknown += 1
                at += n
                continue
        out.append("poke 0x%x %d 0x%x" % (port + at, n, v))
        at += n
    return out, unknown


def solo(raw, n, member):
    """A side's n arrays of four, a member each, with only one member in the team (the first array its character)"""
    out = bytearray(raw)
    for k in range(n):
        out[k * 4:k * 4 + 4] = bytes([raw[k * 4 + member]] + [0xFF if k in (0, 2) else 0] * 3)
    out[8:12] = b"\0\xff\xff\xff"        # the order: that member
    return bytes(out)


def select(match):
    """Power on, two coins and both players' starts; light punch tapped through the select with the random
    numbers held, Flycast's first fighters, grooves and stage kept from the fight scene's start until its fights. Only
    the first fighters: the select has read the files of the members it chose, which may be fewer than Flycast's."""
    teams, sel = [], bytearray(match.sel)
    for side in range(SIDES):
        member = max(0, struct.unpack_from("b", match.team[side], 8)[0])
        raw = bytearray(solo(match.team[side], 5, member))
        raw[0x15:0x17] = b"\0\1"            # team_no, team_cnt
        teams.append(bytes(raw))
        at = [k * 8 + side * 4 for k in range(5)]
        for k, part in zip(at, range(5)):
            sel[k:k + 4] = solo(b"".join(match.sel[a:a + 4] for a in at), 5, member)[part * 4:part * 4 + 4]
    s = ["# power on to the attract", "wait SystemWork+0 1 1", "frames 500", "coin", "frames 20", "coin", "frames 20",
         "keep Krnd0 4 0xc30001", "hold 4 start -", "frames 30", "hold 4 - start",
         "# the stage, whose files the groove select asks for; then tap until the fight scene",
         "keep stage_type 1 %d" % match.stage, "until SystemWork+2 1 2 b1 b1"]
    for at in range(0, len(sel), 4):
        s.append("keep SystemWork+0x%x 4 0x%x" % (SEL[0] + at, struct.unpack_from("<I", sel, at)[0]))
    for side in range(SIDES):
        raw = teams[side]
        for at in range(0, len(raw) - 3, 4):
            s.append("keep player_work+0x%x 4 0x%x" % (side * PLW + TEAM[0] + at, struct.unpack_from("<I", raw, at)[0]))
    s += ["# the versus screen: on to the fights", "until SystemWork+0 4 0x02020102 b1 b1", "unkeep"]
    return s


def sw_now(d, side):
    return struct.unpack_from("<H", d["Psw"], side * SW)[0]


def script(match, lag):
    s = ["# match %d: %d rounds" % (match.n, len(match.rounds))] + select(match)
    for k, rnd in enumerate(match.rounds):
        first = rnd.frames[0]
        s += ["# round %d: Flycast's work as its works are made" % k, "until SystemWork+1 4 0x0%d020201 - -" % (4 if k else 2)]
        for side in range(SIDES):
            p, _ = word_pokes("player_work", first["player_work"][side * PLW:(side + 1) * PLW],
                              SYMS.port["player_work"] + side * PLW)
            s += p
        p, _ = word_pokes("SystemWork", first["SystemWork"], SYMS.port["SystemWork"])
        s += p
        p, _ = word_pokes("Psw", first["Psw"], SYMS.port["Psw"])
        s += p
        unknown = 0
        for g, raw in first["globals"].items():
            p, u = word_pokes(g, raw, SYMS.port[g])
            s += p
            unknown += u
        if unknown:
            s.append("# %d pointers the port has no place for" % unknown)
        s += ["poke Krnd0 4 0x%x" % struct.unpack_from("<I", first["Krnd0"])[0], "trace on"]
        sw = [(sw_now(d, 0), sw_now(d, 1)) for d in rnd.frames]
        s.append("now %s %s" % tuple(keys(k) for k in sw[min(1, len(sw) - 1)]))
        for g in range(len(sw) - 1):
            a, b = sw[min(len(sw) - 1, g + lag)]
            s.append("hold 1 %s %s" % (keys(a), keys(b)))
        s.append("trace off")
    if os.environ.get("FCR_BREAK"):     # a check of the check: one step's button turned, which must be reported
        at = [i for i, l in enumerate(s) if l.startswith("hold 1 ")][int(os.environ["FCR_BREAK"])]
        s[at] = "hold 1 b2+down b1+up"
    s.append("quit")
    return "\n".join(s) + "\n"


NAMES = ["player_work", "SystemWork", "Psw", "Krnd0", "stage_type", "scr_work"]     # the names a script uses
PL_CHECKS = []      # the fighters' fields compared (main)


def run_port(text, out, exe, blank=True, more=None):
    os.makedirs(out, exist_ok=True)
    path = os.path.join(out, "script.txt")
    open(path, "w").write(text)
    e = dict(os.environ)
    e.update(CVSPRO_HUNT=path, CVSPRO_HUNT_SYMS=",".join("%s=0x%X" % (n, SYMS.port[n]) for n in NAMES),
             CVSPRO_HUNT_DUMP=",".join("%s:0x%X" % d for d in DUMP), CVSPRO_HUNT_TRACE=os.path.join(out, "trace.bin"),
             CVSPRO_FRAMES="200000", CVSPRO_CLOCK="946684800", SDL_VIDEODRIVER="offscreen",
             # free play: a replay's side may join mid-fight, with coins the replay doesn't show
             CVSPRO_FREEPLAY="1", CVSPRO_BLANK="1" if blank else "0", CVSPRO_SOUND="0", SDL_AUDIODRIVER="dummy",
             PATH="C:/msys64/mingw32/bin;" + e.get("PATH", ""))
    e.update(more or {})
    with open(os.path.join(out, "run.log"), "w") as log:
        r = subprocess.run([exe, game.GAME["flag"]], cwd=out, env=e, stdout=log, stderr=subprocess.STDOUT, timeout=3600)
    return r.returncode


def port_frames(path):
    size = 8 + sum(n for _, n in DUMP)
    data = open(path, "rb").read()
    out = []
    for i in range(0, len(data) - size + 1, size):
        rec, parts, at = data[i:i + size], {}, 8
        for name, n in DUMP:
            parts[name] = rec[at:at + n]
            at += n
        out.append(parts)
    return out


def show(f, raw):
    if f[3] == "f" and f[1] % 4 == 0:
        return " ".join("%.4f" % v for v in struct.unpack("<%df" % (f[1] // 4), raw))
    if f[1] in (1, 2, 4):
        return str(int.from_bytes(raw, "little", signed=True))
    return raw.hex()


def same(f, x, y):
    """x the port's, y Flycast's: the same, a pointer as the port's"""
    if x == y:
        return True
    for at in range(0, len(x) - 3, 4):
        u, v = struct.unpack_from("<I", x, at)[0], struct.unpack_from("<I", y, at)[0]
        if u != v and not (0x0C000000 <= v < 0x0E000000 and SYMS.translate(v) in (u, None)):
            return False
    return len(x) % 4 == 0 and f[0] % 4 == 0


def kept(raw):
    """a copy of the keys, a half word each, without the two buttons the game doesn't read"""
    return b"".join(struct.pack("<H", v & KEPT) for v in struct.unpack("<%dH" % (len(raw) // 2), raw))


def check(rnd, port, t):
    """What differs at the round's game frame t + 1: [(what, port, flycast)], or None."""
    a, b = port[t], rnd.frames[t + 1]
    for name, at, n in (("round_timer", 0x6C, 4), ("stage_timer", 0xD0, 4)):
        if a["SystemWork"][at:at + n] != b["SystemWork"][at:at + n]:
            return [(name, str(struct.unpack_from("<i", a["SystemWork"], at)[0]),
                     str(struct.unpack_from("<i", b["SystemWork"], at)[0]))]
    if a["Krnd0"] != b["Krnd0"]:
        return [("random", a["Krnd0"].hex(), b["Krnd0"].hex())]
    if [sw_now(a, s) & KEPT for s in range(2)] != [sw_now(b, s) & KEPT for s in range(2)]:
        return [("Psw.new", "%04x %04x" % (sw_now(a, 0), sw_now(a, 1)), "%04x %04x" % (sw_now(b, 0), sw_now(b, 1)))]
    diffs = []
    for p, f in PL_CHECKS:
        x = a["player_work"][p * PLW + f[0]:p * PLW + f[0] + f[1]]
        y = b["player_work"][p * PLW + f[0]:p * PLW + f[0] + f[1]]
        if f[2] in KEY_COPIES:
            x, y = kept(x), kept(y)
        if not same(f, x, y):
            diffs.append(("pl%d.%s" % (p, f[2]), show(f, x), show(f, y)))
    # the camera, once the match is set up (6 game frames): view 0's eye and target, the views' angles and shifts, the shake (not the matrices made from them)
    for name, at, n in (("cam.eye", 0x08, 12), ("cam.target", 0x98, 12), ("cam.fov", 0xC8, 0x14), ("cam.rise", 0xE0, 4),
                        ("cam.shift_y", 0xE8, 0xC), ("cam.shake", 0x188, 3), ("cam.shake_xy", 0x18C, 8)) if t >= 6 else ():
        x, y = a["scr_work"][at:at + n], b["scr_work"][at:at + n]
        if x != y:
            f = (at, n, name, "f" if n % 4 == 0 else "i")
            diffs.append((name, show(f, x), show(f, y)))
    return diffs or None


def compare(rnd, port, window=None):
    """The round's first game frame where it differs: (frame, [(what, port, flycast)]), or None. With a window
    (a rollback side's trace, frames shown from a guess at the other side's input): the first frame of a run of
    differing frames longer than the window still differing at the round's end, or None; and the frames that
    differed, the longest run, and the runs longer than the window that ended in the round (first frame, length,
    what differed first)."""
    run, first, bad, most, long_runs = 0, None, 0, 0, []
    for t in range(min(len(port), len(rnd.frames) - 1)):
        d = check(rnd, port, t)
        if window is None:
            if d:
                return t + 1, d
            continue
        if d:
            bad += 1
            run, first = run + 1, first if run else (t + 1, d)
            most = max(most, run)
        else:
            if run > window:
                long_runs.append((first[0], run, first[1]))
            run = 0
    if window is None:
        return None
    if run > window:
        return first[0], first[1], bad, most, long_runs
    return None, None, bad, most, long_runs


def set_up(exe):
    """the names' addresses, in the decomp and in exe"""
    global SYMS
    SYMS = syms.Symbols(DECOMP, exe, os.path.join(os.path.dirname(exe), game.GAME["obj"]))
    GLOBALS[:] = globals_()


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    opts = dict((a[2:].split("=", 1) + [""])[:2] for a in sys.argv[1:] if a.startswith("--"))
    scrd_dir, out = os.path.abspath(args[0]), os.path.abspath(args[1])
    exe = os.path.abspath(opts.get("exe") or os.path.join(BUILD, "cvspro.exe"))
    lag = int(opts.get("lag", "2"))
    set_up(exe)
    matches = read_matches(scrd_dir, int(opts["match"]) if "match" in opts else None)
    PL_CHECKS[:] = [(p, f) for p in range(SIDES) for f in PL_FIELDS if f[2] not in IGNORE]
    if "write" in opts:
        head = ["sym %s 0x%X" % (n, SYMS.port[n]) for n in NAMES]
        open(opts["write"], "w", newline="\n").write("\n".join(head) + "\n" + script(matches[0], lag))
        return
    if "trace" in opts:
        match, port, at = matches[0], port_frames(opts["trace"]), 0
        window = int(opts["rollback"]) if "rollback" in opts else None
        for k, rnd in enumerate(match.rounds):
            n = len(rnd.frames) - 1
            mine = port[at:at + n]
            at += n
            res = compare(rnd, mine, window)
            head = "match %d round %d" % (match.n, k)
            if window is not None and res[0] is not None:
                # a guess run into the round's end: the frames that put it right come between the rounds. It's back in
                # step if the next round is within the window, or (the match's last round) if it began at a guessed input
                last = k + 1 == len(match.rounds)
                nxt = None if last else match.rounds[k + 1]
                if (not last and any(check(nxt, port[at:], t) is None
                                     for t in range(min(window, len(port) - at, len(nxt.frames) - 1)))) or \
                        (last and all(d[0].startswith("Psw") for d in res[1])):
                    res = (None, None, res[2], res[3], res[4] + [(res[0], len(mine) - res[0] + 1, res[1])])
            if window is not None:
                back = "; back in step after %s" % ", ".join("%d from game frame %d" % (r[1], r[0]) for r in res[4])
                print("%s: %d of %d game frames differ, shown from a guess (most %d in a row); %s" % (
                    head, res[2], len(mine), res[3], ("port stopped early, %d of its %d game frames" % (len(mine), n))
                    if len(mine) < n else ("lasting from game frame %d" % res[0]) if res[0] is not None
                    else back[2:] if res[4] else "no lasting difference"))
                for r in res[4][:3]:
                    print("\n".join("  (from %d) %s: port %s flycast %s" % ((r[0],) + d) for d in r[2][:4]))
                res = None if res[0] is None else res[:2]
            if res is None:
                if window is None:
                    print("%s: %s for %d game frames" % (head, "same" if len(mine) >= n else "port stopped early",
                                                         len(mine)))
            else:
                if window is None:
                    print("%s: differs at game frame %d" % (head, res[0]))
                print("\n".join("  %s: port %s flycast %s" % d for d in res[1][:30]))
        return

    def one(match):
        mo = os.path.join(out, "match_%d" % match.n)
        rc = run_port(script(match, lag), mo, exe)
        trace = os.path.join(mo, "trace.bin")
        port = port_frames(trace) if os.path.exists(trace) else []
        lines, entry, at, ok = [], {"match": match.n, "exit": rc, "rounds": []}, 0, True
        for k, rnd in enumerate(match.rounds):
            n = len(rnd.frames) - 1
            mine = port[at:at + n]
            at += n
            res = compare(rnd, mine)
            head = "match %d round %d (dojo frame %d)" % (match.n, k, rnd.frames[0]["head"][0])
            if res is None:
                result = "same" if len(mine) >= n else "port stopped early"
                lines.append("%s: %s for %d game frames" % (head, result, len(mine)))
                entry["rounds"].append({"round": k, "frames": n, "result": result})
                ok = ok and result == "same"
            else:
                t, diffs = res
                lines.append("%s: differs at game frame %d (dojo frame %d)" % (head, t, rnd.frames[t]["head"][0]))
                lines += ["  %s: port %s flycast %s" % d for d in diffs[:30]]
                entry["rounds"].append({"round": k, "frames": n, "result": "differs", "t": t, "diffs": diffs[:30]})
                ok = False
        if ok and os.path.exists(trace):
            os.remove(trace)
        print(chr(10).join(lines), flush=True)
        return entry

    with ThreadPoolExecutor(int(opts.get("j", "4"))) as ex:
        results = list(ex.map(one, matches))
    json.dump(results, open(os.path.join(out, "results.json"), "w"), indent=1)


if __name__ == "__main__":
    main()
