CherrygroveCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CherrygroveCityFlypointCallback_Callback
	.byte 0


CherrygroveCitySign::
	msgbox CherrygroveCitySign_Text_0, MSGBOX_SIGN
	return


GuideGentsHouseSign::
	msgbox GuideGentsHouseSign_Text_0, MSGBOX_SIGN
	return


CherrygroveCityMartSign::
	msgbox CherrygroveCityMartSign_Text_0, MSGBOX_SIGN
	return


CherrygroveCityPokecenterSign::
	msgbox CherrygroveCityPokecenterSign_Text_0, MSGBOX_SIGN
	return


CherrygroveCityFlypointCallback_Callback::
	setflag FLAG_VISITED_CHERRYGROVE_CITY
	end

CherrygroveCityGuideGent::
	lock
	faceplayer
	message CherrygroveCity_GuideGentIntroText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq CherrygroveCityGuideGent_No
	goto CherrygroveCityGuideGent_Yes

CherrygroveCity_GuideGentIntroText:
	.string "You're a rookie\n"
	.string "trainer, aren't\l"
	.string "you? I can tell!\p"
	.string "That's OK! Every-\n"
	.string "one is a rookie\l"
	.string "at some point!\p"
	.string "If you'd like, I\n"
	.string "can teach you a\l"
	.string "few things.$"

CherrygroveCityGuideGent_No::
	message CherrygroveCity_GuideGentNoText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CherrygroveCityGuideGent_Yes::
	message CherrygroveCity_GuideGentTourText1
	waitmessage
	waitbuttonpress
	closemessage
	playbgm MUS_FOLLOW_ME, FALSE
	@ TODO: follow CHERRYGROVECITY_GRAMPS, PLAYER (no follow in this engine yet)
	applymovement 1, CherrygroveCity_GuideGentMovement1
	waitmovement 0
	message CherrygroveCity_GuideGentPokecenterText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 1, CherrygroveCity_GuideGentMovement2
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	message CherrygroveCity_GuideGentMartText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 1, CherrygroveCity_GuideGentMovement3
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	message CherrygroveCity_GuideGentRoute30Text
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 1, CherrygroveCity_GuideGentMovement4
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	message CherrygroveCity_GuideGentSeaText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 1, CherrygroveCity_GuideGentMovement5
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	delay 120
	turnobject 1, DIR_WEST
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	message CherrygroveCity_GuideGentGiftText
	waitmessage
	waitbuttonpress
	bufferstring 1, CherrygroveCityGuideGent_mapcardname
	call CherrygroveCityGuideGent_JumpstdReceiveItem_Call
	setflag FLAG_SYS_HAS_MAP_CARD
	message CherrygroveCity_GotMapCardText
	waitmessage
	waitbuttonpress
	message CherrygroveCity_GuideGentPokegearText
	waitmessage
	waitbuttonpress
	closemessage
	@ TODO: stopfollow (no follow in this engine yet)
	fadedefaultbgm
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	applymovement 1, CherrygroveCity_GuideGentMovement6
	waitmovement 0
	playse SE_DOOR
	removeobject 1
	clearflag FLAG_GUIDE_GENT_VISIBLE_IN_CHERRYGROVE
	waitse
	releaseall
	end

CherrygroveCity_GuideGentNoText:
	.string "Oh… It's something\n"
	.string "I enjoy doing…\p"
	.string "Fine. Come see me\n"
	.string "when you like.$"

CherrygroveCity_GuideGentTourText1:
	.string "OK, then!\n"
	.string "Follow me!$"

CherrygroveCity_GuideGentMovement1:
	walk_left
	walk_left
	walk_up
	walk_left
	face_up
	step_end

CherrygroveCity_GuideGentPokecenterText:
	.string "This is a POKéMON\n"
	.string "CENTER. They heal\p"
	.string "your POKéMON in no\n"
	.string "time at all.\p"
	.string "You'll be relying\n"
	.string "on them a lot, so\p"
	.string "you better learn\n"
	.string "about them.$"

