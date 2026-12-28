#!/usr/bin/env python3
"""
CVSPRO OSC endpoint simulator.

Sends the messages port/sdl/osc.c sends (OSC.md), one bundle a frame, from a made-up match
(health draining, supers building, a round clock, KOs, round wins), so a receiver (TouchDesigner, Chataigne,
an LED display) can be set up without the game, on any machine with Python 3.

Usage:
    python3 osc-sim.py                       # -> 127.0.0.1:9000, arcade mode, ~60 fps
    python3 osc-sim.py --host scoreboard-pc --port 9000
    python3 osc-sim.py --p1 Ryu --p2 Sakura --fps 60 --mode dc
    python3 osc-sim.py --p1 13 --p2 34       # by character id
"""
import argparse
import random
import socket
import struct
import sys
import time

# character id -> name, copied verbatim from osc.c's pl_name[35]
PL_NAME = [
    "Ryu", "Ken", "Chun-Li", "Guile", "Zangief", "Dhalsim", "E. Honda",
    "Blanka", "Vega", "Sagat", "M. Bison", "Sakura", "Cammy", "Akuma",
    "Morrigan", "Evil Ryu", "Kyo", "Iori", "Terry", "Ryo", "Mai", "Kim",
    "Geese", "Yamazaki", "Raiden", "Rugal", "Vice", "Benimaru", "Yuri",
    "King", "Nakoruru", "Orochi Iori", "Balrog", "Dan", "Joe",
]
GROOVE_NAMES = ["Capcom", "SNK"]    # /cvspro/pN/groove

VITAL_MAX = 14400           # a fighter's full vitality, most of them
GAUGE_MAX = [144, 100]      # by groove; Capcom's is three levels of 48
START_TIME = 60             # the round's clock


# ---- OSC encoding ----
def _pad(b):
    return b + b"\0" * (4 - (len(b) % 4))


def osc_msg(addr, tag, arg):
    out = _pad(addr.encode("latin1"))
    out += _pad(("," + tag).encode("latin1"))
    if tag == "i":
        out += struct.pack(">i", int(arg))
    elif tag == "f":
        out += struct.pack(">f", float(arg))
    elif tag == "s":
        out += _pad(str(arg).encode("latin1"))
    return out


class Sender:
    """A frame's messages, sent as one bundle by send()."""
    def __init__(self, host, port):
        self.sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self.dst = (host, port)
        self.n = 0
        self.msgs = []

    def add(self, m):
        self.msgs.append(struct.pack(">i", len(m)) + m)

    def i(self, addr, v):
        self.add(osc_msg(addr, "i", v))

    def f(self, addr, v):
        self.add(osc_msg(addr, "f", v))

    def s(self, addr, v):
        self.add(osc_msg(addr, "s", v))

    def send(self):
        # "#bundle", the time tag "immediately", then each message after its size
        self.sock.sendto(b"#bundle\0" + struct.pack(">II", 0, 1) + b"".join(self.msgs), self.dst)
        self.msgs = []
        self.n += 1


