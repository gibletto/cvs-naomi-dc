"""Play a Fightcade replay in Flycast Dojo 6, minimised and without focus, as Fightcade plays one: Dojo
spectates the stream (fcspec.py's) from a local server. Each frame's RAM area (scrd.py's FROM and SIZE) is kept
in SCRD archives, OUTDIR/game_N.scrd.

  python -I tools/fcreplay/fcrun.py STREAM OUTDIR [--fc=DIR] [--timeout=3600] [--set=cvsgd] [--pics=N]
STREAM may instead be a .flyreplay (mkreplay.py's, with --set=cvsgd), played in Dojo 7's replay mode.
DIR (FCR_FC) holds Dojo 6's flycast.exe built with core/dojo/scrd_dump.cpp, data/cvsgd.state.net (the net state
the stream names) and ROMs/ with cvsgd.zip, cvsgd/ (its GD-ROM image) and naomi.zip. FCR_MINGW: the MinGW runtime's
folder. --pics=N: also the pictures of 4 frames in a row of every N, in OUTDIR/pics (fcpics.py; a Dojo with FC_SHOTS).
"""
import os, shutil, socket, struct, subprocess, sys, threading, time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import scrd  # noqa: E402
from flyreplay import strings, string, SPECTATE_START, PLAYER_INFO  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
FC = os.environ.get("FCR_FC", os.path.join(ROOT, "build", "fcrun"))
MINGW = os.environ.get("FCR_MINGW", "C:/msys64/mingw64/bin")
SET = "cvsgd"
CONFIG = {
    "dojo:Enable": "yes", "dojo:Receiving": "yes", "dojo:ActAsServer": "no", "dojo:SpectatorIP": "127.0.0.1",
    "dojo:NetBeacon": "no", "dojo:AutoLoadNetState": "yes", "dojo:ShowReplayInputDisplay": "no",
    "audio:backend": "null", "config:rend.vsync": "no", "config:aica.LimitFPS": "no", "config:Dynarec.Enabled": "yes",
    "config:rend.FixedFrequency": "0", "log:LogToFile": "yes",
}


# the net state Fightcade's replays of the set start from (Dojo's netplay save states, by commit): the stream names
# none, and Dojo would look one up by the quark's date; DIR/data holds it as cvsgd.state.net and cvsgd.state.net.COMMIT
COMMIT = "fd8f087bc24f4793e2fe176a6164a309c1eb969b"


def stream6(data):
    """The stream's messages for Dojo 6, the players' names left out and the net state's commit named."""
    at, out = 0, []
    while at + 12 <= len(data):
        size, seq, cmd = struct.unpack_from("<III", data, at)
        body = data[at + 12:at + 12 + size]
        at += 12 + size
        if cmd == PLAYER_INFO:
            continue
        if cmd == SPECTATE_START:
            (game, _, _, quark, code), o = strings(body, 4, 5)
            (md5, commit), _ = strings(body, o + 4, 2)
            names = b"".join(string(x) for x in (game, "p1", "p2", quark, code))
            body = body[:4] + names + body[o:o + 4] + string(md5) + string(commit or COMMIT)
        out.append(struct.pack("<III", len(body), seq, cmd) + body)
    return out


def serve(stream):
    """A local spectator server for one connection: it takes the request and sends the stream, a message each
    10 ms after the first 20 (Dojo 6 waits on its buffer again if it all comes before it starts)."""
    srv = socket.socket()
    srv.bind(("127.0.0.1", 0))
    srv.listen(1)

    def one():
        c, _ = srv.accept()
        c.recv(4096)
        for n, m in enumerate(stream6(open(stream, "rb").read())):
            c.sendall(m)
            if n >= 20:
                time.sleep(0.01)
        try:
            while c.recv(4096):     # Dojo's keepalives, till it quits
                pass
        except OSError:
            pass
        c.close()
        srv.close()
    threading.Thread(target=one, daemon=True).start()
    return srv.getsockname()[1]


def run(stream, out, fc=FC, timeout=3600, game=SET, pics=0):
    """stream: fcspec's stream, or a .flyreplay file (Dojo 7's replay mode: mkreplay's, from power on)"""
    stream, out = os.path.abspath(stream), os.path.abspath(out)
    shutil.rmtree(out, ignore_errors=True)
    os.makedirs(out)
    cfg = os.path.join(fc, "emu.cfg")
    if not os.path.exists(cfg):
        open(cfg, "w").close()
    roms = os.path.join(fc, "ROMs")
    cfgs = dict(CONFIG, **{"config:Dreamcast.ContentPath": roms})
    if stream.endswith(".flyreplay"):
        for k in ("dojo:Enable", "dojo:Receiving", "dojo:ActAsServer", "dojo:SpectatorIP"):
            del cfgs[k]
        cfgs.update({"dojo:Replay": "yes", "dojo:ReplayFilename": stream, "dojo:AutoLoadNetState": "no"})
    else:
        cfgs["dojo:SpectatorPort"] = str(serve(stream))
    args = [os.path.join(fc, "flycast.exe")]
    for k, v in cfgs.items():
        args += ["-config", "%s=%s" % (k, v)]
    args.append(os.path.join(roms, game + ".zip"))
    env = dict(os.environ, FC_SCRD=out, FC_SCRD_FROM=hex(scrd.FROM), FC_SCRD_SIZE=hex(scrd.SIZE),
               PATH=MINGW + ";" + os.environ.get("PATH", ""))
    if pics:
        os.makedirs(os.path.join(out, "pics"))
        env.update(FC_SHOTS=os.path.join(out, "pics"), FC_SHOT_EVERY=str(pics))
        args[1:1] = ["-config", "config:rend.Resolution=480", "-config", "config:pvr.rend=0"]
    si = subprocess.STARTUPINFO()
    si.dwFlags, si.wShowWindow = subprocess.STARTF_USESHOWWINDOW, 7     # minimised, without taking focus
    with open(os.path.join(out, "run.log"), "w") as log:
        p = subprocess.Popen(args, cwd=fc, env=env, startupinfo=si, stdout=log, stderr=subprocess.STDOUT)
        try:
            rc = p.wait(timeout=timeout)
        except subprocess.TimeoutExpired:
            p.kill()
            rc = "timeout"
    done = os.path.exists(os.path.join(out, "done"))
    print("fc: exit %s, %s" % (rc, "replay played" if done else "replay not finished"))
    return done


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    opts = dict((a[2:].split("=", 1) + [""])[:2] for a in sys.argv[1:] if a.startswith("--"))
    sys.exit(0 if run(args[0], args[1], opts.get("fc", FC), int(opts.get("timeout", 3600)), opts.get("set", SET),
                      int(opts.get("pics", 0))) else 1)


if __name__ == "__main__":
    main()
