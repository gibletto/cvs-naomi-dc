"""The decomp's list of the address words of a program (its tools/pointers.py), written where the port's build
wants it. PROGRAM in the environment picks the program as there (unset or arcade, test, dc, cvs1...).
usage: pointers_for.py DECOMP OUT
Written for this port.
"""
import os
import sys
from pathlib import Path


def main():
    decomp, out = Path(sys.argv[1]), Path(sys.argv[2])
    if os.environ.get("PROGRAM") == "arcade":
        del os.environ["PROGRAM"]
    sys.path.insert(0, str(decomp / "tools"))
    import match
    import pointers
    image = match.IMAGE.read_bytes()
    named = {int(l.split()[0], 16) for l in match.SYMBOLS.open() if l.strip()}
    ps = pointers.find(image, match.entries(), named)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text("".join(f"{a:08X}\t{v:08X}\n" for a, v in ps), newline="\n")
    print(f"{len(ps)} pointers -> {out}")


if __name__ == "__main__":
    main()
