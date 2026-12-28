"""List Fightcade's replays of the game (its site's searchquarks), a page at a time, into a JSON file.

  python -I tools/fcreplay/fclist.py OUT.json [--pages=2] [--limit=15] [--offset=0] [--best]
      [--game=flycast_cvsgd]     flycast_capsnk: the original Capcom vs. SNK's
The site wants a browser's Cloudflare clearance: FCR_AUTH names a folder with fc_cookie.txt (the cf_clearance
cookie) and fc_useragent.txt (the user agent of the browser it is bound to). They are read here and sent to
fightcade.com only, never printed. The list holds players' names: keep it out of the repo.
"""
import json, os, sys, time, urllib.error, urllib.request

API = "https://www.fightcade.com/api/"
GAME = "flycast_cvsgd"        # --game


def auth():
    d = os.environ.get("FCR_AUTH")
    if not d:
        sys.exit("fclist: set FCR_AUTH to the folder with fc_cookie.txt and fc_useragent.txt")
    cookie = open(os.path.join(d, "fc_cookie.txt")).read().strip()
    agent = open(os.path.join(d, "fc_useragent.txt")).read().strip()
    return cookie, agent


def page(offset, limit, best, cookie, agent):
    body = {"req": "searchquarks", "offset": offset, "limit": limit, "gameid": GAME}
    if best:
        body["best"] = True
    req = urllib.request.Request(API, data=json.dumps(body).encode(), method="POST", headers={
        "Accept": "application/json, text/plain, */*", "Content-Type": "application/json;charset=UTF-8",
        "Origin": "https://www.fightcade.com", "Referer": "https://www.fightcade.com/game/" + GAME,
        "User-Agent": agent, "Cookie": cookie})
    try:
        with urllib.request.urlopen(req, timeout=20) as r:
            return json.loads(r.read().decode("utf-8"))["results"]["results"]
    except urllib.error.HTTPError as e:
        sys.exit("fclist: HTTP %d (a 403 is the clearance: a fresh cookie from the browser)" % e.code)


def main():
    global GAME
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    opts = dict((a[2:].split("=", 1) + [""])[:2] for a in sys.argv[1:] if a.startswith("--"))
    GAME = opts.get("game", GAME)
    cookie, agent = auth()
    limit, at, rows = int(opts.get("limit", 15)), int(opts.get("offset", 0)), []
    for n in range(int(opts.get("pages", 2))):
        if n:
            time.sleep(5)       # politely: a page at a time
        got = page(at, limit, "best" in opts, cookie, agent)
        rows += got
        at += len(got)
        if len(got) < limit:
            break
    json.dump(rows, open(args[0], "w", encoding="utf-8"), indent=1)
    print("fclist: %d replays" % len(rows))


if __name__ == "__main__":
    main()
