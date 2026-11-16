import argparse
import math
import os
import re
import time
import pygame

ap = argparse.ArgumentParser()
ap.add_argument("path", nargs="?", default="../simulation/oar_pose.txt")
ap.add_argument("--arena", type=float, default=100.0, help="arena half-size in cm")
ap.add_argument("--live", action="store_true", help="follow a file still being written")
ap.add_argument("--step", type=int, default=4, help="log lines per frame in replay")
ap.add_argument("--shots", default="", help="comma list of row indices to save as PNG")
a = ap.parse_args()

pat = re.compile(r"POSE t_us=(\d+) x_cm=(-?[\d.]+) y_cm=(-?[\d.]+) th=(-?\d+) "
                 r"L=(-?\d+) R=(-?\d+) d_cm=(-?\d+)")
rows = []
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
        m = pat.search(line)
        if m:
            t, x, y, th, l, r, d = m.groups()
            rows.append((int(t), float(x), float(y), int(th) / 1000.0, int(l), int(r), int(d)))


read_new()
if not a.live and not rows:
    raise SystemExit("no POSE lines in " + a.path)
print("loaded", len(rows), "pose lines", "(live)" if a.live else "")

W, H = 900, 720
S = 300.0 / a.arena
CX, CY = 560, 360
pygame.init()
screen = pygame.display.set_mode((W, H))
pygame.display.set_caption("MicroBot OAR viewer (display only)")
font = pygame.font.SysFont("monospace", 16)
clock = pygame.time.Clock()
shots = sorted(int(s) for s in a.shots.split(",") if s.strip())
trail = []
idx = 0
running = True


def px(x, y):
    return (CX + x * S, CY - y * S)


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
        corners = [px(-a.arena, a.arena), px(a.arena, a.arena),
                   px(a.arena, -a.arena), px(-a.arena, -a.arena)]
        pygame.draw.polygon(screen, (200, 60, 60), corners, 4)
        if idx >= 0 and rows:
            t, x, y, th, l, r, d = rows[idx]
            trail.append((x, y))
            if len(trail) > 1:
                pygame.draw.lines(screen, (80, 80, 160), False,
                                  [px(p, q) for p, q in trail[-4000:]], 1)
            p = px(x, y)
            tip = (p[0] + 8 * S * math.cos(th), p[1] - 8 * S * math.sin(th))
            pygame.draw.circle(screen, (0, 200, 100), (int(p[0]), int(p[1])), int(5 * S))
            pygame.draw.line(screen, (255, 255, 255), p, tip, 3)
            deg = (math.degrees(th) + 180) % 360 - 180
            lines = [f"t = {t / 1000:.1f} ms (robot time)",
                     f"x = {x:.2f} cm",
                     f"y = {y:.2f} cm",
                     f"heading = {deg:.0f} deg",
                     f"L = {l}   R = {r}",
                     f"sensor d = {d} cm",
                     ("LIVE" if a.live else f"REPLAY {idx + 1}/{len(rows)}")]
        else:
            lines = ["waiting for POSE lines..."]
        for k, s in enumerate(lines):
            screen.blit(font.render(s, True, (230, 230, 230)), (10, 10 + 20 * k))
        pygame.display.flip()
        while shots and idx >= shots[0] and rows:
            pygame.image.save(screen, f"../simulation/oar_shot_{shots.pop(0)}.png")
        clock.tick(60)
        if not a.live and idx >= len(rows) - 1:
            time.sleep(1.5)
            running = False
except KeyboardInterrupt:
    pass
pygame.quit()
