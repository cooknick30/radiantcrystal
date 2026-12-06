@ The engine's own scripts for this map before it was reconverted from
@ pokecrystal. Kept because engine code and shared scripts call them.

DarkCave_South_LegacyMapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, DarkCave_South_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

DarkCave_South_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION:
	setflag FLAG_LANDMARK_DARK_CAVE
	return

