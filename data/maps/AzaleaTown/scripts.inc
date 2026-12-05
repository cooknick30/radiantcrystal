AzaleaTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AzaleaTownFlypointCallback_Callback
	.byte 0


AzaleaTownRocket1Script::
	msgbox AzaleaTownRocket1Script_Text_0, MSGBOX_NPC
	return


AzaleaTownTeacherScript::
	msgbox AzaleaTownTeacherScript_Text_0, MSGBOX_NPC
	return


AzaleaTownYoungsterScript::
	msgbox AzaleaTownYoungsterScript_Text_0, MSGBOX_NPC
	return


AzaleaTownRocket2Script::
	msgbox AzaleaTownRocket2Script_Text_0, MSGBOX_NPC
	return


AzaleaTownSign::
	msgbox AzaleaTownSign_Text_0, MSGBOX_SIGN
	return


KurtsHouseSign::
	msgbox KurtsHouseSign_Text_0, MSGBOX_SIGN
	return


AzaleaGymSign::
	msgbox AzaleaGymSign_Text_0, MSGBOX_SIGN
	return


SlowpokeWellSign::
	msgbox SlowpokeWellSign_Text_0, MSGBOX_SIGN
	return


CharcoalKilnSign::
	msgbox CharcoalKilnSign_Text_0, MSGBOX_SIGN
	return


AzaleaTownPokecenterSign::
	msgbox AzaleaTownPokecenterSign_Text_0, MSGBOX_SIGN
	return


AzaleaTownMartSign::
	msgbox AzaleaTownMartSign_Text_0, MSGBOX_SIGN
	return


AzaleaTownIlextForestSign::
	msgbox AzaleaTownIlextForestSign_Text_0, MSGBOX_SIGN
	return


AzaleaTownFlypointCallback_Callback::
	setflag FLAG_VISITED_AZALEA_TOWN
	end

AzaleaTownGrampsScript::
	lock
	faceplayer
	goto_if_set FLAG_CLEARED_SLOWPOKE_WELL, AzaleaTownGrampsScript_ClearedWell
	message AzaleaTownGrampsTextBefore
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

AzaleaTownGrampsScript_ClearedWell::
	message AzaleaTownGrampsTextAfter
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

AzaleaTownGrampsTextBefore:
	.string "The SLOWPOKE have\n"
	.string "disappeared from\l"
	.string "town…\p"
	.string "I heard their\n"
	.string "TAILS are being\l"
	.string "sold somewhere.$"

AzaleaTownGrampsTextAfter:
	.string "The SLOWPOKE have\n"
	.string "returned.\p"
	.string "Knowing them, they\n"
	.string "could've just been\p"
	.string "goofing off some-\n"
	.string "where.$"

AzaleaTownSlowpokeScript::
	lock
	message AzaleaTownSlowpokeText1
	waitmessage
	delay 120
	message AzaleaTownSlowpokeText2
	waitmessage
	playmoncry SPECIES_SLOWPOKE, 0
	waitbuttonpress
	closemessage
	releaseall
	end

AzaleaTownSlowpokeText1:
	.string "SLOWPOKE: …\p"
	.string "…… …… ……$"

AzaleaTownSlowpokeText2:
	.string "…… ……Yawn?$"

AzaleaTown_ObjectEvent::
	lock
	faceplayer
	message AzaleaTown_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

AzaleaTown_ObjectEventText:
	.string "Object event$"

AzaleaTownKurtScript::
	lock
	faceplayer
	message AzaleaTownKurtText3
	waitmessage
	waitbuttonpress
	turnobject 12, DIR_WEST
	closemessage
	releaseall
	end

AzaleaTownKurtText3:
	.string "Could you go see\n"
	.string "why ILEX FOREST is\l"
	.string "so restless?$"

AzaleaTownRivalBattleScene1::
	lockall
	setobjectxyperm 10, 11, 11
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	fadeoutbgm 0
	delay 30
	clearflag FLAG_RIVAL_AZALEA_TOWN
	addobject 10
	applymovement 10, AzaleaTownRivalBattleApproachMovement1
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	goto AzaleaTownRivalBattleScript

