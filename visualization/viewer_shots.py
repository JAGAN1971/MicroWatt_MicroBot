import math
import re
import sys
import pygame

path = sys.argv[1] if len(sys.argv) > 1 else "../simulation/run1_pose.txt"
pat = re.compile(r"POSE t_us=(\d+) x=(-?\d+) y=(-?\d+) th=(-?\d+) L=(-?\d+) R=(-?\d+) d=(-?\d+)")
rows = []
for line in open(path):
    m = pat.search(line)
    if m:
        t, x, y, th, l, r, d = (int(v) for v in m.groups())
        rows.append((t, x / 10.0, y / 10.0, th / 1000.0, l, r, d))
print("loaded", len(rows), "pose lines")

W, H, S = 900, 700, 0.5
WALL_MM = 600
pygame.init()
screen = pygame.display.set_mode((W, H))
pygame.display.set_caption("MicroBot replay (display only)")
font = pygame.font.SysFont("monospace", 16)
clock = pygame.time.Clock()
trail = []
i = 0
running = True
while running:
    for ev in pygame.event.get():
        if ev.type == pygame.QUIT:
            running = False
    i = min(i + 4, len(rows) - 1)
    t, x, y, th, l, r, d = rows[i]
    trail.append((x, y))
    cx, cy = W / 2, H / 2

    def px(mx, my):
        return (cx + (mx - x) * S, cy - (my - y) * S)

    screen.fill((20, 20, 30))
    wx = px(WALL_MM, 0)[0]
    pygame.draw.line(screen, (200, 60, 60), (wx, 0), (wx, H), 4)
    if len(trail) > 1:
        pygame.draw.lines(screen, (80, 80, 160), False, [px(a, b) for a, b in trail[-2000:]], 1)
    p = px(x, y)
    tip = (p[0] + 30 * math.cos(th), p[1] - 30 * math.sin(th))
    pygame.draw.circle(screen, (0, 200, 100), (int(p[0]), int(p[1])), 25)
    pygame.draw.line(screen, (255, 255, 255), p, tip, 3)
    lines = [f"t = {t/1000:.1f} ms (robot time)", f"x = {x:.0f} mm  y = {y:.0f} mm",
             f"heading = {math.degrees(th):.0f} deg", f"L = {l}   R = {r}", f"sensor d = {d} cm"]
    for k, s in enumerate(lines):
        screen.blit(font.render(s, True, (230, 230, 230)), (10, 10 + 20 * k))
    pygame.display.flip()
    if i in (1000, 2700, 3500, 3996):
        pygame.image.save(screen, f"../simulation/shot_{i}.png")
    clock.tick(60)
    if i >= len(rows) - 1:
        pygame.time.wait(1500)
        running = False
pygame.quit()
