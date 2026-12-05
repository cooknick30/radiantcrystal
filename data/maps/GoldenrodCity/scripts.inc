GoldenrodCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodCity_MAP_SCRIPT_ON_TRANSITION_Chain
	.byte 0


GoldenrodCityPokefanMScript::
	msgbox GoldenrodCityPokefanMScript_Text_0, MSGBOX_NPC
	return


GoldenrodCityYoungster1Script::
	msgbox GoldenrodCityYoungster1Script_Text_0, MSGBOX_NPC
	return


GoldenrodCityYoungster2Script::
	msgbox GoldenrodCityYoungster2Script_Text_0, MSGBOX_NPC
	return


GoldenrodCityLassScript::
	msgbox GoldenrodCityLassScript_Text_0, MSGBOX_NPC
	return


GoldenrodCityGrampsScript::
	msgbox GoldenrodCityGrampsScript_Text_0, MSGBOX_NPC
	return


GoldenrodCityRocket1Script::
	msgbox GoldenrodCityRocket1Script_Text_0, MSGBOX_NPC
	return


GoldenrodCityRocket2Script::
	msgbox GoldenrodCityRocket2Script_Text_0, MSGBOX_NPC
	return


GoldenrodCityRocket3Script::
	msgbox GoldenrodCityRocket3Script_Text_0, MSGBOX_NPC
	return


GoldenrodCityRocket4Script::
	msgbox GoldenrodCityRocket4Script_Text_0, MSGBOX_NPC
	return


GoldenrodCityRocket5Script::
	msgbox GoldenrodCityRocket5Script_Text_0, MSGBOX_NPC
	return


GoldenrodCityRocket6Script::
	msgbox GoldenrodCityRocket6Script_Text_0, MSGBOX_NPC
	return


GoldenrodCityStationSign::
	msgbox GoldenrodCityStationSign_Text_0, MSGBOX_SIGN
	return


GoldenrodCityRadioTowerSign::
	msgbox GoldenrodCityRadioTowerSign_Text_0, MSGBOX_SIGN
	return


GoldenrodDeptStoreSign::
	msgbox GoldenrodDeptStoreSign_Text_0, MSGBOX_SIGN
	return


GoldenrodGymSign::
	msgbox GoldenrodGymSign_Text_0, MSGBOX_SIGN
	return


GoldenrodCitySign::
	msgbox GoldenrodCitySign_Text_0, MSGBOX_SIGN
	return


GoldenrodCityBikeShopSign::
	msgbox GoldenrodCityBikeShopSign_Text_0, MSGBOX_SIGN
	return


GoldenrodCityGameCornerSign::
	msgbox GoldenrodCityGameCornerSign_Text_0, MSGBOX_SIGN
	return


GoldenrodCityNameRaterSign::
	msgbox GoldenrodCityNameRaterSign_Text_0, MSGBOX_SIGN
	return


GoldenrodCityUndergroundSignNorth::
	msgbox GoldenrodCityUndergroundSignNorth_Text_0, MSGBOX_SIGN
	return


GoldenrodCityUndergroundSignSouth::
	msgbox GoldenrodCityUndergroundSignNorth_Text_0, MSGBOX_SIGN
	return


GoldenrodCityPokecenterSign::
	msgbox GoldenrodCityPokecenterSign_Text_0, MSGBOX_SIGN
	return


GoldenrodCityFlowerShopSign::
	msgbox GoldenrodCityFlowerShopSign_Text_0, MSGBOX_SIGN
	return


GoldenrodCityFlypointAndFloriaCallback_Callback::
	setflag FLAG_VISITED_GOLDENROD_CITY
	setflag FLAG_ENGINE_REACHED_GOLDENROD
	goto_if_set FLAG_MET_FLORIA, GoldenrodCityFlypointAndFloriaCallback_FloriaDone_Callback
	clearflag FLAG_FLORIA_AT_SUDOWOODO
	goto GoldenrodCityFlypointAndFloriaCallback_FloriaDone_Callback

GoldenrodCityFlypointAndFloriaCallback_FloriaDone_Callback::
	end

GoldenrodCityMoveTutorCallback_Callback::
	goto_if_unset FLAG_BEAT_ELITE_FOUR, GoldenrodCityMoveTutorCallback_MoveTutorDone_Callback
	checkitem ITEM_COIN_CASE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodCityMoveTutorCallback_MoveTutorDisappear_Callback
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 3
	goto_if_eq GoldenrodCityMoveTutorCallback_MoveTutorAppear_Callback
	compare VAR_RESULT, 6
	goto_if_eq GoldenrodCityMoveTutorCallback_MoveTutorAppear_Callback
	goto GoldenrodCityMoveTutorCallback_MoveTutorDisappear_Callback

