"""The game the tools here play: FCR_GAME, its set's name (cvsgd, Capcom vs. SNK Pro, unless set; capsnk, the original
Capcom vs. SNK): its files in the decomp and the port's build, and its structs' layouts, which gcc works out from the
decomp's headers as it builds the port."""
import os, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
PORT = os.path.dirname(os.path.dirname(HERE))
DECOMP = os.environ.get("CVSPRO_DECOMP", os.path.dirname(PORT))
GCC = os.environ.get("FCR_GCC", "C:/msys64/mingw32/bin/gcc.exe")

# the net state Fightcade's replays of a set start from (Dojo's netplay save states), by commit, for a stream that names
# none: Dojo would look one up by the quark's date
# krnd: Krnd0, o_sub1.c's first static, with Krnd1 after it
GAMES = {
    "cvsgd": dict(map="cvs.map", symbols="symbols.txt", statics="statics.tsv", src=("src",), macros=(), obj="arc.o", krnd=0x0C1E1720,
                  flag="--arcade", run="fcrun", commit="fd8f087bc24f4793e2fe176a6164a309c1eb969b"),
    "capsnk": dict(map="cvs1.map", symbols="symbols_cvs1.txt", statics="statics_cvs1.tsv", src=("src/cvs1", "src"),
                   macros=("CVS1", "CVS1_AC"), obj="cvs1.o", krnd=0x0C1E1288, flag="--cvs-arcade", run="fccvs/run",
                   commit="f60fcf872b930221a05796be10e10568906f5dd3"),
}
SET = os.environ.get("FCR_GAME", "cvsgd")
if SET not in GAMES:
    sys.exit("FCR_GAME: %s is none of %s" % (SET, ", ".join(GAMES)))
GAME = GAMES[SET]
FLAGS = ["-std=gnu89", "-w", "-include", PORT + "/port/include/port_prefix.h", "-I" + DECOMP + "/include",
         "-I" + PORT + "/port/include"] + ["-D" + m for m in GAME["macros"]]


def gcc(args, text):
    env = dict(os.environ, PATH=os.path.dirname(GCC) + ";" + os.environ["PATH"])
    r = subprocess.run([GCC] + FLAGS + args + ["-o", "-", "-x", "c", "-"], input=text, capture_output=True, text=True,
                       env=env)
    if r.returncode:
        sys.exit("gcc: " + r.stderr[:2000])
    return r.stdout


def offsets(header, exprs):
    """The values of constant expressions (offsetof, sizeof) once the header is read"""
    out = gcc(["-S"], '#include <stddef.h>\n#include "%s"\nint fcr_values[] = { %s, 1 } ;\n' % (header, ", ".join(exprs)))
    out = out[out.index("_fcr_values:"):]
    return [int(v) for v in re.findall(r"\.long\s+(-?\d+)", out)][:len(exprs)]


def members(header, struct):
    """The struct's members, [name, declaration], as this game has them"""
    text = gcc(["-E", "-P"], '#include "%s"\n' % header)
    body = text[:re.search(r"\}\s*%s\s*;" % struct, text).start()]
    body = body[re.search(r"typedef struct\s+%s\s*\{(?!.*typedef struct\s+%s\s*\{)" % (struct, struct), body, re.S).end():]
    out, depth, at = [], 0, 0
    for i, c in enumerate(body):
        depth += (c == "{") - (c == "}")
        if c == ";" and depth == 0:
            d = " ".join(body[at:i].split())
            at = i + 1
            m = re.search(r"\(\s*\*+\s*(\w+)", d) if "(" in re.sub(r"\[[^\]]*\]", "", d) else None
            out.append([m.group(1) if m else re.findall(r"(\w+)\s*(?:\[[^\]]*\]\s*)*$", d)[0], d])
    return out
