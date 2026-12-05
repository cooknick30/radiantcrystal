CeladonCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CeladonCityFlypointCallback_Callback
	.byte 0


CeladonCityFisherScript::
	msgbox CeladonCityFisherScript_Text_0, MSGBOX_NPC
	return


CeladonCityGramps1Script::
	msgbox CeladonCityGramps1Script_Text_0, MSGBOX_NPC
	return


CeladonCityGramps2Script::
	msgbox CeladonCityGramps2Script_Text_0, MSGBOX_NPC
	return


CeladonCityYoungster1Script::
	msgbox CeladonCityYoungster1Script_Text_0, MSGBOX_NPC
	return


CeladonCityYoungster2Script::
	msgbox CeladonCityYoungster2Script_Text_0, MSGBOX_NPC
	return


CeladonCityTeacher2Script::
	msgbox CeladonCityTeacher2Script_Text_0, MSGBOX_NPC
	return


CeladonCityLassScript::
	msgbox CeladonCityLassScript_Text_0, MSGBOX_NPC
	return


CeladonCitySign::
	msgbox CeladonCitySign_Text_0, MSGBOX_SIGN
	return


CeladonGymSign::
	msgbox CeladonGymSign_Text_0, MSGBOX_SIGN
	return


CeladonCityDeptStoreSign::
	msgbox CeladonCityDeptStoreSign_Text_0, MSGBOX_SIGN
	return


CeladonCityMansionSign::
	msgbox CeladonCityMansionSign_Text_0, MSGBOX_SIGN
	return


CeladonCityTrainerTips::
	msgbox CeladonCityTrainerTips_Text_0, MSGBOX_SIGN
	return


CeladonCityPokecenterSign::
	msgbox CeladonCityPokecenterSign_Text_0, MSGBOX_SIGN
	return


CeladonCityFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_CELADON
	end

CeladonCityPoliwrath::
	lock
	message CeladonCityPoliwrathText
	waitmessage
	playmoncry SPECIES_POLIWRATH, 0
	waitbuttonpress
	closemessage
	releaseall
	end

CeladonCityPoliwrathText:
	.string "POLIWRATH: Croak!$"

CeladonCityTeacher1Script::
	lock
	faceplayer
	message CeladonCityTeacher1Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeladonCityTeacher1Text:
	.string "(CeladonCityTeacher1Text: text not ported yet)$"

CeladonCityGameCornerSign::
	lockall
	message CeladonCityGameCornerSignText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeladonCityGameCornerSignText:
	.string "(CeladonCityGameCornerSignText: text not ported yet)$"

CeladonCityFisherScript_Text_0:
	.string "This POLIWRATH is\n"
	.string "my partner.\p"
	.string "I wonder if it'll\n"
	.string "ever evolve into a\l"
	.string "frog POKéMON.$"

CeladonCityGramps1Script_Text_0:
	.string "GRIMER have been\n"
	.string "appearing lately.\p"
	.string "See that pond out\n"
	.string "in front of the\p"
	.string "house? GRIMER live\n"
	.string "there now.\p"
	.string "Where did they\n"
	.string "come from? This is\l"
	.string "a serious problem…$"

CeladonCityGramps2Script_Text_0:
	.string "Nihihi! This GYM\n"
	.string "is great! Only\p"
	.string "girls are allowed\n"
	.string "here!$"

CeladonCityYoungster1Script_Text_0:
	.string "Want to know a\n"
	.string "secret?\p"
	.string "CELADON MANSION\n"
	.string "has a hidden back\l"
	.string "door.$"

CeladonCityYoungster2Script_Text_0:
	.string "They're holding an\n"
	.string "eating contest at\l"
	.string "the restaurant.\p"
	.string "Just watching them\n"
	.string "go at it makes me\l"
	.string "feel bloated…$"

CeladonCityTeacher2Script_Text_0:
	.string "CELADON DEPT.STORE\n"
	.string "has the biggest\p"
	.string "and best selection\n"
	.string "of merchandise.\p"
	.string "If you can't get\n"
	.string "it there, you\p"
	.string "can't get it any-\n"
	.string "where.\p"
	.string "Gee… I sound like\n"
	.string "a sales clerk.$"

CeladonCityLassScript_Text_0:
	.string "Looking at the\n"
	.string "ground while I was\p"
	.string "walking made me\n"
	.string "dizzy.$"

CeladonCitySign_Text_0:
	.string "CELADON CITY\p"
	.string "The City of\n"
	.string "Rainbow Dreams$"

CeladonGymSign_Text_0:
	.string "CELADON CITY\n"
	.string "POKéMON GYM\l"
	.string "LEADER: ERIKA\p"
	.string "The Nature-Loving\n"
	.string "Princess$"

CeladonCityDeptStoreSign_Text_0:
	.string "Find What You\n"
	.string "Need at CELADON\l"
	.string "DEPT.STORE!$"

CeladonCityMansionSign_Text_0:
	.string "CELADON MANSION$"

CeladonCityTrainerTips_Text_0:
	.string "TRAINER TIPS\p"
	.string "GUARD SPEC.\n"
	.string "protects POKéMON\p"
	.string "against SPECIAL\n"
	.string "attacks such as\l"
	.string "fire and water.\p"
	.string "Get your items at\n"
	.string "CELADON DEPT.\l"
	.string "STORE!$"

CeladonCityPokecenterSign_Text_0:
	.string "Heal Your POKéMON!\n"
	.string "POKéMON CENTER$"
