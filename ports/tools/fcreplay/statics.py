"""The arcade addresses of the modules' file statics, which symbols.txt has no line for: statics.tsv, which syms.py reads.

  python -I tools/fcreplay/statics.py > tools/fcreplay/statics.tsv     (CVSPRO_DECOMP: the decomp, built)
  FCR_GAME=capsnk python -I tools/fcreplay/statics.py > tools/fcreplay/statics_cvs1.tsv      the original's
SHC lays a module's .bss out by first declaration. The sizes are gcc's; a module counts only if its layout ends where the
link map says and its globals land on their own addresses. The others are named on stderr.
"""
import concurrent.futures, os, re, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from game import GAME, GCC  # noqa: E402

DECOMP = os.environ.get("CVSPRO_DECOMP", "..")
PORT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def ranges():
    """Each module's .bss: name -> (first, size). In the map a module's name is on the line after its range."""
    out, last = {}, None
    for line in open(os.path.join(DECOMP, "build", GAME["map"]), errors="replace"):
        m = re.match(r"\s+H'([0-9A-F]{8})\s+-\s+H'[0-9A-F]{8}\s+H'([0-9A-F]{8})", line)
        if m:
            last = int(m.group(1), 16), int(m.group(2), 16)
        elif last and re.match(r"\s+(\w+)\s+\1\s*$", line):
            if last[0] >= 0x0C1E0000:
                out.setdefault(line.split()[0], []).append(last)
            last = None
    return out


def objects(path):
    """The module's uninitialised objects by gcc: name -> (size, align, static)"""
    env = dict(os.environ, PATH=os.path.dirname(GCC) + ";" + os.environ["PATH"])
    r = subprocess.run([GCC, "-std=gnu89", "-w", "-O0", "-fcommon", "-S", "-o", "-", "-include",
                        PORT + "/port/include/port_prefix.h", "-Iinclude", "-I" + PORT + "/port/include", "-iquote", "src"] + ["-D" + m for m in GAME["macros"]] + [
                        path], cwd=DECOMP, capture_output=True, text=True, env=env)
    out = {}
    for kind, name, size, al in re.findall(r"^\s*\.(l?comm)\s+_([A-Za-z_]\w*),\s*(\d+)(?:,\s*(\d+))?", r.stdout, re.M):
        out[name] = int(size), (int(al) if kind == "lcomm" else 1 << int(al)) if al else 4, kind == "lcomm"
    return out


def source(mod):
    """The game's own copy of a module, or the one it shares"""
    return next((d + "/" + mod + ".c" for d in GAME["src"] if os.path.exists(os.path.join(DECOMP, d, mod + ".c"))), None)


def layout(mod, spots, known):
    text = open(os.path.join(DECOMP, source(mod)), encoding="utf-8", errors="replace").read()
    text = re.sub(r"/\*.*?\*/", lambda m: " " * len(m.group(0)), text, flags=re.S)
    objs = objects(source(mod))
    if not any(o[2] for o in objs.values()):
        return None
    where = {n: re.search(r"^(?:static|extern)?[ \t]*[A-Za-z_][\w \t*,\[\]]*?[\s*(,]%s\b[^;(=]*;" % n, text, re.M) for n in objs}
    order = sorted((n for n in objs if where[n]), key=lambda n: where[n].start())
    for small in (False, True):         # gcc rounds big objects' places up; SHC only to the type's own
        at, out = 0, []
        for n in order:
            size, al, static = objs[n]
            al = min(al, 4) if not small else min(al, 4, size & -size)
            at = (at + al - 1) & ~(al - 1)
            out.append((n, at, size, static))
            at += size
        for first, size in spots:
            if at == size and all(known.get(n, first + a) == first + a for n, a, _, s in out if not s):
                return [(first + a, n, k) for n, a, k, s in out if s]
    return []


def main():
    known = {}
    for line in open(os.path.join(DECOMP, GAME["symbols"])):
        p = line.split()
        if len(p) >= 2 and re.fullmatch(r"[0-9A-Fa-f]{8}", p[0]):
            known[p[1]] = int(p[0], 16)
    spots = ranges()
    mods = [m for m in sorted(spots) if source(m)]
    with concurrent.futures.ThreadPoolExecutor(8) as ex:
        found = list(ex.map(lambda m: layout(m, spots[m], known), mods))
    for m, rows in zip(mods, found):
        if rows == []:
            print("no layout: %s" % m, file=sys.stderr)
        for a, n, k in rows or []:
            print("%08X\t%s\t%d\t%s" % (a, n, k, m))


if __name__ == "__main__":
    main()
