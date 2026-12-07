"""Crystal dark cave tileset (Dark Cave, Mt. Mortar, Whirl Islands, Mt. Silver...):
its quadrants are the cave tileset's, square for square, drawn with darker
tiles, so the cave art and its map pass apply as they are."""
from art import _module

_cave = _module('cave')
RULES = dict(_cave.RULES)
VARIANTS = dict(_cave.VARIANTS)