class Fighter:
    def __init__(self, char_id, groove, cpu):
        self.char = char_id
        self.groove = groove
        self.cpu = cpu
        self.rounds = 0
        self.reset()

    def reset(self):
        self.hp = 1.0
        self.stun = 0.0
        self.super = 0
        self.guard = 1.0
        self.ko = 0           # 0 none, 1 beaten, 2 KO, 3 slowdown
        self.active = 1

    def send(self, tx, side):
        pre = "/cvspro/p2" if side else "/cvspro/p1"
        vit = int(round(self.hp * VITAL_MAX))
        tx.f(pre + "/health", max(0.0, min(1.0, self.hp)))
        tx.i(pre + "/vital", vit)
        tx.i(pre + "/char", self.char)
        tx.s(pre + "/name", PL_NAME[self.char] if 0 <= self.char < 35 else "?")
        tx.i(pre + "/groove", self.groove)
        gmax = GAUGE_MAX[self.groove]
        gauge = int(self.super * gmax)
        tx.i(pre + "/super", gauge)
        tx.i(pre + "/super/max", gmax)
        tx.i(pre + "/super/level", int(gauge >= gmax) if self.groove else gauge // 48)
        tx.i(pre + "/max", 0)
        tx.f(pre + "/stun", max(0.0, min(1.0, self.stun)))
        tx.f(pre + "/guard", self.guard)
        tx.i(pre + "/rounds", self.rounds)
        tx.i(pre + "/team/no", 0)
        tx.i(pre + "/team/count", 1)
        tx.i(pre + "/ko", self.ko)
        tx.i(pre + "/cpu", self.cpu)
        tx.i(pre + "/active", self.active)


def resolve_char(s):
    try:
        v = int(s)
        return v if 0 <= v < 35 else 0
    except ValueError:
        low = s.strip().lower()
        for i, n in enumerate(PL_NAME):
            if n.lower() == low:
                return i
        print(f"unknown character '{s}', using Ryu", file=sys.stderr)
        return 0


def main():
    ap = argparse.ArgumentParser(description="CVSPRO OSC endpoint simulator")
    ap.add_argument("--host", default="127.0.0.1")
    ap.add_argument("--port", type=int, default=9000)
    ap.add_argument("--fps", type=float, default=60.0)
    ap.add_argument("--mode", default="arcade", choices=["arcade", "dc", "test"])
    ap.add_argument("--p1", default="Ryu")
    ap.add_argument("--p2", default="Sakura")
    ap.add_argument("--match-type", type=int, default=0,
                    help="0 the usual game, 1 two on two")
    ap.add_argument("--seed", type=int, default=None)
    args = ap.parse_args()

    if args.seed is not None:
        random.seed(args.seed)

    tx = Sender(args.host, args.port)
    p1 = Fighter(resolve_char(args.p1), random.randint(0, 1), cpu=0)
    p2 = Fighter(resolve_char(args.p2), random.randint(0, 1), cpu=1)

    print(f"osc-sim -> {args.host}:{args.port}  mode={args.mode}  "
          f"{PL_NAME[p1.char]}({GROOVE_NAMES[p1.groove]}) vs "
          f"{PL_NAME[p2.char]}({GROOVE_NAMES[p2.groove]})  {args.fps:g} fps")
    print("Ctrl-C to stop.")

    dt = 1.0 / args.fps
    frame = 0
    round_no = 0
    time_left = float(START_TIME)
    round_over = 0
    round_result = 0      # 0 KO, 1 a super's, 2 the time, 3 a draw
    round_winner = -1
    time_over = 0
    over_hold = 0.0       # seconds to hold the "round over" state before next
    next_sec = time.time()

    try:
        while True:
            now = time.time()
            if now < next_sec:
                time.sleep(min(dt, next_sec - now))
            next_sec += dt
            frame += 1

            if not round_over:
                # live round: drain clock, trade damage, build meters
                time_left = max(0.0, time_left - dt)
                for atk, dfn in ((p1, p2), (p2, p1)):
                    if random.random() < 0.9 * dt * 6:      # a hit now and then
                        dmg = random.uniform(0.02, 0.09)
                        dfn.hp = max(0.0, dfn.hp - dmg)
                        dfn.stun = min(1.0, dfn.stun + dmg * 0.7)
                        atk.super = min(1.0, atk.super + dmg * 0.5)
                        dfn.guard = max(0.0, dfn.guard - random.uniform(0.0, 0.06))
                for ftr in (p1, p2):
                    ftr.stun = max(0.0, ftr.stun - 0.15 * dt)   # stun recovers

                # end conditions
                if p1.hp <= 0.0 or p2.hp <= 0.0:
                    round_over = 1
                    if p1.hp <= 0.0 and p2.hp <= 0.0:
                        round_result, round_winner = 3, -1      # double KO
                    else:
                        round_result = 0                        # KO
                        round_winner = 0 if p2.hp <= 0.0 else 1
                        w = p1 if round_winner == 0 else p2
                        l = p2 if round_winner == 0 else p1
                        w.rounds += 1
                        l.ko = 2
                    over_hold = 3.0
                elif time_left <= 0.0:
                    round_over, time_over = 1, 1
                    if abs(p1.hp - p2.hp) < 1e-3:
                        round_result, round_winner = 3, -1      # draw
                    else:
                        round_result = 2                        # win on time
                        round_winner = 0 if p1.hp > p2.hp else 1
                        (p1 if round_winner == 0 else p2).rounds += 1
                    over_hold = 3.0
            else:
                over_hold -= dt
                if over_hold <= 0.0:
                    # best-of-three; reset the match when someone reaches 2
                    if p1.rounds >= 2 or p2.rounds >= 2:
                        p1.rounds = p2.rounds = 0
                        p1.char = random.randint(0, 34)
                        p2.char = random.randint(0, 34)
                        p1.groove = random.randint(0, 1)
                        p2.groove = random.randint(0, 1)
                        round_no = 0
                    else:
                        round_no += 1
                    p1.reset(); p2.reset()
                    time_left = float(START_TIME)
                    round_over = time_over = 0
                    round_winner = -1
                    round_result = 0

            # ---- what osc.c sends, in its order ----
            tx.i("/cvspro/frame", frame)
            tx.s("/cvspro/mode", args.mode)
            tx.s("/cvspro/game", "pro")
            if args.mode == "test":
                tx.i("/cvspro/active", 0)
            else:
                tx.i("/cvspro/active", 1)
                p1.send(tx, 0)
                p2.send(tx, 1)
                tx.i("/cvspro/time", int(round(time_left)))
                tx.i("/cvspro/round/no", round_no)
                tx.i("/cvspro/round/over", round_over)
                tx.i("/cvspro/round/timeover", time_over)
                tx.i("/cvspro/round/winner", round_winner)
                tx.i("/cvspro/round/result", round_result)
                tx.i("/cvspro/match/type", args.match_type)
            tx.send()

            if frame % int(max(1, args.fps)) == 0:
                print(f"\rframe {frame:6d}  t={int(time_left):2d}  "
                      f"{PL_NAME[p1.char]} {p1.hp:4.0%} ({p1.rounds}) vs "
                      f"{PL_NAME[p2.char]} {p2.hp:4.0%} ({p2.rounds})   "
                      f"bundles={tx.n}", end="", flush=True)
    except KeyboardInterrupt:
        print(f"\nstopped after {frame} frames, {tx.n} bundles.")


if __name__ == "__main__":
    main()
