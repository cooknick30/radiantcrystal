BlackthornCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, BlackthornCity_MAP_SCRIPT_ON_TRANSITION_Chain
	.byte 0


BlackthornGramps1Script::
	msgbox BlackthornGramps1Script_Text_0, MSGBOX_NPC
	return


BlackthornGramps2Script::
	msgbox BlackthornGramps2Script_Text_0, MSGBOX_NPC
	return


BlackthornCooltrainerF1Script::
	msgbox BlackthornCooltrainerF1Script_Text_0, MSGBOX_NPC
	return


BlackthornYoungsterScript::
	msgbox BlackthornYoungsterScript_Text_0, MSGBOX_NPC
	return


BlackthornCooltrainerF2Script::
	msgbox BlackthornCooltrainerF2Script_Text_0, MSGBOX_NPC
	return


BlackthornCitySign::
	msgbox BlackthornCitySign_Text_0, MSGBOX_SIGN
	return


BlackthornGymSign::
	msgbox BlackthornGymSign_Text_0, MSGBOX_SIGN
	return


MoveDeletersHouseSign::
	msgbox MoveDeletersHouseSign_Text_0, MSGBOX_SIGN
	return


DragonDensSign::
	msgbox DragonDensSign_Text_0, MSGBOX_SIGN
	return


BlackthornCityTrainerTips::
	msgbox BlackthornCityTrainerTips_Text_0, MSGBOX_SIGN
	return


BlackthornCityMartSign::
	msgbox BlackthornCityMartSign_Text_0, MSGBOX_SIGN
	return


BlackthornCityPokecenterSign::
	msgbox BlackthornCityPokecenterSign_Text_0, MSGBOX_SIGN
	return


BlackthornCityFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_BLACKTHORN
	end

BlackthornCitySantosCallback_Callback::
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 6
	goto_if_eq BlackthornCitySantosCallback_SantosAppears_Callback
	setflag FLAG_BLACKTHORN_CITY_SANTOS_OF_SATURDAY
	end

BlackthornCitySantosCallback_SantosAppears_Callback::
	clearflag FLAG_BLACKTHORN_CITY_SANTOS_OF_SATURDAY
	end

BlackthornCity_MAP_SCRIPT_ON_TRANSITION_Chain::
	call BlackthornCityFlypointCallback_Callback_Ret
	goto BlackthornCitySantosCallback_Callback

BlackthornCityFlypointCallback_Callback_Ret::
	call BlackthornCityFlypointCallback_Callback
	return

BlackthornCity_BlackthornSuperNerdScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_CLAIR, BlackthornCity_BlackthornSuperNerdScript_BeatClair
	goto_if_set FLAG_CLEARED_RADIO_TOWER, BlackthornCity_BlackthornSuperNerdScript_ClearedRadioTower
	message BlackthornCity_Text_ClairIsOut
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BlackthornCity_BlackthornSuperNerdScript_BeatClair::
	message BlackthornCity_Text_ClairIsBeaten
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BlackthornCity_BlackthornSuperNerdScript_ClearedRadioTower::
	message BlackthornCity_Text_ClairIsIn
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BlackthornCity_Text_ClairIsOut:
	.string "I am sorry.\p"
	.string "CLAIR, our GYM\n"
	.string "LEADER, entered\p"
	.string "the DRAGON'S DEN\n"
	.string "behind the GYM.\p"
	.string "I have no idea\n"
	.string "when our LEADER\l"
	.string "will return.$"

BlackthornCity_Text_ClairIsBeaten:
	.string "You defeated\n"
	.string "CLAIR?\p"
	.string "That's amazing!\p"
	.string "I've never heard\n"
	.string "of her losing to\p"
	.string "anyone other than\n"
	.string "LANCE.$"

BlackthornCity_Text_ClairIsIn:
	.string "CLAIR, our GYM\n"
	.string "LEADER, is waiting\l"
	.string "for you.\p"
	.string "However, it would\n"
	.string "be impossible for\p"
	.string "a run-of-the-mill\n"
	.string "trainer to win.$"

BlackthornCity_BlackthornBlackBeltScript::
	lock
	faceplayer
	goto_if_set FLAG_CLEARED_RADIO_TOWER, BlackthornCity_BlackthornBlackBeltScript_ClearedRadioTower
	message BlackthornCity_BlackBeltText_WeirdRadio
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BlackthornCity_BlackthornBlackBeltScript_ClearedRadioTower::
	message BlackthornCity_BlackBeltText_VoicesInMyHead
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BlackthornCity_BlackBeltText_WeirdRadio:
	.string "My radio's busted?\n"
	.string "Lately, I only get\l"
	.string "this weird signal.$"

