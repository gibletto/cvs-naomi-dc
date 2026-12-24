"""Write a Flycast Dojo replay (.flyreplay) of made-up input from power on, for testing fcrun and fcstat
without Fightcade's: two coins and both players' starts after the boot, then random play (motions, the six
buttons, dashes and jumps) through the selects and the fights.

  python -I tools/fcreplay/mkreplay.py OUT.flyreplay [FRAMES] [SEED] [--set=cvspromf] [--boot=2400]
"""
import os, random, struct, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from flyreplay import DC_BITS, string, SPECTATE_START, MAPLE_BUFFER  # noqa: E402

U, D, L, R = DC_BITS["up"], DC_BITS["down"], DC_BITS["left"], DC_BITS["right"]
BUTTONS = [DC_BITS[k] for k in ("lp", "hp", "lk", "hk")]
MOTIONS = [[D, D | R, R], [D, D | L, L], [R, D, D | R], [L, D, D | L], [R, D | R, D, D | L, L], [L, D | L, D, D | R, R],
           [D, D | R, R, D, D | R, R]]


def player(rnd, frames):
    """One side's keys, frame by frame: in bursts, so the select moves and moves come out."""
    out = []
    while len(out) < frames:
        r = rnd.random()
        if r < 0.25:
            m, b = rnd.choice(MOTIONS), rnd.choice(BUTTONS)
            for k in m:
                out += [k] * rnd.randint(1, 3)
            out += [m[-1] | b] * rnd.randint(2, 4)
        elif r < 0.35:
            out += [rnd.choice(BUTTONS) | rnd.choice(BUTTONS)] * rnd.randint(2, 4)
        elif r < 0.55:
            out += [rnd.choice([U, D, L, R, U | L, U | R, D | L, D | R])] * rnd.randint(2, 40)
        elif r < 0.75:
            out += [rnd.choice(BUTTONS) | rnd.choice([0, D, L, R, U])] * rnd.randint(1, 4)
        else:
            out += [0] * rnd.randint(1, 30)
    return out[:frames]


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    opts = dict((a[2:].split("=", 1) + [""])[:2] for a in sys.argv[1:] if a.startswith("--"))
    path = args[0]
    frames = int(args[1]) if len(args) > 1 else 30000
    rnd = random.Random(int(args[2]) if len(args) > 2 else 1)
    boot = int(opts.get("boot", 2400))
    p1, p2 = [0] * boot + player(rnd, frames - boot), [0] * boot + player(rnd, frames - boot)
    for at, side, key in ((boot - 300, 0, "coin"), (boot - 260, 0, "coin"), (boot - 200, 0, "start"),
                          (boot - 150, 1, "start")):
        for n in range(at, at + 4):
            (p1 if side == 0 else p2)[n] = DC_BITS[key]
    start = struct.pack("<I", 2) + b"".join(string(s) for s in (opts.get("set", "cvspromf"), "p1", "p2", "", "")) + \
        struct.pack("<III", 0, 0, 1) + string("") + string("")
    data = struct.pack("<III", len(start), 0, SPECTATE_START) + start
    for at in range(0, frames, 120):
        body = struct.pack("<I", 28)
        for n in range(at, min(at + 120, frames)):
            body += struct.pack("<I", n) + struct.pack("<I", p1[n]) + bytes(8) + struct.pack("<I", p2[n]) + bytes(8)
        data += struct.pack("<III", len(body), at + 1, MAPLE_BUFFER) + body
    open(path, "wb").write(data)


if __name__ == "__main__":
    main()