GoldenrodCityMoveTutorCallback_MoveTutorDone_Callback::
	end

GoldenrodCityMoveTutorCallback_MoveTutorDisappear_Callback::
	setflag FLAG_GOLDENROD_CITY_MOVE_TUTOR
	end

GoldenrodCityMoveTutorCallback_MoveTutorAppear_Callback::
	goto_if_set FLAG_ENGINE_DAILY_MOVE_TUTOR, GoldenrodCityMoveTutorCallback_MoveTutorDone_Callback
	clearflag FLAG_GOLDENROD_CITY_MOVE_TUTOR
	goto GoldenrodCityMoveTutorCallback_MoveTutorDone_Callback

GoldenrodCity_MAP_SCRIPT_ON_TRANSITION_Chain::
	call GoldenrodCityFlypointAndFloriaCallback_Callback_Ret
	goto GoldenrodCityMoveTutorCallback_Callback

GoldenrodCityFlypointAndFloriaCallback_Callback_Ret::
	call GoldenrodCityFlypointAndFloriaCallback_Callback
	return

GoldenrodCityCooltrainerF1Script::
	lock
	faceplayer
	goto_if_set FLAG_CLEARED_RADIO_TOWER, GoldenrodCityCooltrainerF1Script_ClearedRadioTower
	message GoldenrodCityCooltrainerF1Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodCityCooltrainerF1Script_ClearedRadioTower::
	message GoldenrodCityCooltrainerF1Text_ClearedRadioTower
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodCityCooltrainerF1Text:
	.string "Is that man in\n"
	.string "black dressed up\p"
	.string "like a TEAM ROCKET\n"
	.string "member? How silly!$"

GoldenrodCityCooltrainerF1Text_ClearedRadioTower:
	.string "Was that man in\n"
	.string "black really part\p"
	.string "of TEAM ROCKET? I\n"
	.string "can't believe it!$"

GoldenrodCityCooltrainerF2Script::
	lock
	faceplayer
	goto_if_set FLAG_SYS_HAS_RADIO_CARD, GoldenrodCityCooltrainerF2Script_GotRadioCard
	message GoldenrodCityCooltrainerF2Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodCityCooltrainerF2Script_GotRadioCard::
	message GoldenrodCityCooltrainerF2Text_GotRadioCard
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodCityCooltrainerF2Text:
	.string "The RADIO TOWER in\n"
	.string "GOLDENROD CITY is\l"
	.string "a landmark.\p"
	.string "They're running a\n"
	.string "promotional cam- \l"
	.string "paign right now.\p"
	.string "They'll modify\n"
	.string "your POKéGEAR,\p"
	.string "so it can also\n"
	.string "serve as a radio.$"

GoldenrodCityCooltrainerF2Text_GotRadioCard:
	.string "Oh, your POKéGEAR\n"
	.string "works as a radio!$"

GoldenrodCityRocketScoutScript::
	lock
	message GoldenrodCityRocketScoutText1
	waitmessage
	waitbuttonpress
	faceplayer
	message GoldenrodCityRocketScoutText2
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 8, DIR_NORTH
	releaseall
	end

GoldenrodCityRocketScoutText1:
	.string "So this is the\n"
	.string "RADIO TOWER…$"

GoldenrodCityRocketScoutText2:
	.string "What do you want,\n"
	.string "you pest? Scram!$"

GoldenrodCity_MoveTutorScript::
	lock
	faceplayer
	message GoldenrodCityMoveTutorAskTeachAMoveText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodCity_MoveTutorScript_Refused
	@ TODO: special DisplayCoinCaseBalance
	message GoldenrodCityMoveTutorAsk4000CoinsOkayText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodCity_MoveTutorScript_Refused2
	@ TODO: checkcoins 4000
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodCity_MoveTutorScript_NotEnoughMoney
	message GoldenrodCityMoveTutorWhichMoveShouldITeachText
	waitmessage
	@ TODO: loadmenu .MoveMenuHeader
	@ TODO: verticalmenu
	@ TODO: closewindow
	compare VAR_RESULT, 1
	goto_if_eq GoldenrodCity_MoveTutorScript_Flamethrower
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodCity_MoveTutorScript_Thunderbolt
	compare VAR_RESULT, 3
	goto_if_eq GoldenrodCity_MoveTutorScript_IceBeam
	goto GoldenrodCity_MoveTutorScript_Incompatible

