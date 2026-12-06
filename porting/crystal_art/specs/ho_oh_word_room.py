"""Ruins of Alph ho-oh word room (pokecrystal gfx/tilesets/ho_oh_word_room.png)."""
import os
import sys
sys.path.insert(0, os.path.dirname(__file__))
from _word_room import build

RULES = build('ho_oh_word_room')