AzaleaTownRivalBattleApproachMovement1:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	face_up
	step_end

AzaleaTownRivalBattleScript::
	playbgm MUS_ENCOUNTER_RIVAL, FALSE
	message AzaleaTownRivalBeforeText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_RIVAL_AZALEA_TOWN
	compare VAR_STARTER_MON, 1
	goto_if_eq AzaleaTownRivalBattleScript_Totodile
	compare VAR_STARTER_MON, 0
	goto_if_eq AzaleaTownRivalBattleScript_Chikorita
	setvar VAR_LAST_TALKED, 10
	trainerbattle_wintext TRAINER_RIVAL_AZALEA_CYNDAQUIL, 0, AzaleaTownRivalWinText, AzaleaTownRivalLossText
	goto AzaleaTownRivalBattleScript_AfterBattle

AzaleaTownRivalBeforeText:
	.string "…Tell me some-\n"
	.string "thing.\p"
	.string "Is it true that\n"
	.string "TEAM ROCKET has\l"
	.string "returned?\p"
	.string "What? You beat\n"
	.string "them? Hah! Quit\l"
	.string "lying.\p"
	.string "You're not joking?\n"
	.string "Then let's see how\l"
	.string "good you are.$"

AzaleaTownRivalBattleScript_Totodile::
	setvar VAR_LAST_TALKED, 10
	trainerbattle_wintext TRAINER_RIVAL_AZALEA_TOTODILE, 0, AzaleaTownRivalWinText, AzaleaTownRivalLossText
	goto AzaleaTownRivalBattleScript_AfterBattle

AzaleaTownRivalBattleScript_Chikorita::
	setvar VAR_LAST_TALKED, 10
	trainerbattle_wintext TRAINER_RIVAL_AZALEA_CHIKORITA, 0, AzaleaTownRivalWinText, AzaleaTownRivalLossText
	goto AzaleaTownRivalBattleScript_AfterBattle

AzaleaTownRivalWinText:
	.string "… Humph! Useless\n"
	.string "POKéMON!\p"
	.string "Listen, you. You\n"
	.string "only won because\p"
	.string "my POKéMON were\n"
	.string "weak.$"

AzaleaTownRivalLossText:
	.string "…Humph! I knew\n"
	.string "you were lying.$"

AzaleaTownRivalBattleScript_AfterBattle::
	playbgm MUS_RIVAL_EXIT, FALSE
	message AzaleaTownRivalAfterText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	applymovement 10, AzaleaTownRivalBattleExitMovement
	waitmovement 0
	playse SE_EXIT
	removeobject 10
	setvar VAR_SCENE_AZALEA_TOWN, SCENE_AZALEATOWN_NOOP
	waitse
	fadedefaultbgm
	releaseall
	end

AzaleaTownRivalAfterText:
	.string "I hate the weak.\p"
	.string "POKéMON, trainers.\n"
	.string "It doesn't matter\l"
	.string "who or what.\p"
	.string "I'm going to be\n"
	.string "strong and wipe\l"
	.string "out the weak.\p"
	.string "That goes for TEAM\n"
	.string "ROCKET too.\p"
	.string "They act big and\n"
	.string "tough in a group.\p"
	.string "But get them\n"
	.string "alone, and they're\l"
	.string "weak.\p"
	.string "I hate them all.\p"
	.string "You stay out of my\n"
	.string "way. A weakling\p"
	.string "like you is only a\n"
	.string "distraction.$"

AzaleaTownRivalBattleExitMovement:
	walk_left
	walk_left
	walk_left
	step_end

AzaleaTownRivalBattleScene2::
	lockall
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	fadeoutbgm 0
	delay 30
	clearflag FLAG_RIVAL_AZALEA_TOWN
	addobject 10
	applymovement 10, AzaleaTownRivalBattleApproachMovement2
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	goto AzaleaTownRivalBattleScript