CherrygroveCity_GuideGentMovement2:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	face_up
	step_end

CherrygroveCity_GuideGentMartText:
	.string "This is a POKéMON\n"
	.string "MART.\p"
	.string "They sell BALLS\n"
	.string "for catching wild\p"
	.string "POKéMON and other\n"
	.string "useful items.$"

CherrygroveCity_GuideGentMovement3:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	face_up
	step_end

CherrygroveCity_GuideGentRoute30Text:
	.string "ROUTE 30 is out\n"
	.string "this way.\p"
	.string "Trainers will be\n"
	.string "battling their\p"
	.string "prized POKéMON\n"
	.string "there.$"

CherrygroveCity_GuideGentMovement4:
	walk_left
	walk_left
	walk_left
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	face_left
	step_end

CherrygroveCity_GuideGentSeaText:
	.string "This is the sea,\n"
	.string "as you can see.\p"
	.string "Some POKéMON are\n"
	.string "found only in\l"
	.string "water.$"

CherrygroveCity_GuideGentMovement5:
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	face_up
	step_end

CherrygroveCity_GuideGentGiftText:
	.string "Here…\p"
	.string "It's my house!\n"
	.string "Thanks for your\l"
	.string "company.\p"
	.string "Let me give you a\n"
	.string "small gift.$"

CherrygroveCityGuideGent_mapcardname:
	.string "MAP CARD$"

CherrygroveCityGuideGent_JumpstdReceiveItem_Call::
	goto Crystal_Std_ReceiveItemScript_Call

CherrygroveCity_GotMapCardText:
	.string "{PLAYER}'s POKéGEAR\n"
	.string "now has a MAP!$"

CherrygroveCity_GuideGentPokegearText:
	.string "POKéGEAR becomes\n"
	.string "more useful as you\l"
	.string "add CARDS.\p"
	.string "I wish you luck on\n"
	.string "your journey!$"

CherrygroveCity_GuideGentMovement6:
	walk_up
	walk_up
	step_end

CherrygroveCity_ObjectEvent::
	lock
	faceplayer
	message CherrygroveCity_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CherrygroveCity_ObjectEventText:
	.string "Object event$"

CherrygroveCity_CherrygroveTeacherScript::
	lock
	faceplayer
	goto_if_set FLAG_SYS_HAS_MAP_CARD, CherrygroveCity_CherrygroveTeacherScript_HaveMapCard
	message CherrygroveCity_CherrygroveTeacherText_NoMapCard
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CherrygroveCity_CherrygroveTeacherScript_HaveMapCard::
	message CherrygroveCity_CherrygroveTeacherText_HaveMapCard
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CherrygroveCity_CherrygroveTeacherText_NoMapCard:
	.string "Did you talk to\n"
	.string "the old man by the\l"
	.string "POKéMON CENTER?\p"
	.string "He'll put a MAP of\n"
	.string "JOHTO on your\l"
	.string "POKéGEAR.$"

CherrygroveCity_CherrygroveTeacherText_HaveMapCard:
	.string "When you're with\n"
	.string "POKéMON, going\l"
	.string "anywhere is fun.$"

CherrygroveCity_CherrygroveYoungsterScript::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEDEX_GET, CherrygroveCity_CherrygroveYoungsterScript_HavePokedex
	message CherrygroveCity_CherrygroveYoungsterText_NoPokedex
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CherrygroveCity_CherrygroveYoungsterScript_HavePokedex::
	message CherrygroveCity_CherrygroveYoungsterText_HavePokedex
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CherrygroveCity_CherrygroveYoungsterText_NoPokedex:
	.string "MR.POKéMON's house\n"
	.string "is still farther\l"
	.string "up ahead.$"

CherrygroveCity_CherrygroveYoungsterText_HavePokedex:
	.string "I battled the\n"
	.string "trainers on the\l"
	.string "road.\p"
	.string "My POKéMON lost.\n"
	.string "They're a mess! I\p"
	.string "must take them to\n"
	.string "a POKéMON CENTER.$"

