"""A replay's pictures in Flycast beside the port's of the same game frames, which fcstat.py's states can't show
(a texture not loaded, a sprite missing).

  python -I tools/fcreplay/fcpics.py DUMPDIR PICDIR OUTDIR [--match=N] [--all] [--j=4]
DUMPDIR: fcrun.py's; PICDIR: its --pics folder, four pictures in a row of each few hundred replay frames. Each match
runs in the port twice, as fcstat.py runs it: for its frames' numbers, then for their pictures. Flycast draws a frame
or two after the game made it, so each is tried at a few lags, and the four's best one kept. OUTDIR/pics.txt: for
each four the match, the lag and the share of pixels off by more than 48 in a channel; the worst eight go side by side (Flycast,
the port, the difference) into OUTDIR/worst.png, with --all every one into OUTDIR/pair_N.png.
FCR_BUILD, CVSPRO_DECOMP, CVSPRO_ROM: as fcstat.py's. Needs Pillow (run it without -I if it is a user package).
"""
import glob, os, re, struct, sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import fcstat  # noqa: E402
from PIL import Image, ImageChops  # noqa: E402

LAGS = range(-3, 3)


def trace_frames(path):
    """the frame each of the trace's records was made in"""
    size = 8 + sum(n for _, n in fcstat.DUMP)
    data = open(path, "rb").read()
    return [struct.unpack_from("<I", data, i + 4)[0] for i in range(0, len(data) - size + 1, size)]


def off(a, b):
    """the share of pixels off by more than 48, and the difference"""
    d = ImageChops.difference(a, b)
    m = [c.point(lambda v: 255 if v > 48 else 0) for c in d.split()]
    m = ImageChops.lighter(ImageChops.lighter(m[0], m[1]), m[2])
    return m.histogram()[255] / (a.width * a.height), d


def load(path):
    im = Image.open(path).convert("RGB")
    if path.endswith(".ppm"):          # OpenGL's rows, from the bottom
        im = im.transpose(Image.FLIP_TOP_BOTTOM)
    return im if im.size == (640, 480) else im.resize((640, 480), Image.BOX)


def pictures(match, have, out, exe):
    """the match's fours: (share off, what, the row of pictures)"""
    text = fcstat.script(match, 2)
    fcstat.run_port(text, out, exe)
    port = trace_frames(os.path.join(out, "trace.bin"))
    os.remove(os.path.join(out, "trace.bin"))
    at, base = [], 0            # (Dojo's frame, the port's)
    for r in match.rounds:
        for k, f in enumerate(r.frames[1:]):       # the port's trace starts at the round's second frame
            if base + k < len(port):
                at.append((f["head"][0], port[base + k]))
        base += len(r.frames) - 1
    index = dict((fn, i) for i, (fn, _) in enumerate(at))
    fours = []
    for fn in sorted(have):
        if fn in index and not (fours and fn - fours[-1][0] < 4):
            i = index[fn]
            if i + min(LAGS) >= 0 and i + 4 + max(LAGS) < len(at) and all(n in have for n in range(fn, fn + 4)):
                fours.append((fn, i))
    shots = sorted(set(at[j][1] for _, i in fours for j in range(i + min(LAGS), i + 5 + max(LAGS))))
    rows = []
    if not shots:
        return rows
    fcstat.run_port(text, out, exe, blank=False, more={"CVSPRO_SHOT": ",".join(map(str, shots))})
    for fn, i in fours:
        ours = {}
        for j in range(i + min(LAGS), i + 5 + max(LAGS)):
            p = os.path.join(out, "shot_%d.bmp" % at[j][1])
            if os.path.exists(p):
                ours[j] = load(p)
        # each picture's own nearest: a frame the board took two fields for moves those after it
        best = None
        for n in range(4):
            a = load(have[fn + n])
            for j in ours:
                if min(LAGS) <= j - i - n <= max(LAGS):
                    share, diff = off(a, ours[j])
                    if best is None or share < best[0][0]:
                        best = ((share, diff), j - i - n, a, ours[j])
        if best is None:
            continue
        (share, diff), lag, a, b = best
        row = Image.new("RGB", (1920, 480))
        for n, im in enumerate((a, b, diff.point(lambda v: min(255, v * 3)))):
            row.paste(im, (640 * n, 0))
        rows.append((share, "match %d stage %d frame %d lag %d" % (match.n, match.stage, fn, lag), row))
    for n in shots:
        p = os.path.join(out, "shot_%d.bmp" % n)
        if os.path.exists(p):
            os.remove(p)
    return rows


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    opts = dict((a[2:].split("=", 1) + [""])[:2] for a in sys.argv[1:] if a.startswith("--"))
    dump, pics, out = args
    out = os.path.abspath(out)
    os.makedirs(out, exist_ok=True)
    exe = os.path.join(fcstat.BUILD, "cvspro.exe")
    fcstat.set_up(exe)
    matches = fcstat.read_matches(dump, int(opts["match"]) if "match" in opts else None)
    have = dict((int(re.findall(r"\d+", os.path.basename(p))[0]), p) for p in glob.glob(os.path.join(pics, "fc_*.ppm")))
    with ThreadPoolExecutor(int(opts.get("j", "4"))) as ex:
        done = ex.map(lambda m: pictures(m, have, os.path.join(out, "match_%d" % m.n), exe), matches)
        rows = [r for rs in done for r in rs]
    lines = ["%s: %.3f%% off" % (what, 100 * share) for share, what, _ in rows]
    open(os.path.join(out, "pics.txt"), "w").write("\n".join(lines) + "\n")
    rows.sort(key=lambda r: -r[0])
    print("%d matches, %d fours; the worst:" % (len(matches), len(rows)))
    print("\n".join("  %s: %.3f%% off" % (what, 100 * share) for share, what, _ in rows[:4]))
    if "all" in opts:
        for _, what, row in rows:
            row.save(os.path.join(out, what.replace(" ", "_") + ".png"))
    if rows:
        sheet = Image.new("RGB", (1440, 360 * min(8, len(rows))))
        for n, (_, _, row) in enumerate(rows[:8]):
            sheet.paste(row.resize((1440, 360)), (0, 360 * n))
        sheet.save(os.path.join(out, "worst.png"))


if __name__ == "__main__":
    main()
