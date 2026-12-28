"""What a set of replays covers: the fighters (with their groove), stages, grooves and EX forms of the rounds that
fcstat.py compares, and the fighters and stages that none has.

  python -I tools/fcreplay/cover.py SCRDDIR... (fcrun.py's folders)
CVSPRO_DECOMP and FCR_BUILD as fcstat.py's.
"""
import collections, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import fcstat  # noqa: E402
import syms  # noqa: E402

OFFS = {f[2]: f[0] for f in fcstat.PL_FIELDS}
STAGES = range(15)


def names():
    """The fighters by number: the decomp's PL_ names"""
    out = {}
    folder = os.path.join(fcstat.DECOMP, "include")
    for f in os.listdir(folder):
        text = open(os.path.join(folder, f), encoding="utf-8", errors="replace").read()
        if "PL_AKUMA" in text:
            for n, v in re.findall(r"^\s*(?:#define\s+)?(PL_[A-Z_]+)\s*=?\s*(\d+)\b", text, re.M):
                out.setdefault(int(v), n[3:].lower())
    return out


def main():
    exe = os.path.join(fcstat.BUILD, "cvspro.exe")
    fcstat.SYMS = syms.Symbols(fcstat.DECOMP, os.path.abspath(exe), os.path.join(fcstat.BUILD, fcstat.game.GAME["obj"]))
    pl, stage, rounds, frames = collections.Counter(), collections.Counter(), 0, 0
    offs = dict((n, OFFS[n]) for n in ("pl_type", "groove", "ex_flag"))
    for d in sys.argv[1:]:
        for m in fcstat.read_matches(d):
            stage[m.stage] += 1
            for r in m.rounds:
                rounds += 1
                frames += len(r.frames) - 1
                w = r.frames[0]["player_work"]
                for side in range(2):
                    t, g, e = (w[side * fcstat.PLW + offs[n]] for n in ("pl_type", "groove", "ex_flag"))
                    pl[t, g, e] += 1
    who = names()
    print("%d rounds, %d game frames" % (rounds, frames))
    print("fighters: " + ", ".join("%s%s %s x%d" % (who.get(t, t), " EX" if e else "", "CS"[g & 1], n)
                                   for (t, g, e), n in sorted(pl.items())))
    print("stages: " + ", ".join("%d x%d" % s for s in sorted(stage.items())))
    seen = {t for t, _, _ in pl}
    print("no fighter: " + ", ".join(str(who.get(t, t)) for t in range(33) if t not in seen))
    print("no stage: " + ", ".join(str(s) for s in STAGES if s not in stage))


if __name__ == "__main__":
    main()