CherrygroveCity_MysticWaterGuy::
	lock
	faceplayer
	goto_if_set FLAG_GOT_MYSTIC_WATER_IN_CHERRYGROVE, CherrygroveCity_MysticWaterGuy_After
	message CherrygroveCity_MysticWaterGuyTextBefore
	waitmessage
	waitbuttonpress
	giveitem ITEM_MYSTIC_WATER, 1
	compare VAR_RESULT, FALSE
	goto_if_eq CherrygroveCity_MysticWaterGuy_Exit
	setflag FLAG_GOT_MYSTIC_WATER_IN_CHERRYGROVE
	goto CherrygroveCity_MysticWaterGuy_After

CherrygroveCity_MysticWaterGuy_After::
	message CherrygroveCity_MysticWaterGuyTextAfter
	waitmessage
	waitbuttonpress
	goto CherrygroveCity_MysticWaterGuy_Exit

CherrygroveCity_MysticWaterGuyTextBefore:
	.string "A POKéMON I caught\n"
	.string "had an item.\p"
	.string "I think it's\n"
	.string "MYSTIC WATER.\p"
	.string "I don't need it,\n"
	.string "so do you want it?$"

CherrygroveCity_MysticWaterGuy_Exit::
	closemessage
	releaseall
	end

CherrygroveCity_MysticWaterGuyTextAfter:
	.string "Back to fishing\n"
	.string "for me, then.$"

CherrygroveCity_CherrygroveRivalSceneNorth::
	lockall
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	fadeoutbgm 0
	delay 30
	clearflag FLAG_RIVAL_CHERRYGROVE_CITY
	addobject 2
	applymovement 2, CherrygroveCity_RivalWalksToYou
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	playbgm MUS_ENCOUNTER_RIVAL, FALSE
	message CherrygroveCity_CherrygroveRivalText_Seen
	waitmessage
	waitbuttonpress
	closemessage
	compare VAR_STARTER_MON, 1
	goto_if_eq CherrygroveCity_CherrygroveRivalSceneNorth_Totodile
	compare VAR_STARTER_MON, 0
	goto_if_eq CherrygroveCity_CherrygroveRivalSceneNorth_Chikorita
	setvar VAR_LAST_TALKED, 2
	@ loadvar VAR_BATTLETYPE, BATTLETYPE_CANLOSE: Emerald scripted wild battles cannot be run from
	trainerbattle_wintext TRAINER_RIVAL_CHERRYGROVE_CYNDAQUIL, 0, CherrygroveCity_RivalCherrygroveWinText, CherrygroveCity_RivalCherrygroveLossText
	compare VAR_STARTER_MON, 0
	goto_if_eq CherrygroveCity_CherrygroveRivalSceneNorth_AfterVictorious
	goto CherrygroveCity_CherrygroveRivalSceneNorth_AfterYourDefeat

CherrygroveCity_RivalWalksToYou:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

CherrygroveCity_CherrygroveRivalText_Seen:
	.string "…… …… ……\p"
	.string "You got a POKéMON\n"
	.string "at the LAB.\p"
	.string "What a waste.\n"
	.string "A wimp like you.\p"
	.string "…… …… ……\p"
	.string "Don't you get what\n"
	.string "I'm saying?\p"
	.string "Well, I too, have\n"
	.string "a good POKéMON.\p"
	.string "I'll show you\n"
	.string "what I mean!$"

CherrygroveCity_CherrygroveRivalSceneNorth_Totodile::
	setvar VAR_LAST_TALKED, 2
	@ loadvar VAR_BATTLETYPE, BATTLETYPE_CANLOSE: Emerald scripted wild battles cannot be run from
	trainerbattle_wintext TRAINER_RIVAL_CHERRYGROVE_TOTODILE, 0, CherrygroveCity_RivalCherrygroveWinText, CherrygroveCity_RivalCherrygroveLossText
	compare VAR_STARTER_MON, 1
	goto_if_eq CherrygroveCity_CherrygroveRivalSceneNorth_AfterVictorious
	goto CherrygroveCity_CherrygroveRivalSceneNorth_AfterYourDefeat

