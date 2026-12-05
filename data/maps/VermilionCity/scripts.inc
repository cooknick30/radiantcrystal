VermilionCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VermilionCityFlypointCallback_Callback
	.byte 0


VermilionCityTeacherScript::
	msgbox VermilionCityTeacherScript_Text_0, MSGBOX_NPC
	return


VermilionMachopOwner::
	msgbox VermilionMachopOwner_Text_0, MSGBOX_NPC
	return


VermilionCitySuperNerdScript::
	msgbox VermilionCitySuperNerdScript_Text_0, MSGBOX_NPC
	return


VermilionCitySign::
	msgbox VermilionCitySign_Text_0, MSGBOX_SIGN
	return


VermilionGymSign::
	msgbox VermilionGymSign_Text_0, MSGBOX_SIGN
	return


PokemonFanClubSign::
	msgbox PokemonFanClubSign_Text_0, MSGBOX_SIGN
	return


VermilionCityDiglettsCaveSign::
	msgbox VermilionCityDiglettsCaveSign_Text_0, MSGBOX_SIGN
	return


VermilionCityPortSign::
	msgbox VermilionCityPortSign_Text_0, MSGBOX_SIGN
	return


VermilionCityPokecenterSign::
	msgbox VermilionCityPokecenterSign_Text_0, MSGBOX_SIGN
	return


VermilionCityMartSign::
	msgbox VermilionCityMartSign_Text_0, MSGBOX_SIGN
	return


VermilionCityFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_VERMILION
	end

VermilionCity_VermilionMachop::
	lock
	message VermilionCity_VermilionMachopText1
	waitmessage
	playmoncry SPECIES_MACHOP, 0
	waitbuttonpress
	closemessage
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 7
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	message VermilionCity_VermilionMachopText2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

VermilionCity_VermilionMachopText1:
	.string "MACHOP: Guooh\n"
	.string "gogogoh!$"

VermilionCity_VermilionMachopText2:
	.string "A MACHOP is growl-\n"
	.string "ing while stomping\l"
	.string "the ground flat.$"

VermilionCity_VermilionSnorlax::
	lock
	@ TODO: special SnorlaxAwake
	compare VAR_RESULT, FALSE
	goto_if_ne VermilionCity_VermilionSnorlax_Awake
	message VermilionCitySnorlaxSleepingText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

VermilionCity_VermilionSnorlax_Awake::
	message VermilionCityRadioNearSnorlaxText
	waitmessage
	delay 30
	playmoncry SPECIES_SNORLAX, 0
	closemessage
	@ loadvar VAR_BATTLETYPE, BATTLETYPE_FORCEITEM: Emerald scripted wild battles cannot be run from
	setwildbattle SPECIES_SNORLAX, 50, ITEM_NONE
	dowildbattle
	removeobject 5
	setflag FLAG_FOUGHT_SNORLAX
	releaseall
	end

VermilionCitySnorlaxSleepingText:
	.string "SNORLAX is snoring\n"
	.string "peacefully…$"

VermilionCityRadioNearSnorlaxText:
	.string "The POKéGEAR was\n"
	.string "placed near the\l"
	.string "sleeping SNORLAX…\p"
	.string "…\p"
	.string "SNORLAX woke up!$"

VermilionCity_VermilionGymBadgeGuy::
	lock
	faceplayer
	goto_if_set FLAG_GOT_HP_UP_FROM_VERMILION_GUY, VermilionCity_VermilionGymBadgeGuy_AlreadyGotItem
	specialvar VAR_RESULT, Crystal_CountBadges
	compare VAR_RESULT, 16
	goto_if_eq VermilionCity_VermilionGymBadgeGuy_AllBadges
	compare VAR_RESULT, 13
	goto_if_gt VermilionCity_VermilionGymBadgeGuy_MostBadges
	compare VAR_RESULT, 9
	goto_if_gt VermilionCity_VermilionGymBadgeGuy_SomeBadges
	message VermilionCityBadgeGuyTrainerText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

VermilionCity_VermilionGymBadgeGuy_AlreadyGotItem::
	message VermilionCityBadgeGuyBattleEdgeText
	waitmessage
	waitbuttonpress
	goto VermilionCity_VermilionGymBadgeGuy_Done

