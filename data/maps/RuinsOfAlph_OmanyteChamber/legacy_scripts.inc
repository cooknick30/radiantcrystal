@ The engine's own scripts for this map before it was reconverted from
@ pokecrystal. Kept because engine code and shared scripts call them.

RuinsOfAlph_OmanyteChamber_LegacyMapScripts:: @ 8238096
	map_script MAP_SCRIPT_ON_RESUME, RuinsOfAlph_OmanyteChamber_OnResume
	.byte 0

RuinsOfAlph_OmanyteChamber_OnResume: @ 823809C
	setdivewarp MAP_RUINS_OF_ALPH_HO_OH_ITEM_ROOM, 255, 0, 10
	end

