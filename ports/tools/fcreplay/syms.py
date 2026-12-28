"""The arcade program's symbols (the decomp's link map and symbols.txt) and the same names in the port's executable, to turn a pointer of the board's into the port's."""
import bisect, os, re, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from game import GAME  # noqa: E402

NM = os.environ.get("FCR_NM", "C:/msys64/mingw32/bin/nm.exe")     # the executable's own binutils' nm
FILES = 0x0C318000      # from here main RAM holds the files the game loads, at the same addresses in both
PROGRAM = 0x0C021000    # and below the program, the system's area (and words that are not pointers)

# file statics that symbols.txt has no line for: o_sub1.c's, and statics.py's
STATICS = [(GAME["krnd"], "Krnd0"), (GAME["krnd"] + 2, "Krnd1")]
STATICS += [(int(r[0], 16), r[1]) for r in (x.split("\t") for x in open(
    os.path.join(os.path.dirname(os.path.abspath(__file__)), GAME["statics"])))]


def nm(path):
    out = []
    for line in subprocess.run([NM, path], capture_output=True, text=True).stdout.splitlines():
        p = line.split()
        if len(p) == 3:
            out.append((int(p[0], 16), p[1], p[2].lstrip("_")))
    return out


class Symbols:
    def __init__(self, decomp, exe, arc_o):
        self.arcade = []
        link_map = os.path.join(decomp, "build", GAME["map"])
        for line in open(link_map):
            m = re.match(r"\s*_(\w+)\s+H'([0-9A-F]{8})\s+(DAT|ENT)", line)
            if m:
                self.arcade.append((int(m.group(2), 16), m.group(1)))
        data = min(int(m.group(1), 16) for m in re.finditer(r"(?m)^[BCDR]\s+H'([0-9A-F]{8})",
                                                              open(link_map).read()))
        self.port = self._port(exe, arc_o)
        # symbols.txt's names: in the program's code its routines; past it the statics the map leaves out,
        # those the port has
        self.routines, module, statics = {}, None, []
        for line in open(os.path.join(decomp, GAME["symbols"])):
            p = line.split("#")[0].split()
            if len(p) >= 2:
                module = p[2] if len(p) >= 3 else module
                if int(p[0], 16) < data:
                    self.routines.setdefault(int(p[0], 16), (p[1], module))
                elif p[1] in self.port:
                    statics.append((int(p[0], 16), p[1]))
        statics += [(a, n) for a, n in STATICS if n in self.port]
        self.code = set(n for n, _ in self.routines.values())
        self.arcade = [(a, n) for a, n in self.arcade if a >= data and n in self.port]
        names = set(n for _, n in self.arcade)
        self.arcade = sorted(self.arcade + [(a, n) for a, n in statics if n not in names])
        self.addrs = [a for a, _ in self.arcade]
        self.by_name = dict((n, a) for a, n in self.arcade)
        self.sizes = {}
        self.port_addrs = sorted(set(self.port.values()))
        with open(exe, "rb") as f:
            head = f.read(20)
        self.thumb = int(head[:4] == b"\x7fELF" and head[18] == 40)    # an ARM build's code is Thumb: its pointers odd

    @staticmethod
    def _port(exe, arc_o):
        """Each name's address in the executable: the arcade program's copy, by the shift of each section of
        arc.o that most of its names agree on; names in the executable once are taken as they are. A name with
        a copy in each program votes for each copy's shift a part, so where two programs' sections are laid out
        alike (the ARM build's .rodata) the names in the executable once decide."""
        ex = {}
        for a, _, n in nm(exe):
            ex.setdefault(n, []).append(a)
        arc = [(a, t.lower(), n) for a, t, n in nm(arc_o)]     # a section's local and global names together
        count = {}
        for _, t, n in arc:
            count[(t, n)] = count.get((t, n), 0) + 1
        out = {}
        for sect in set(t for _, t, _ in arc if t in "tbdr"):
            names = [(a, n) for a, t, n in arc if t == sect and n in ex and count[(t, n)] == 1]
            votes = {}
            for a, n in names:
                for e in ex[n]:
                    votes[e - a] = votes.get(e - a, 0) + 1 / len(ex[n])
            if not votes:
                continue
            shift = max(votes, key=votes.get)
            for a, n in names:
                if a + shift in ex[n]:
                    out.setdefault(n, a + shift)
        for n, adrs in ex.items():
            if n not in out and len(adrs) == 1:
                out[n] = adrs[0]
        return out

    def addr(self, name):
        """the name's address in the board's RAM"""
        return self.by_name[name]

    def size(self, name):
        """The bytes a name holds: to the next name in the arcade program, or in the port, whichever is less."""
        if name not in self.sizes:
            a = self.by_name[name]
            i = bisect.bisect_right(self.addrs, a)
            n1 = self.addrs[i] - a if i < len(self.addrs) else 1 << 20
            p = self.port[name]
            j = bisect.bisect_right(self.port_addrs, p)
            self.sizes[name] = min(n1, self.port_addrs[j] - p if j < len(self.port_addrs) else n1)
        return self.sizes[name]

    def where(self, ptr):
        """The arcade symbol a pointer falls in, and how far in."""
        i = bisect.bisect_right(self.addrs, ptr) - 1
        if i < 0:
            return None, 0
        return self.arcade[i][1], ptr - self.arcade[i][0]

    def translate(self, ptr):
        """A pointer in the board's RAM as the port's; below the program or in its files as it is; None when
        the port has no such place (a routine's middle, a static the map leaves out)."""
        if ptr < PROGRAM or ptr >= FILES:
            return ptr
        if ptr in self.routines:
            r = self.port.get(self.routines[ptr][0])
            return r | self.thumb if r is not None else None
        name, off = self.where(ptr)
        if name is None or name not in self.port or name in self.code:
            return None
        if off >= self.size(name):
            return None
        return self.port[name] + off
