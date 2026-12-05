AzaleaTown_PokemonCenter_1F_MapScripts::
	.byte 0


AzaleaPokecenter1FGentlemanScript::
	msgbox AzaleaPokecenter1FGentlemanScript_Text_0, MSGBOX_NPC
	return


AzaleaPokecenter1FFishingGuruScript::
	msgbox AzaleaPokecenter1FFishingGuruScript_Text_0, MSGBOX_NPC
	return


AzaleaPokecenter1FPokefanFScript::
	msgbox AzaleaPokecenter1FPokefanFScript_Text_0, MSGBOX_NPC
	return


AzaleaPokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript

AzaleaPokecenter1FGentlemanScript_Text_0:
	.string "Do your POKéMON\n"
	.string "know HM moves?\p"
	.string "Those moves can\n"
	.string "be used even if\p"
	.string "your POKéMON has\n"
	.string "fainted.$"

AzaleaPokecenter1FFishingGuruScript_Text_0:
	.string "BILL's PC can\n"
	.string "store up to 20\l"
	.string "POKéMON per BOX.$"

AzaleaPokecenter1FPokefanFScript_Text_0:
	.string "Do you know about\n"
	.string "APRICORNS?\p"
	.string "Crack one open,\n"
	.string "hollow it out and\p"
	.string "fit it with a\n"
	.string "special device.\p"
	.string "Then you can catch\n"
	.string "POKéMON with it.\p"
	.string "Before POKé BALLS\n"
	.string "were invented,\p"
	.string "everyone used\n"
	.string "APRICORNS.$"
