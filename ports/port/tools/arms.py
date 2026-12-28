"""One program's source out of the shared tree: the arms its macros choose (#ifdef CVS1, TARGET_DC...) and the forms
ver.h's VER( pro, cvs ) and its like stand for written out, so that the port's lists describe the code each program
has. Lines keep their numbers. A condition on anything else, and every other macro, stays as it is.

usage: arms.py DECOMP SRC.c OUT.c [MACRO ...]
Written for this port.
"""
import re
import sys
from functools import lru_cache
from pathlib import Path

C_TEXT = dict(encoding="cp932", errors="surrogateescape")
OURS = re.compile(r"(CVS1(_\w+)?|TARGET_DC)$")
SKIP = re.compile(r"/\*.*?\*/|//[^\n]*|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'", re.S)


def value(cond, given):
    """A directive's condition, True or False, or None where it asks for more than the program's macros."""
    kind, rest = cond
    rest = re.sub(r"/\*.*?(\*/|$)|//.*", "", rest.replace("\\\n", " ")).strip()
    if kind in ("ifdef", "ifndef"):
        return None if not OURS.match(rest) else (rest in given) == (kind == "ifdef")
    names = re.findall(r"defined\s*\(\s*(\w+)\s*\)", rest)
    left = re.sub(r"defined\s*\(\s*\w+\s*\)|&&|\|\||!|\(|\)|\s", "", rest)
    if not names or left or not all(OURS.match(n) for n in names):
        return None
    e = re.sub(r"defined\s*\(\s*(\w+)\s*\)", lambda m: str(m[1] in given), rest)
    return bool(eval(e.replace("&&", " and ").replace("||", " or ").replace("!", " not "), {"__builtins__": {}}))


def choose(text, given):
    """The arms of the program's own conditions taken: the others, and the directives, left as empty lines."""
    lines, out, stack = text.split("\n"), [], []
    given = set(given)
    i = 0
    while i < len(lines):
        n = 1
        while lines[i + n - 1].rstrip("\r").endswith("\\") and i + n < len(lines):
            n += 1
        whole = "\n".join(lines[i:i + n])
        m = re.match(r"[ \t]*#[ \t]*(ifdef|ifndef|if|elif|else|endif|define)\b((?:.|\n)*)", whole)
        live = all(s["on"] for s in stack)
        kind = m[1] if m else None
        keep = live
        if kind in ("if", "ifdef", "ifndef"):
            v = value((kind, m[2]), given)
            stack.append({"ours": v is not None, "on": v is not False, "done": v is True})
            keep = live and v is None
        elif kind in ("elif", "else") and stack:
            s = stack[-1]
            above = all(t["on"] for t in stack[:-1])
            if s["ours"]:
                v = True if kind == "else" else value(("if", m[2]), given)
                if v is None:
                    raise SyntaxError("a condition of ours with an arm that is not: %s" % whole)
                s["on"] = v and not s["done"]
                s["done"] = s["done"] or v
                keep = False
            else:
                keep = above
        elif kind == "endif" and stack:
            s = stack.pop()
            keep = all(t["on"] for t in stack) and not s["ours"]
        elif kind == "define" and live:
            d = re.match(r"\s*(CVS1_\w+)\s*(/\*.*)?$", m[2])
            if d:
                given.add(d[1])
        out += lines[i:i + n] if keep else ["\r" if l.endswith("\r") else "" for l in lines[i:i + n]]
        i += n
    return "\n".join(out), given


@lru_cache
def forms(decomp, macros):
    """ver.h for the program: its macros with those ver.h adds, and each NAME( a, b ) that stands for one of its
    arguments or nothing: name -> (how many, which)"""
    path = Path(decomp) / "include/ver.h"
    if not path.is_file():      # a decomp of one game
        return frozenset(macros), {}
    text, given = choose(path.read_text(**C_TEXT), macros)
    picks = {}
    for m in re.finditer(r"^#define (\w+)\(([^)]*)\)[ \t]*([^\n]*)", text, re.M):
        params = [p.strip() for p in m[2].split(",")]
        body = re.sub(r"/\*.*", "", m[3]).strip()
        if not body or body in params:
            picks[m[1]] = (len(params), params.index(body) if body else None)
    return frozenset(given), picks


def close(text, i):
    """(the ends of the arguments, past the bracket) of a call whose ( is at i"""
    depth, ends = 0, []
    while i < len(text):
        m = SKIP.match(text, i)
        if m:
            i = m.end()
            continue
        c = text[i]
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
            if depth == 0:
                return ends + [i], i + 1
        elif c == "," and depth == 1:
            ends.append(i)
        i += 1
    raise SyntaxError("a bracket left open")


def spell(text, picks):
    """The text with ver.h's choices written out"""
    if not picks:
        return text
    use = re.compile(SKIP.pattern + r"|\b(%s)[ \t]*\(" % "|".join(sorted(picks, key=len, reverse=True)), re.S)
    out, pos = [], 0
    for m in iter(lambda: use.search(text, pos), None):
        line = text.rfind("\n", 0, m.start()) + 1
        if not m[1] or text[line:m.start()].lstrip().startswith("#undef"):
            out.append(text[pos:m.end()])
            pos = m.end()
            continue
        ends, after = close(text, m.end() - 1)
        n, which = picks[m[1]]
        starts = [m.end()] + [e + 1 for e in ends[:-1]]
        if len(ends) != n:
            raise SyntaxError("%s with %d arguments" % (m[1], len(ends)))
        new = "" if which is None else spell(text[starts[which]:ends[which]], picks).strip()
        out += [text[pos:m.start()], new, "\n" * (text.count("\n", m.start(), after) - new.count("\n"))]
        pos = after
    return "".join(out) + text[pos:]


def program_text(text, decomp, macros, name=""):
    """A file's text as the program with these macros has it"""
    given, picks = forms(str(decomp), tuple(sorted(macros)))
    return text if name == "ver.h" else spell(choose(text, given)[0], picks)


def main():
    decomp, src, out = sys.argv[1:4]
    text = program_text(Path(src).read_bytes().decode(C_TEXT["encoding"], C_TEXT["errors"]), decomp, sys.argv[4:], Path(src).name)
    Path(out).write_bytes(text.encode(C_TEXT["encoding"], C_TEXT["errors"]))


if __name__ == "__main__":
    main()
