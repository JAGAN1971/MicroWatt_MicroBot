import argparse
import math
import os
import re
import time
import pygame

ap = argparse.ArgumentParser()
ap.add_argument("path", nargs="?", default="../simulation/live_pose.txt")
ap.add_argument("--live", action="store_true", help="follow a file still being written")
ap.add_argument("--step", type=int, default=4, help="log lines per frame in replay")
ap.add_argument("--scale", type=float, default=3.0, help="pixels per cm")
ap.add_argument("--shots", default="", help="comma list of row indices to save as PNG")
a = ap.parse_args()

pose_pat = re.compile(r"POSE t_us=(\d+) x_cm=(-?[\d.]+) y_cm=(-?[\d.]+) th=(-?\d+) "
                      r"L=(-?\d+) R=(-?\d+) d_cm=(-?\d+)")
obs_pat = re.compile(r"OBS t_us=(\d+) slot=(\d+) x_cm=(-?[\d.]+) y_cm=(-?[\d.]+)")
rows = []
obs = []
buf = ""
fh = None


def read_new():
    global fh, buf
    if fh is None:
        if not os.path.exists(a.path):
            return
        fh = open(a.path)
    buf += fh.read()
    parts = buf.split("\n")
    buf = parts.pop()
    for line in parts:
        m = pose_pat.search(line)
        if m:
            t, x, y, th, l, r, d = m.groups()
            rows.append((int(t), float(x), float(y), int(th) / 1000.0, int(l), int(r), int(d)))
            continue
        m = obs_pat.search(line)
        if m:
            t, slot, x, y = m.groups()
            obs.append((int(t), int(slot), float(x), float(y)))


read_new()
if not a.live and not rows:
    raise SystemExit("no POSE lines in " + a.path)
print("loaded", len(rows), "pose lines,", len(obs), "obstacles", "(live)" if a.live else "")

W, H = 900, 720
S = a.scale
pygame.init()
screen = pygame.display.set_mode((W, H))
pygame.display.set_caption("MicroBot OAR viewer (display only)")
font = pygame.font.SysFont("monospace", 16)
clock = pygame.time.Clock()
shots = sorted(int(s) for s in a.shots.split(",") if s.strip())
trail = []
cur = {}
op = 0
idx = 0
running = True

try:
    while running:
        for ev in pygame.event.get():
            if ev.type == pygame.QUIT:
                running = False
        if a.live:
            read_new()
            idx = len(rows) - 1
        else:
            idx = min(idx + a.step, len(rows) - 1)
        screen.fill((20, 20, 30))
        if idx >= 0 and rows:
            t, x, y, th, l, r, d = rows[idx]
            while op < len(obs) and obs[op][0] <= t:
                cur[obs[op][1]] = (obs[op][2], obs[op][3])
                op += 1
            trail.append((x, y))

            def px(mx, my):
                return (W / 2 + (mx - x) * S, H / 2 - (my - y) * S)

            gx0 = int(math.floor((x - W / (2 * S)) / 50.0)) * 50
            for gx in range(gx0, int(x + W / (2 * S)) + 50, 50):
                sx = px(gx, 0)[0]
                pygame.draw.line(screen, (35, 35, 50), (sx, 0), (sx, H), 1)
            gy0 = int(math.floor((y - H / (2 * S)) / 50.0)) * 50
            for gy in range(gy0, int(y + H / (2 * S)) + 50, 50):
                sy = px(0, gy)[1]
                pygame.draw.line(screen, (35, 35, 50), (0, sy), (W, sy), 1)
            for (ox, oy) in cur.values():
                p = px(ox, oy)
                pygame.draw.circle(screen, (230, 130, 30), (int(p[0]), int(p[1])), int(10 * S))
            if len(trail) > 1:
                pygame.draw.lines(screen, (80, 80, 160), False,
                                  [px(p, q) for p, q in trail[-6000:]], 1)
            c = (W / 2, H / 2)
            tip = (c[0] + 8 * S * math.cos(th), c[1] - 8 * S * math.sin(th))
            pygame.draw.circle(screen, (0, 200, 100), (int(c[0]), int(c[1])), int(5 * S))
            pygame.draw.line(screen, (255, 255, 255), c, tip, 3)
            deg = (math.degrees(th) + 180) % 360 - 180
            lines = [f"t = {t / 1000:.1f} ms (robot time)",
                     f"x = {x:.2f} cm",
                     f"y = {y:.2f} cm",
                     f"heading = {deg:.0f} deg",
                     f"L = {l}   R = {r}",
                     f"sensor d = {d} cm",
                     f"obstacles spawned = {op}",
                     ("LIVE" if a.live else f"REPLAY {idx + 1}/{len(rows)}")]
        else:
            lines = ["waiting for POSE lines..."]
        for k, s in enumerate(lines):
            screen.blit(font.render(s, True, (230, 230, 230)), (10, 10 + 20 * k))
        pygame.display.flip()
        while shots and rows and idx >= shots[0]:
            pygame.image.save(screen, f"../simulation/rnd_shot_{shots.pop(0)}.png")
        clock.tick(60)
        if not a.live and idx >= len(rows) - 1:
            time.sleep(1.5)
            running = False
except KeyboardInterrupt:
    pass
pygame.quit()
