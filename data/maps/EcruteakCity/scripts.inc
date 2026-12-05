EcruteakCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EcruteakCityFlypointCallback_Callback
	.byte 0


EcruteakCityGramps1Script::
	msgbox EcruteakCityGramps1Script_Text_0, MSGBOX_NPC
	return


EcruteakCityGramps2Script::
	msgbox EcruteakCityGramps2Script_Text_0, MSGBOX_NPC
	return


EcruteakCityLass1Script::
	msgbox EcruteakCityLass1Script_Text_0, MSGBOX_NPC
	return


EcruteakCityYoungsterScript::
	msgbox EcruteakCityYoungsterScript_Text_0, MSGBOX_NPC
	return


EcruteakCityGramps3Script::
	msgbox EcruteakCityGramps3Script_Text_0, MSGBOX_NPC
	return


EcruteakCitySign::
	msgbox EcruteakCitySign_Text_0, MSGBOX_SIGN
	return


TinTowerSign::
	msgbox TinTowerSign_Text_0, MSGBOX_SIGN
	return


EcruteakGymSign::
	msgbox EcruteakGymSign_Text_0, MSGBOX_SIGN
	return


EcruteakDanceTheaterSign::
	msgbox EcruteakDanceTheaterSign_Text_0, MSGBOX_SIGN
	return


BurnedTowerSign::
	msgbox BurnedTowerSign_Text_0, MSGBOX_SIGN
	return


EcruteakCityPokecenterSign::
	msgbox EcruteakCityPokecenterSign_Text_0, MSGBOX_SIGN
	return


EcruteakCityMartSign::
	msgbox EcruteakCityMartSign_Text_0, MSGBOX_SIGN
	return


EcruteakCityFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_ECRUTEAK
	end

EcruteakCityLass2Script::
	lock
	faceplayer
	goto_if_set FLAG_RELEASED_THE_BEASTS, EcruteakCityLass2Script_ReleasedBeasts
	message EcruteakCityLass2Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

EcruteakCityLass2Script_ReleasedBeasts::
	message EcruteakCityLass2Text_ReleasedBeasts
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

EcruteakCityLass2Text:
	.string "The tower that\n"
	.string "used to be here…\p"
	.string "My grandma told me\n"
	.string "it used to be much\l"
	.string "taller.$"

EcruteakCityLass2Text_ReleasedBeasts:
	.string "Three big POKéMON\n"
	.string "ran off in differ-\l"
	.string "ent directions.\l"
	.string "What were they?$"

EcruteakCityFisherScript::
	lock
	faceplayer
	goto_if_set FLAG_JASMINE_RETURNED_TO_GYM, EcruteakCityFisherScript_JasmineReturned
	message EcruteakCityFisherText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

EcruteakCityFisherScript_JasmineReturned::
	message EcruteakCityFisherText_JasmineReturned
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

EcruteakCityFisherText:
	.string "I heard a rumor\n"
	.string "about OLIVINE\l"
	.string "LIGHTHOUSE.\p"
	.string "The POKéMON that\n"
	.string "serves as the\p"
	.string "beacon fell ill.\n"
	.string "Sounds like they\l"
	.string "are in trouble.$"

EcruteakCityFisherText_JasmineReturned:
	.string "The POKéMON at\n"
	.string "OLIVINE LIGHTHOUSE\l"
	.string "has been cured.\p"
	.string "Boats can safely\n"
	.string "sail out to sea at\l"
	.string "night again.$"

EcruteakCityGramps1Script_Text_0:
	.string "ECRUTEAK used to\n"
	.string "have two towers:\p"
	.string "one each in the\n"
	.string "east and west.$"

EcruteakCityGramps2Script_Text_0:
	.string "Ah, child.\n"
	.string "Have you learned\p"
	.string "to dance like the\n"
	.string "KIMONO GIRLS?\p"
	.string "If you go to their\n"
	.string "DANCE THEATER, an\p"
	.string "odd old man will\n"
	.string "give you something\l"
	.string "nice, I hear.$"

EcruteakCityLass1Script_Text_0:
	.string "I'm going to prac-\n"
	.string "tice at the DANCE\p"
	.string "THEATER. Care to\n"
	.string "join me?$"

EcruteakCityYoungsterScript_Text_0:
	.string "I hear POKéMON are\n"
	.string "rampaging at the\p"
	.string "LAKE OF RAGE. I'd\n"
	.string "like to see that.$"

EcruteakCityGramps3Script_Text_0:
	.string "In the distant\n"
	.string "past…\p"
	.string "This tower burned\n"
	.string "in a fire. Three\p"
	.string "nameless POKéMON\n"
	.string "perished in it.\p"
	.string "A rainbow-colored\n"
	.string "POKéMON descended\p"
	.string "from the sky and\n"
	.string "resurrected them…\p"
	.string "It's a legend that\n"
	.string "has been passed\p"
	.string "down by ECRUTEAK\n"
	.string "GYM LEADERS.\p"
	.string "Me?\p"
	.string "I was a trainer\n"
	.string "way back when.\l"
	.string "Hohoho!$"

EcruteakCitySign_Text_0:
	.string "ECRUTEAK CITY\n"
	.string "A Historical City\p"
	.string "Where the Past\n"
	.string "Meets the Present$"

TinTowerSign_Text_0:
	.string "TIN TOWER\p"
	.string "A legendary POKé-\n"
	.string "MON is said to\l"
	.string "roost here.$"

EcruteakGymSign_Text_0:
	.string "ECRUTEAK CITY\n"
	.string "POKéMON GYM\l"
	.string "LEADER: MORTY\p"
	.string "The Mystic Seer of\n"
	.string "the Future$"

EcruteakDanceTheaterSign_Text_0:
	.string "ECRUTEAK DANCE\n"
	.string "THEATER$"

BurnedTowerSign_Text_0:
	.string "BURNED TOWER\p"
	.string "It was destroyed\n"
	.string "by a mysterious\l"
	.string "fire.\p"
	.string "Please stay away,\n"
	.string "as it is unsafe.$"

EcruteakCityPokecenterSign_Text_0:
	.string "Heal Your POKéMON!\n"
	.string "POKéMON CENTER$"

EcruteakCityMartSign_Text_0:
	.string "For All Your\n"
	.string "POKéMON Needs\p"
	.string "POKéMON MART$"
