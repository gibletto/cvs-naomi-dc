"""Fetch a Fightcade replay as Flycast Dojo spectates one: a SPECTATE_REQUEST for the quark to Fightcade's
server, then its messages saved as they come (a Dojo 6 stream, which flyreplay.py reads).

  python -I tools/fcreplay/fcspec.py QUARK OUT [--port=7007] [--idle=20] [--game=cvsgd]
QUARK is the replay's quark id (fclist.py's quarkid); the stream starts with the players' names, so keep OUT
out of the repo.
"""
import socket, struct, sys, time

HOST = "ggpo.fightcade.com"
SPECTATE_REQUEST = 4


def string(s):
    b = s.encode() + b"\0"
    return struct.pack("<I", len(b)) + b


def fetch(quark, out, port=7007, game="cvsgd", idle=20):
    body = string(quark) + string("") + string(game)
    s = socket.create_connection((HOST, port), timeout=15)
    s.sendall(struct.pack("<III", len(body), 1, SPECTATE_REQUEST) + body)
    s.settimeout(idle)
    total, t0 = 0, time.time()
    with open(out, "wb") as f:
        while True:
            try:
                b = s.recv(65536)
            except socket.timeout:
                break       # the server keeps the line open after the last message
            except OSError as e:
                print("fcspec: %s" % e)
                break
            if not b:
                break
            f.write(b)
            total += len(b)
    s.close()
    print("fcspec: %d bytes in %.0f s" % (total, time.time() - t0))
    return total


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    opts = dict(a[2:].split("=", 1) for a in sys.argv[1:] if a.startswith("--"))
    n = fetch(args[0], args[1], int(opts.get("port", 7007)), opts.get("game", "cvsgd"), int(opts.get("idle", 20)))
    sys.exit(0 if n else 1)


if __name__ == "__main__":
    main()