AzaleaTownRivalBattleApproachMovement2:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	face_down
	step_end

AzaleaTownCelebiScene::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, AzaleaTownPlayerLeavesKurtsHouseMovement
	waitmovement 0
	message AzaleaTownKurtText1
	waitmessage
	waitbuttonpress
	turnobject 12, DIR_EAST
	message AzaleaTownKurtText2
	waitmessage
	waitbuttonpress
	message AzaleaTownKurtText3
	waitmessage
	waitbuttonpress
	@ TODO: verbosegiveitem GS_BALL
	setvar VAR_RESULT, FALSE
	turnobject 12, DIR_WEST
	setflag FLAG_ENGINE_FOREST_IS_RESTLESS
	clearflag FLAG_ILEX_FOREST_LASS
	setflag FLAG_ROUTE_34_ILEX_FOREST_GATE_LASS
	setvar VAR_SCENE_AZALEA_TOWN, SCENE_AZALEATOWN_NOOP
	closemessage
	releaseall
	end

AzaleaTownPlayerLeavesKurtsHouseMovement:
	walk_left
	walk_left
	walk_up
	face_left
	step_end

AzaleaTownKurtText1:
	.string "ILEX FOREST is\n"
	.string "restless!\p"
	.string "What is going on?$"

AzaleaTownKurtText2:
	.string "{PLAYER}, here's\n"
	.string "your GS BALL back!$"

AzaleaTownRocket1Script_Text_0:
	.string "It's unsafe to go\n"
	.string "in there, so I'm\l"
	.string "standing guard.\p"
	.string "Aren't I a good\n"
	.string "Samaritan?$"

AzaleaTownTeacherScript_Text_0:
	.string "Did you come to\n"
	.string "get KURT to make\l"
	.string "some BALLS?\p"
	.string "A lot of people do\n"
	.string "just that.$"

AzaleaTownYoungsterScript_Text_0:
	.string "Cut through AZALEA\n"
	.string "and you'll be in\l"
	.string "ILEX FOREST.\p"
	.string "But these skinny\n"
	.string "trees make it\p"
	.string "impossible to get\n"
	.string "through.\p"
	.string "The CHARCOAL MAN's\n"
	.string "POKéMON can CUT\l"
	.string "down trees.$"

AzaleaTownRocket2Script_Text_0:
	.string "Do you know about\n"
	.string "SLOWPOKETAIL? I\l"
	.string "heard it's tasty!\p"
	.string "Aren't you glad I\n"
	.string "told you that?$"

AzaleaTownSign_Text_0:
	.string "AZALEA TOWN\n"
	.string "Where People and\p"
	.string "POKéMON Live in\n"
	.string "Happy Harmony$"

KurtsHouseSign_Text_0:
	.string "KURT'S HOUSE$"

AzaleaGymSign_Text_0:
	.string "AZALEA TOWN\n"
	.string "POKéMON GYM\l"
	.string "LEADER: BUGSY\p"
	.string "The Walking\n"
	.string "Bug POKéMON\l"
	.string "Encyclopedia$"

SlowpokeWellSign_Text_0:
	.string "SLOWPOKE WELL\p"
	.string "Also known as the\n"
	.string "RAINMAKER WELL.\p"
	.string "Locals believe\n"
	.string "that a SLOWPOKE's\l"
	.string "yawn summons rain.\p"
	.string "Records show that\n"
	.string "a SLOWPOKE's yawn\p"
	.string "ended a drought\n"
	.string "400 years ago.$"

CharcoalKilnSign_Text_0:
	.string "CHARCOAL KILN$"

AzaleaTownPokecenterSign_Text_0:
	.string "Heal Your POKéMON!\n"
	.string "POKéMON CENTER$"

AzaleaTownMartSign_Text_0:
	.string "For All Your\n"
	.string "POKéMON Needs\p"
	.string "POKéMON MART$"

AzaleaTownIlextForestSign_Text_0:
	.string "ILEX FOREST\p"
	.string "Enter through the\n"
	.string "gate.$"