VermilionCity_VermilionGymBadgeGuy_AllBadges::
	message VermilionCityBadgeGuyAllBadgesText
	waitmessage
	waitbuttonpress
	giveitem ITEM_HP_UP, 1
	compare VAR_RESULT, FALSE
	goto_if_eq VermilionCity_VermilionGymBadgeGuy_Done
	setflag FLAG_GOT_HP_UP_FROM_VERMILION_GUY
	goto VermilionCity_VermilionGymBadgeGuy_AlreadyGotItem

VermilionCity_VermilionGymBadgeGuy_MostBadges::
	message VermilionCityBadgeGuyMostBadgesText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

VermilionCity_VermilionGymBadgeGuy_SomeBadges::
	message VermilionCityBadgeGuySomeBadgesText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

VermilionCityBadgeGuyTrainerText:
	.string "Skilled trainers\n"
	.string "gather in KANTO.\p"
	.string "GYM LEADERS are\n"
	.string "especially strong.\p"
	.string "They won't be easy\n"
	.string "to defeat.$"

VermilionCityBadgeGuyBattleEdgeText:
	.string "Having a variety\n"
	.string "of POKéMON types\p"
	.string "should give you an\n"
	.string "edge in battle.\p"
	.string "I'm sure the KANTO\n"
	.string "GYM BADGES will\l"
	.string "help you.$"

VermilionCity_VermilionGymBadgeGuy_Done::
	closemessage
	releaseall
	end

VermilionCityBadgeGuyAllBadgesText:
	.string "Congratulations!\p"
	.string "You got all the\n"
	.string "KANTO GYM BADGES.\p"
	.string "I've got a reward\n"
	.string "for your efforts.$"

VermilionCityBadgeGuyMostBadgesText:
	.string "I guess you'll be\n"
	.string "finished with your\p"
	.string "conquest of KANTO\n"
	.string "GYMS soon.\p"
	.string "Let me know if\n"
	.string "you get all eight\l"
	.string "BADGES.$"

VermilionCityBadgeGuySomeBadgesText:
	.string "You've started to\n"
	.string "collect KANTO GYM\l"
	.string "BADGES?\p"
	.string "Don't you agree\n"
	.string "that the trainers\l"
	.string "here are tough?$"

VermilionCityTeacherScript_Text_0:
	.string "VERMILION PORT is\n"
	.string "KANTO's seaside\l"
	.string "gateway.\p"
	.string "Luxury liners from\n"
	.string "around the world\l"
	.string "dock here.$"

VermilionMachopOwner_Text_0:
	.string "My POKéMON is\n"
	.string "preparing the land\l"
	.string "for construction.\p"
	.string "But I have no\n"
	.string "money to start the\l"
	.string "project…$"

VermilionCitySuperNerdScript_Text_0:
	.string "There are eight\n"
	.string "GYMS in KANTO.\p"
	.string "That big building\n"
	.string "is VERMILION's\l"
	.string "POKéMON GYM.$"

VermilionCitySign_Text_0:
	.string "VERMILION CITY\p"
	.string "The Port of\n"
	.string "Exquisite Sunsets$"

VermilionGymSign_Text_0:
	.string "VERMILION CITY\n"
	.string "POKéMON GYM\l"
	.string "LEADER: LT.SURGE\p"
	.string "The Lightning\n"
	.string "American$"

PokemonFanClubSign_Text_0:
	.string "POKéMON FAN CLUB\p"
	.string "All POKéMON Fans\n"
	.string "Welcome!$"

VermilionCityDiglettsCaveSign_Text_0:
	.string "DIGLETT'S CAVE$"

VermilionCityPortSign_Text_0:
	.string "VERMILION PORT\n"
	.string "ENTRANCE$"

VermilionCityPokecenterSign_Text_0:
	.string "Heal Your POKéMON!\n"
	.string "POKéMON CENTER$"

VermilionCityMartSign_Text_0:
	.string "For All Your\n"
	.string "POKéMON Needs\p"
	.string "POKéMON MART$"