BlackthornCity_BlackBeltText_VoicesInMyHead:
	.string "Arooo! Voices in\n"
	.string "my head!\p"
	.string "Huh? I'm listening\n"
	.string "to my radio!$"

BlackthornCity_SantosScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_SPELL_TAG_FROM_SANTOS, BlackthornCity_SantosScript_Saturday
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 6
	goto_if_ne BlackthornCity_SantosScript_NotSaturday
	goto_if_set FLAG_MET_SANTOS_OF_SATURDAY, BlackthornCity_SantosScript_MetSantos
	message BlackthornCity_MeetSantosText
	waitmessage
	waitbuttonpress
	setflag FLAG_MET_SANTOS_OF_SATURDAY
	goto BlackthornCity_SantosScript_MetSantos

BlackthornCity_SantosScript_Saturday::
	message BlackthornCity_SantosSaturdayText
	waitmessage
	waitbuttonpress
	goto BlackthornCity_SantosScript_Done

BlackthornCity_SantosScript_NotSaturday::
	message BlackthornCity_SantosNotSaturdayText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BlackthornCity_SantosScript_MetSantos::
	message BlackthornCity_SantosGivesGiftText
	waitmessage
	waitbuttonpress
	giveitem ITEM_SPELL_TAG, 1
	compare VAR_RESULT, FALSE
	goto_if_eq BlackthornCity_SantosScript_Done
	setflag FLAG_GOT_SPELL_TAG_FROM_SANTOS
	message BlackthornCity_SantosGaveGiftText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BlackthornCity_MeetSantosText:
	.string "SANTOS: …\p"
	.string "It's Saturday…\p"
	.string "I'm SANTOS of\n"
	.string "Saturday…$"

BlackthornCity_SantosSaturdayText:
	.string "SANTOS: …\p"
	.string "See you again on\n"
	.string "another Saturday…\p"
	.string "I won't have any\n"
	.string "more gifts…$"

BlackthornCity_SantosScript_Done::
	closemessage
	releaseall
	end

BlackthornCity_SantosNotSaturdayText:
	.string "SANTOS: Today's\n"
	.string "not Saturday…$"

BlackthornCity_SantosGivesGiftText:
	.string "You can have this…$"

BlackthornCity_SantosGaveGiftText:
	.string "SANTOS: …\p"
	.string "SPELL TAG…\p"
	.string "Ghost-type moves\n"
	.string "get stronger…\p"
	.string "It will frighten\n"
	.string "you…$"

BlackthornGramps1Script_Text_0:
	.string "No. Only chosen\n"
	.string "trainers may train\p"
	.string "here.\n"
	.string "Please leave.$"

BlackthornGramps2Script_Text_0:
	.string "If CLAIR allows\n"
	.string "it, her grand-\l"
	.string "father--our MASTER\l"
	.string "--will also.\p"
	.string "You may enter.$"

BlackthornCooltrainerF1Script_Text_0:
	.string "Are you going to\n"
	.string "make your POKéMON\l"
	.string "forget some moves?$"

BlackthornYoungsterScript_Text_0:
	.string "Dragon masters all\n"
	.string "come from the city\l"
	.string "of BLACKTHORN.$"

BlackthornCooltrainerF2Script_Text_0:
	.string "Wow, you came\n"
	.string "through the ICE\l"
	.string "PATH?\p"
	.string "You must be a real\n"
	.string "hotshot trainer!$"

BlackthornCitySign_Text_0:
	.string "BLACKTHORN CITY\p"
	.string "A Quiet Mountain\n"
	.string "Retreat$"

BlackthornGymSign_Text_0:
	.string "BLACKTHORN CITY\n"
	.string "POKéMON GYM\l"
	.string "LEADER: CLAIR\p"
	.string "The Blessed User\n"
	.string "of Dragon POKéMON$"

MoveDeletersHouseSign_Text_0:
	.string "MOVE DELETER'S\n"
	.string "HOUSE$"

DragonDensSign_Text_0:
	.string "DRAGON'S DEN\n"
	.string "AHEAD$"

BlackthornCityTrainerTips_Text_0:
	.string "TRAINER TIPS\p"
	.string "A POKéMON holding\n"
	.string "a MIRACLEBERRY\p"
	.string "will cure itself\n"
	.string "of any status\l"
	.string "problem.$"

BlackthornCityMartSign_Text_0:
	.string "For All Your\n"
	.string "POKéMON Needs\p"
	.string "POKéMON MART$"

BlackthornCityPokecenterSign_Text_0:
	.string "Heal Your POKéMON!\n"
	.string "POKéMON CENTER$"
