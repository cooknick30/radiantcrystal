@ The engine's own scripts for this map before it was reconverted from
@ pokecrystal. Kept because engine code and shared scripts call them.

RuinsOfAlph_OmanyteItemRoom_LegacyMapScripts:: @ 823895D
	map_script MAP_SCRIPT_ON_RESUME, RuinsOfAlph_OmanyteItemRoom_OnResume
	.byte 0

RuinsOfAlph_OmanyteItemRoom_OnResume: @ 8238963
	setdivewarp MAP_RUINS_OF_ALPH_KABUTO_CHAMBER, 255, 13, 7
	end

