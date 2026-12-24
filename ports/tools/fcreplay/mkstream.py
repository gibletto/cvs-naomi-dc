"""Write a stream of made-up input for fcrun.py, in the form of Fightcade's (Dojo 6), for the fighters and the computer's
play that the replays don't show. It starts from the same net state: both sides on the groove select.

  python -I tools/fcreplay/mkstream.py OUT.d6 [FRAMES] [SEED] [--cpu]
Both sides play at random (mkreplay.py's motions, buttons, dashes and jumps). --cpu: side 2 does nothing, so it goes out
after a match or two and the computer takes its place; side 1 presses start to go on.
"""
import os, random, struct, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from flyreplay import DC_BITS, string, SPECTATE_START, MAPLE_BUFFER  # noqa: E402
from mkreplay import player  # noqa: E402

BLOCK = 120     # frames a message


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    cpu = "--cpu" in sys.argv
    frames = int(args[1]) if len(args) > 1 else 40000
    seed = int(args[2]) if len(args) > 2 else 1
    rnd = random.Random(seed)
    sides = [player(rnd, frames), [0] * frames if cpu else player(rnd, frames)]
    for k, keys in enumerate(sides if not cpu else sides[:1]):
        for at in range(1500 + 150 * k, frames - 60, 600):      # start: on after a match lost (free play)
            for n in range(6):
                keys[at + n] = DC_BITS["start"]
    start = struct.pack("<I", 3) + b"".join(string(s) for s in ("cvsgd", "p1", "p2", "made-up-%d" % seed, "")) + \
        struct.pack("<I", 0) + string("") + string("")
    data = [struct.pack("<III", len(start), 0, SPECTATE_START) + start]
    for at in range(0, frames, BLOCK):
        body = struct.pack("<I", 24)
        for n in range(at, at + BLOCK):
            a, b = (s[n] if n < frames else 0 for s in sides)
            body += struct.pack("<II", n, a) + bytes(0) + struct.pack("<I", b) + bytes(12)
        data.append(struct.pack("<III", len(body), at + 1 if at else 0, MAPLE_BUFFER) + body)
    open(args[0], "wb").write(b"".join(data))


if __name__ == "__main__":
    main()
