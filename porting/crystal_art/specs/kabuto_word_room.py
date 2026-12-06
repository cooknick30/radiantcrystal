"""Ruins of Alph kabuto word room (pokecrystal gfx/tilesets/kabuto_word_room.png)."""
import os
import sys
sys.path.insert(0, os.path.dirname(__file__))
from _word_room import build

RULES = build('kabuto_word_room')
