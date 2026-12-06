"""Ruins of Alph omanyte word room (pokecrystal gfx/tilesets/omanyte_word_room.png)."""
import os
import sys
sys.path.insert(0, os.path.dirname(__file__))
from _word_room import build

RULES = build('omanyte_word_room')
