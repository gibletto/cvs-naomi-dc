"""The Dreamcast program's text that its English patch changes, kept outside the program for port/dc/dc_eng.c to
fill at each start: from the player's patched program, or with the game's own Japanese.

usage: english.py DECOMP TEXT.tsv OUT.c SRC.c ...

TEXT.tsv (port/data/english_text.tsv) has no text: a row is a module, which of its string literals (counted from 0
through the file), the CRC-32 of the Japanese there, where the English is in the patched 1ST_READ.BIN, and the room
kept for either. `named` (for fmac.py's host copy of a module) gives each of those literals as its place in
port_eng_text, and OUT.c is that buffer with its list and the Japanese, from the decompilation's C as it is built.
"""
import re
import sys
import zlib
from pathlib import Path

import arms

SKIP = re.compile(r"/\*.*?\*/|//[^\n]*|^[ \t]*#(?:[^\n]*\\\n)*[^\n]*|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'",
                  re.S | re.M)
ESCAPE = re.compile(rb"\\(?:x([0-9a-fA-F]+)|([0-7]{1,3})|(.))", re.S)
NAMED = {b"n": 10, b"t": 9, b"r": 13, b"a": 7, b"b": 8, b"f": 12, b"v": 11}


def value(literal):
    """A literal's bytes in Shift JIS, whose second bytes may be a backslash's."""
    out = bytearray()
    for part in re.split(r"(\\(?:x[0-9a-fA-F]+|[0-7]{1,3}|.))", literal[1:-1]):
        if part.startswith("\\"):
            h, o, c = ESCAPE.fullmatch(part.encode("cp932")).groups()
            out.append(int(h, 16) & 255 if h else int(o, 8) if o else NAMED.get(c, c[0]))
        else:
            out += part.encode("cp932", "surrogateescape")
    return bytes(out)


def rows(path):
    """The list, with each row's place in the buffer: (module, literal, CRC, address, room, place)"""
    at, out = 0, []
    for line in Path(path).read_text().splitlines():
        module, n, crc, address, room = line.split("\t")
        out.append((module, int(n), int(crc, 16), int(address, 16), int(room), at))
        at += int(room)
    return out


def listed(text, module, path):
    """(match, bytes, row) of each literal of a module's text that the list has"""
    want = {r[1]: r for r in rows(path) if r[0] == module}
    out = []
    for n, m in enumerate(m for m in SKIP.finditer(text) if m[0][0] == '"'):
        if n in want:
            v = value(m[0])
            if zlib.crc32(v) != want[n][2] or len(v) >= want[n][4]:
                sys.exit(f"{module}: its literal {n} is not the one {path} lists")
            out.append((m, v, want.pop(n)))
    if want:
        sys.exit(f"{module}: {path} lists literals past its last")
    return out


def joined(text):
    """The text with a name the module gives a string ( "Stage of " DICTATOR ) as part of the literal beside it."""
    names = dict(re.findall(r'^#define[ \t]+(\w+)[ \t]+"([^"\\\n]*)"[ \t\r]*(?:/\*.*)?$', text, re.M))
    if not names:
        return text
    word = r"\b(?:%s)\b" % "|".join(names)
    run = re.compile(r'"[^"\\\n]*"(?:[ \t]+(?:"[^"\\\n]*"|%s))+|%s(?:[ \t]+"[^"\\\n]*")+' % (word, word))

    def one(m):
        return '"' + "".join(names.get(p, p[1:-1]) for p in re.findall(r'"[^"\n]*"|\w+', m[0])) + '"'
    return "\n".join(l if l.lstrip().startswith("#") else run.sub(one, l) for l in text.split("\n"))


def named(text, module, path):
    """The module's text (joined) with each listed literal as its place in port_eng_text."""
    for m, _, r in reversed(listed(text, module, path)):
        text = text[:m.start()] + f"( port_eng_text + {r[5]} )" + text[m.end():]
    return text


def main():
    decomp, path, out = sys.argv[1:4]
    srcs = {Path(s).stem: Path(s) for s in sys.argv[4:]}
    every = rows(path)
    c = ["/* made by port/tools/english.py: see it and port/dc/dc_eng.c */", '#include "naomi_host.h"', "",
         f"char port_eng_text[{every[-1][5] + every[-1][4]}];", "const ENG_TEXT port_eng_list[] = {"]
    for module in dict.fromkeys(r[0] for r in every):
        for _, v, r in listed(joined(arms.program_text(srcs[module].read_text(**arms.C_TEXT), decomp, ["TARGET_DC"])),
                              module, path):
            text = "".join(f"\\{b:03o}" for b in v)
            c.append(f'    {{ {r[5]}, {r[4]}, {r[3]:#010x}u, "{text}" }},')
    c += ["    { 0, 0, 0, NULL }", "};", ""]
    Path(out).write_text("\n".join(c), newline="\n")


if __name__ == "__main__":
    main()
