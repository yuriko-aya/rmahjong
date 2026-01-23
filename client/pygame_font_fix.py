# Workaround for pygame 2.6.1 + Python 3.14 circular import bug
import sys
import pygame

# Import the low-level font module directly to break the circular dependency
import pygame._sdl2.video as sdl2_video

# Manually import and setup the font module components to avoid circular import
try:
    # Try to load font directly from freetype
    from pygame import _freetype
    pygame.font = _freetype
except ImportError:
    # Fall back to ftfont if available
    pass

# Now init pygame
pygame.init()