GoldenrodCityMoveTutorAskTeachAMoveText:
	.string "I can teach your\n"
	.string "POKéMON amazing\p"
	.string "moves if you'd\n"
	.string "like.\p"
	.string "Should I teach a\n"
	.string "new move?$"

GoldenrodCity_MoveTutorScript_Refused::
	message GoldenrodCityMoveTutorAwwButTheyreAmazingText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodCityMoveTutorAsk4000CoinsOkayText:
	.string "It will cost you\n"
	.string "4000 coins. Okay?$"

GoldenrodCity_MoveTutorScript_Refused2::
	message GoldenrodCityMoveTutorHmTooBadText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodCity_MoveTutorScript_NotEnoughMoney::
	message GoldenrodCityMoveTutorYouDontHaveEnoughCoinsText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodCityMoveTutorWhichMoveShouldITeachText:
	.string "Wahahah! You won't\n"
	.string "regret it!\p"
	.string "Which move should\n"
	.string "I teach?$"

GoldenrodCity_MoveTutorScript_Flamethrower::
	setvar VAR_RESULT, 1
	message GoldenrodCityMoveTutorMoveText
	waitmessage
	@ TODO: special MoveTutor
	compare VAR_RESULT, 0
	goto_if_eq GoldenrodCity_MoveTutorScript_TeachMove
	goto GoldenrodCity_MoveTutorScript_Incompatible

GoldenrodCity_MoveTutorScript_Thunderbolt::
	setvar VAR_RESULT, 2
	message GoldenrodCityMoveTutorMoveText
	waitmessage
	@ TODO: special MoveTutor
	compare VAR_RESULT, 0
	goto_if_eq GoldenrodCity_MoveTutorScript_TeachMove
	goto GoldenrodCity_MoveTutorScript_Incompatible

GoldenrodCity_MoveTutorScript_IceBeam::
	setvar VAR_RESULT, 3
	message GoldenrodCityMoveTutorMoveText
	waitmessage
	@ TODO: special MoveTutor
	compare VAR_RESULT, 0
	goto_if_eq GoldenrodCity_MoveTutorScript_TeachMove
	goto GoldenrodCity_MoveTutorScript_Incompatible

GoldenrodCity_MoveTutorScript_Incompatible::
	message GoldenrodCityMoveTutorBButText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodCityMoveTutorAwwButTheyreAmazingText:
	.string "Aww… But they're\n"
	.string "amazing…$"

GoldenrodCityMoveTutorHmTooBadText:
	.string "Hm, too bad. I'll\n"
	.string "have to get some\l"
	.string "cash from home…$"

GoldenrodCityMoveTutorYouDontHaveEnoughCoinsText:
	.string "…You don't have\n"
	.string "enough coins here…$"

GoldenrodCityMoveTutorMoveText:
	.string "$"

GoldenrodCity_MoveTutorScript_TeachMove::
	message GoldenrodCityMoveTutorIfYouUnderstandYouveMadeItText
	waitmessage
	waitbuttonpress
	@ TODO: takecoins 4000
	waitse
	playse SE_SHOP
	@ TODO: special DisplayCoinCaseBalance
	message GoldenrodCityMoveTutorFarewellKidText
	waitmessage
	waitbuttonpress
	closemessage
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodCity_MoveTutorScript_WalkAroundPlayer
	applymovement 15, GoldenrodCityMoveTutorEnterGameCornerMovement
	waitmovement 0
	goto GoldenrodCity_MoveTutorScript_GoInside

GoldenrodCityMoveTutorBButText:
	.string "B-but…$"

GoldenrodCityMoveTutorIfYouUnderstandYouveMadeItText:
	.string "If you understand\n"
	.string "what's so amazing\p"
	.string "about this move,\n"
	.string "you've made it as\l"
	.string "a trainer.$"

GoldenrodCityMoveTutorFarewellKidText:
	.string "Wahahah!\n"
	.string "Farewell, kid!$"

GoldenrodCity_MoveTutorScript_WalkAroundPlayer::
	applymovement 15, GoldenrodCityMoveTutorWalkAroundPlayerThenEnterGameCornerMovement
	waitmovement 0
	goto GoldenrodCity_MoveTutorScript_GoInside