CherrygroveCity_CherrygroveRivalSceneNorth_Chikorita::
	setvar VAR_LAST_TALKED, 2
	@ loadvar VAR_BATTLETYPE, BATTLETYPE_CANLOSE: Emerald scripted wild battles cannot be run from
	trainerbattle_wintext TRAINER_RIVAL_CHERRYGROVE_CHIKORITA, 0, CherrygroveCity_RivalCherrygroveWinText, CherrygroveCity_RivalCherrygroveLossText
	compare VAR_STARTER_MON, 0
	goto_if_eq CherrygroveCity_CherrygroveRivalSceneNorth_AfterVictorious
	goto CherrygroveCity_CherrygroveRivalSceneNorth_AfterYourDefeat

CherrygroveCity_RivalCherrygroveWinText:
	.string "Humph. Are you\n"
	.string "happy you won?$"

CherrygroveCity_RivalCherrygroveLossText:
	.string "Humph. That was a\n"
	.string "waste of time.$"

CherrygroveCity_CherrygroveRivalSceneNorth_AfterVictorious::
	playbgm MUS_RIVAL_EXIT, FALSE
	message CherrygroveCity_CherrygroveRivalText_YouWon
	waitmessage
	waitbuttonpress
	closemessage
	goto CherrygroveCity_CherrygroveRivalSceneNorth_FinishRival

CherrygroveCity_CherrygroveRivalSceneNorth_AfterYourDefeat::
	playbgm MUS_RIVAL_EXIT, FALSE
	message CherrygroveCity_CherrygroveRivalText_YouLost
	waitmessage
	waitbuttonpress
	closemessage
	goto CherrygroveCity_CherrygroveRivalSceneNorth_FinishRival

CherrygroveCity_CherrygroveRivalText_YouWon:
	.string "…… …… ……\p"
	.string "My name's ???.\p"
	.string "I'm going to be\n"
	.string "the world's great-\l"
	.string "est POKéMON\l"
	.string "trainer.$"

CherrygroveCity_CherrygroveRivalSceneNorth_FinishRival::
	playse SE_SELECT
	applymovement OBJ_EVENT_ID_PLAYER, CherrygroveCity_RivalPushesYouOutOfTheWay
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	applymovement 2, CherrygroveCity_RivalExitsStageLeft
	waitmovement 0
	removeobject 2
	setvar VAR_SCENE_CHERRYGROVE_CITY, SCENE_CHERRYGROVECITY_NOOP
	special HealPlayerParty
	fadedefaultbgm
	releaseall
	end

CherrygroveCity_CherrygroveRivalText_YouLost:
	.string "…… …… ……\p"
	.string "My name's ???.\p"
	.string "I'm going to be\n"
	.string "the world's great-\l"
	.string "est POKéMON\l"
	.string "trainer.$"

CherrygroveCity_RivalPushesYouOutOfTheWay:
	walk_fast_down
	face_up
	step_end

CherrygroveCity_RivalExitsStageLeft:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	step_end

CherrygroveCity_CherrygroveRivalSceneSouth::
	lockall
	setobjectxyperm 2, 39, 7
	goto CherrygroveCity_CherrygroveRivalSceneNorth

CherrygroveCitySign_Text_0:
	.string "CHERRYGROVE CITY\p"
	.string "The City of Cute,\n"
	.string "Fragrant Flowers$"

GuideGentsHouseSign_Text_0:
	.string "GUIDE GENT'S HOUSE$"

CherrygroveCityMartSign_Text_0:
	.string "For All Your\n"
	.string "POKéMON Needs\p"
	.string "POKéMON MART$"

CherrygroveCityPokecenterSign_Text_0:
	.string "Heal Your POKéMON!\n"
	.string "POKéMON CENTER$"
