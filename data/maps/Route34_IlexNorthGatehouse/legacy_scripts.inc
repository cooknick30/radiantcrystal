@ The engine's own scripts for this map before it was reconverted from
@ pokecrystal. Kept because engine code and shared scripts call them.

Route34_IlexNorthGatehouse_LegacyMapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route34_IlexNorthGatehouse_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

Route34_IlexNorthGatehouse_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION:
	goto_if_set FLAG_FOREST_IS_RESTLESS, Route34_IlexNorthGatehouse_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

Route34_IlexNorthGatehouse_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION_1:
	setobjectxyperm 1, 4, 9
	setobjectmovementtype 1, MOVEMENT_TYPE_FACE_UP
	return


Route34_IlexNorthGatehouse_EventScript_TauntWoman::
	lock
	faceplayer
	goto_if_set FLAG_FOREST_IS_RESTLESS, Route34_IlexNorthGatehouse_EventScript_TauntWoman_2
	goto_if_unset FLAG_RECEIVED_TM12_SWEET_SCENT, Route34_IlexNorthGatehouse_EventScript_TauntWoman_5
Route34_IlexNorthGatehouse_EventScript_TauntWoman_4:
	msgbox Route34_IlexNorthGatehouse_EventScript_TauntWoman_Text_2
	release
	return

Route34_IlexNorthGatehouse_EventScript_TauntWoman_2:
	msgbox Route34_IlexNorthGatehouse_EventScript_TauntWoman_Text_0
	release
	end

Route34_IlexNorthGatehouse_EventScript_TauntWoman_5:
	msgbox Route34_IlexNorthGatehouse_EventScript_TauntWoman_Text_1
	giveitem ITEM_TM12_SWEET_SCENT
	compare VAR_RESULT, 0
	goto_if_eq Route34_IlexNorthGatehouse_EventScript_TauntWoman_7
	setflag FLAG_RECEIVED_TM12_SWEET_SCENT
	goto Route34_IlexNorthGatehouse_EventScript_TauntWoman_4

Route34_IlexNorthGatehouse_EventScript_TauntWoman_7:
	goto Common_EventScript_ShowBagIsFull
	goto Route34_IlexNorthGatehouse_EventScript_TauntWoman_4


Route34_IlexNorthGatehouse_EventScript_Girl::
	msgbox Route34_IlexNorthGatehouse_EventScript_Girl_Text_0, MSGBOX_NPC
	return


Route34_IlexNorthGatehouse_EventScript_Butterfree::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_BUTTERFREE, 0
	msgbox Route34_IlexNorthGatehouse_EventScript_Butterfree_Text_0
	waitmoncry
	release
	return


Route34_IlexNorthGatehouse_EventScript_TauntWoman_Text_0:
	.string "Something's wrong in ILEX FOREST…\n"
	.string "You should stay away right now.$"

Route34_IlexNorthGatehouse_EventScript_TauntWoman_Text_1:
	.string "Oh, honey. You're making a POKéDEX?\p"
	.string "It must be hard if POKéMON won't\n"
	.string "appear. Try using this TM.$"

Route34_IlexNorthGatehouse_EventScript_TauntWoman_Text_2:
	.string "It's SWEET SCENT.\p"
	.string "Use it wherever POKéMON appear.\p"
	.string "POKéMON will be enticed by it.$"

Route34_IlexNorthGatehouse_EventScript_Girl_Text_0:
	.string "Did you see the shrine honoring\n"
	.string "the protector?\p"
	.string "It watches over the FOREST from\n"
	.string "across time.\p"
	.string "I think that it must be a GRASS-\n"
	.string "type POKéMON.$"

Route34_IlexNorthGatehouse_EventScript_Butterfree_Text_0:
	.string "BUTTERFREE: Freeh!$"
