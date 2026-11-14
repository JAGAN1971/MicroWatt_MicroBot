import pygame

pygame.init()
screen = pygame.display.set_mode((400, 300))
pygame.display.set_caption("WSLg test")
screen.fill((20, 20, 30))
pygame.draw.circle(screen, (0, 200, 100), (200, 150), 40)
pygame.display.flip()
print("driver:", pygame.display.get_driver())
pygame.time.wait(2000)
pygame.quit()
print("window test done")
