@ The engine's own scripts for this map before it was reconverted from
@ pokecrystal. Kept because engine code and shared scripts call them.

DarkCave_B1F_LegacyMapScripts:: @ 822DC5E
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CaveHole_CheckFallDownHole
	map_script MAP_SCRIPT_ON_TRANSITION, CaveHole_FixCrackedGround
	map_script MAP_SCRIPT_ON_RESUME, DarkCave_B1F_SetHoleWarp
	.byte 0

DarkCave_B1F_SetHoleWarp: @ 822DC6E
	setstepcallback 7
	setholewarp MAP_UNION_CAVE_B1F, 255, 0, 0
	end

