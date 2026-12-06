@ The engine's own scripts for this map before it was reconverted from
@ pokecrystal. Kept because engine code and shared scripts call them.

Route34_DayCare_LegacyMapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route34_DayCare_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

Route34_DayCare_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION:
	goto_if_set FLAG_PENDING_DAYCARE_EGG, Route34_DayCare_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION_1
	clearflag FLAG_HIDE_ROUTE_34_DAYCARE_MAN_INSIDE
	return

Route34_DayCare_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION_1:
	setflag FLAG_HIDE_ROUTE_34_DAYCARE_MAN_INSIDE
	return


Route34_DayCare_EventScript_DifficultBooks::
	msgbox Route34_DayCare_EventScript_DifficultBooks_Text_0, MSGBOX_SIGN
	return


Route34_DayCare_EventScript_DifficultBooks_Text_0:
	.string "It's full of difficult books.$"
