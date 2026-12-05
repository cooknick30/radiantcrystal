LavenderTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LavenderTownFlypointCallback_Callback
	.byte 0


LavenderTownPokefanMScript::
	msgbox LavenderTownPokefanMScript_Text_0, MSGBOX_NPC
	return


LavenderTownTeacherScript::
	msgbox LavenderTownTeacherScript_Text_0, MSGBOX_NPC
	return


LavenderTownGrampsScript::
	msgbox LavenderTownGrampsScript_Text_0, MSGBOX_NPC
	return


LavenderTownYoungsterScript::
	msgbox LavenderTownYoungsterScript_Text_0, MSGBOX_NPC
	return


LavenderTownSign::
	msgbox LavenderTownSign_Text_0, MSGBOX_SIGN
	return


KantoRadioStationSign::
	msgbox KantoRadioStationSign_Text_0, MSGBOX_SIGN
	return


VolunteerPokemonHouseSign::
	msgbox VolunteerPokemonHouseSign_Text_0, MSGBOX_SIGN
	return


SoulHouseSign::
	msgbox SoulHouseSign_Text_0, MSGBOX_SIGN
	return


LavenderPokecenterSignText::
	msgbox LavenderPokecenterSignText_Text_0, MSGBOX_SIGN
	return


LavenderMartSignText::
	msgbox LavenderMartSignText_Text_0, MSGBOX_SIGN
	return


LavenderTownFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_LAVENDER
	end

LavenderTownPokefanMScript_Text_0:
	.string "That's quite some\n"
	.string "building, eh?\p"
	.string "It's KANTO's RADIO\n"
	.string "TOWER.$"

LavenderTownTeacherScript_Text_0:
	.string "KANTO has many\n"
	.string "good radio shows.$"

LavenderTownGrampsScript_Text_0:
	.string "People come from\n"
	.string "all over to pay\p"
	.string "their respects to\n"
	.string "the departed souls\l"
	.string "of POKéMON.$"

LavenderTownYoungsterScript_Text_0:
	.string "You need a POKé\n"
	.string "FLUTE to wake\l"
	.string "sleeping POKéMON.\p"
	.string "Every trainer has\n"
	.string "to know that!$"

LavenderTownSign_Text_0:
	.string "LAVENDER TOWN\p"
	.string "The Noble Purple\n"
	.string "Town$"

KantoRadioStationSign_Text_0:
	.string "KANTO RADIO\n"
	.string "STATION\p"
	.string "Your Favorite\n"
	.string "Programs On-Air\l"
	.string "Around the Clock!$"

VolunteerPokemonHouseSign_Text_0:
	.string "LAVENDER VOLUNTEER\n"
	.string "POKéMON HOUSE$"

SoulHouseSign_Text_0:
	.string "SOUL HOUSE\p"
	.string "May the Souls of\n"
	.string "POKéMON Rest Easy$"

LavenderPokecenterSignText_Text_0:
	.string "Heal Your POKéMON!\n"
	.string "POKéMON CENTER$"

LavenderMartSignText_Text_0:
	.string "For All Your\n"
	.string "POKéMON Needs\p"
	.string "POKéMON MART$"