GoldenrodCityMoveTutorEnterGameCornerMovement:
	walk_right
	walk_right
	walk_up
	step_end

GoldenrodCity_MoveTutorScript_GoInside::
	playse SE_DOOR
	removeobject 15
	clearflag FLAG_GOLDENROD_GAME_CORNER_MOVE_TUTOR
	setflag FLAG_ENGINE_DAILY_MOVE_TUTOR
	waitse
	releaseall
	end

GoldenrodCityMoveTutorWalkAroundPlayerThenEnterGameCornerMovement:
	walk_down
	walk_right
	walk_right
	walk_up
	walk_up
	step_end

GoldenrodCityPokefanMScript_Text_0:
	.string "They built the new\n"
	.string "RADIO TOWER to\p"
	.string "replace the old,\n"
	.string "creaky one.$"

GoldenrodCityYoungster1Script_Text_0:
	.string "I know there's a\n"
	.string "new BIKE SHOP, but\p"
	.string "I can't find it\n"
	.string "anywhere.$"

GoldenrodCityYoungster2Script_Text_0:
	.string "E-he-he-he…\p"
	.string "I got in trouble\n"
	.string "for playing in the\p"
	.string "basement of the\n"
	.string "DEPT.STORE.$"

GoldenrodCityLassScript_Text_0:
	.string "The man at that\n"
	.string "house rates your\l"
	.string "POKéMON names.\p"
	.string "He can even rename\n"
	.string "your POKéMON.$"

GoldenrodCityGrampsScript_Text_0:
	.string "Whew! This is one\n"
	.string "big town. I don't\p"
	.string "know where any-\n"
	.string "thing is.$"

GoldenrodCityRocket1Script_Text_0:
	.string "Stay out of the\n"
	.string "way! Beat it!$"

GoldenrodCityRocket2Script_Text_0:
	.string "Take over the\n"
	.string "RADIO TOWER…\p"
	.string "What? It's none of\n"
	.string "your business!$"

GoldenrodCityRocket3Script_Text_0:
	.string "POKéMON? They're\n"
	.string "nothing more than\p"
	.string "tools for making\n"
	.string "money!$"

GoldenrodCityRocket4Script_Text_0:
	.string "Our dream will\n"
	.string "soon come true…\p"
	.string "It was such a long\n"
	.string "struggle…$"

GoldenrodCityRocket5Script_Text_0:
	.string "Hey, brat! You\n"
	.string "don't belong here!\l"
	.string "Get lost!$"

GoldenrodCityRocket6Script_Text_0:
	.string "Come taste the\n"
	.string "true terror of\l"
	.string "TEAM ROCKET!$"

GoldenrodCityStationSign_Text_0:
	.string "GOLDENROD CITY\n"
	.string "STATION$"

GoldenrodCityRadioTowerSign_Text_0:
	.string "GOLDENROD CITY\n"
	.string "RADIO TOWER$"

GoldenrodDeptStoreSign_Text_0:
	.string "Full Selection of\n"
	.string "POKéMON Goods!\p"
	.string "GOLDENROD CITY\n"
	.string "DEPT.STORE$"

GoldenrodGymSign_Text_0:
	.string "GOLDENROD CITY\n"
	.string "POKéMON GYM\l"
	.string "LEADER: WHITNEY\p"
	.string "The Incredibly\n"
	.string "Pretty Girl!$"

GoldenrodCitySign_Text_0:
	.string "GOLDENROD CITY\p"
	.string "The Festive City\n"
	.string "of Opulent Charm$"

GoldenrodCityBikeShopSign_Text_0:
	.string "The World is a\n"
	.string "Cycle Path!\l"
	.string "BIKE SHOP$"

GoldenrodCityGameCornerSign_Text_0:
	.string "Your Playground!\p"
	.string "GOLDENROD CITY\n"
	.string "GAME CORNER$"

GoldenrodCityNameRaterSign_Text_0:
	.string "NAME RATER\p"
	.string "Get Your POKéMON\n"
	.string "Nicknames Rated$"

GoldenrodCityUndergroundSignNorth_Text_0:
	.string "UNDERGROUND\n"
	.string "ENTRANCE$"

GoldenrodCityPokecenterSign_Text_0:
	.string "Heal Your POKéMON!\n"
	.string "POKéMON CENTER$"

GoldenrodCityFlowerShopSign_Text_0:
	.string "Blooming Beautiful\n"
	.string "FLOWER SHOP$"
