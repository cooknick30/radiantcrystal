"""Ruins of Alph aerodactyl word room (pokecrystal gfx/tilesets/aerodactyl_word_room.png)."""
import os
import sys
sys.path.insert(0, os.path.dirname(__file__))
from _word_room import build

RULES = build('aerodactyl_word_room')
