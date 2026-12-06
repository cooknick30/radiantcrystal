DragonShrine_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, DragonShrine_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

DragonShrine_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_DRAGON_SHRINE, SCENE_DRAGONSHRINE_TAKE_TEST, DragonShrineTakeTestScene
	.2byte 0


DragonShrineTakeTestScene::
	lockall
	goto DragonShrineTakeTestScript

DragonShrineTakeTestScript::
	applymovement OBJ_EVENT_ID_PLAYER, DragonShrinePlayerWalkInMovement
	waitmovement 0
	applymovement 1, DragonShrineElderStepDownMovement
	waitmovement 0
	message DragonShrineElderGreetingText
	waitmessage
	waitbuttonpress
	goto DragonShrineTakeTestScript_Question1

DragonShrinePlayerWalkInMovement:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_right
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

DragonShrineElderStepDownMovement:
	walk_slow_down
	step_end


DragonShrineTakeTestScript_Question1::
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2
	message DragonShrineQuestion1Text
	waitmessage
	waitbuttonpress
	@ TODO: loadmenu DragonShrineQuestion1_MenuHeader
	@ TODO: verticalmenu
	@ TODO: closewindow
	compare VAR_RESULT, 1
	goto_if_eq DragonShrineTakeTestScript_RightAnswer
	compare VAR_RESULT, 2
	goto_if_eq DragonShrineTakeTestScript_WrongAnswer
	compare VAR_RESULT, 3
	goto_if_eq DragonShrineTakeTestScript_RightAnswer
	releaseall
	end


DragonShrineTakeTestScript_RightAnswer::
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_6, DragonShrineTakeTestScript_PassedTheTest
	message DragonShrineRightAnswerText
	waitmessage
	waitbuttonpress
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_5, DragonShrineTakeTestScript_Question5
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_4, DragonShrineTakeTestScript_Question4
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_3, DragonShrineTakeTestScript_Question3
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2, DragonShrineTakeTestScript_Question2
	goto DragonShrineTakeTestScript_WrongAnswer

DragonShrineTakeTestScript_WrongAnswer::
	closemessage
	turnobject 1, DIR_WEST
	message DragonShrineWrongAnswerText1
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 1, DIR_SOUTH
	message DragonShrineWrongAnswerText2
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_ANSWERED_DRAGON_MASTER_QUIZ_WRONG
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_6, DragonShrineTakeTestScript_Question5
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_5, DragonShrineTakeTestScript_Question4
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_4, DragonShrineTakeTestScript_Question3
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_3, DragonShrineTakeTestScript_Question2
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2, DragonShrineTakeTestScript_Question1
	goto DragonShrineTakeTestScript_PassedTheTest

DragonShrineTakeTestScript_PassedTheTest::
	message DragonShrinePassedTestText
	waitmessage
	waitbuttonpress
	closemessage
	playse SE_DOOR
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	@ TODO: playmusic MUSIC_CLAIR
	clearflag FLAG_DRAGON_SHRINE_CLAIR
	addobject 4
	waitse
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	delay 60
	applymovement 4, DragonShrineClairWalkInMovement
	waitmovement 0
	turnobject 4, DIR_EAST
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	turnobject 1, DIR_WEST
	message DragonShrineClairYouPassedText
	waitmessage
	waitbuttonpress
	closemessage
	fadeoutbgm 0
	applymovement 4, DragonShrineClairBigStepLeftMovement
	waitmovement 0
	message DragonShrineClairThatCantBeText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 4, DragonShrineClairSlowStepLeftMovement
	waitmovement 0
	message DragonShrineClairYoureLyingText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 1, DragonShrineElderWalkToClairMovement
	waitmovement 0
	turnobject 4, DIR_NORTH
	message DragonShrineMustIInformLanceText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 4, Crystal_Movement_EmoteShock
	waitmovement 0
	message DragonShrineIUnderstandText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 4, DragonShrineClairTwoSlowStepsRightMovement
	waitmovement 0
	message DragonShrineHereRisingBadgeText
	waitmessage
	waitbuttonpress
	setflag FLAG_BADGE08_GET
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	fadedefaultbgm
	@ TODO: specialphonecall SPECIALCALL_MASTERBALL
	setvar VAR_SCENE_DRAGON_SHRINE, SCENE_DRAGONSHRINE_NOOP
	setvar VAR_SCENE_DRAGONS_DEN_B1F, SCENE_DRAGONSDENB1F_CLAIR_GIVES_TM
	message DragonShrinePlayerReceivedRisingBadgeText
	waitmessage
	waitbuttonpress
	message DragonShrineRisingBadgeExplanationText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 1, DragonShrineElderWalkAway1Movement
	waitmovement 0
	turnobject 4, DIR_NORTH
	applymovement 1, DragonShrineElderWalkAway2Movement
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	message DragonShrineElderScoldsClairText
	waitmessage
	waitbuttonpress
	closemessage
	message DragonShrineSpeechlessText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 4, DragonShrineClairWalkOutMovement
	waitmovement 0
	playse SE_DOOR
	removeobject 4
	waitse
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1
	releaseall
	end


DragonShrineTakeTestScript_Question5::
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_6
	message DragonShrineQuestion5Text
	waitmessage
	waitbuttonpress
	@ TODO: loadmenu DragonShrineQuestion5_MenuHeader
	@ TODO: verticalmenu
	@ TODO: closewindow
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_5, DragonShrineTakeTestScript_WrongAnswer
	goto_if_unset FLAG_TEMPORARY_UNTIL_MAP_RELOAD_5, DragonShrineTakeTestScript_RightAnswer
	goto_if_unset FLAG_TEMPORARY_UNTIL_MAP_RELOAD_5, DragonShrineTakeTestScript_WrongAnswer
	goto DragonShrineTakeTestScript_RightAnswer

DragonShrineTakeTestScript_Question4::
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_5
	message DragonShrineQuestion4Text
	waitmessage
	waitbuttonpress
	@ TODO: loadmenu DragonShrineQuestion4_MenuHeader
	@ TODO: verticalmenu
	@ TODO: closewindow
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_4, DragonShrineTakeTestScript_RightAnswer
	goto_if_unset FLAG_TEMPORARY_UNTIL_MAP_RELOAD_4, DragonShrineTakeTestScript_WrongAnswer
	goto_if_unset FLAG_TEMPORARY_UNTIL_MAP_RELOAD_4, DragonShrineTakeTestScript_RightAnswer
	goto DragonShrineTakeTestScript_Question5

DragonShrineTakeTestScript_Question3::
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_4
	message DragonShrineQuestion3Text
	waitmessage
	waitbuttonpress
	@ TODO: loadmenu DragonShrineQuestion3_MenuHeader
	@ TODO: verticalmenu
	@ TODO: closewindow
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_3, DragonShrineTakeTestScript_WrongAnswer
	goto_if_unset FLAG_TEMPORARY_UNTIL_MAP_RELOAD_3, DragonShrineTakeTestScript_RightAnswer
	goto_if_unset FLAG_TEMPORARY_UNTIL_MAP_RELOAD_3, DragonShrineTakeTestScript_RightAnswer
	goto DragonShrineTakeTestScript_Question4

DragonShrineTakeTestScript_Question2::
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_3
	message DragonShrineQuestion2Text
	waitmessage
	waitbuttonpress
	@ TODO: loadmenu DragonShrineQuestion2_MenuHeader
	@ TODO: verticalmenu
	@ TODO: closewindow
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2, DragonShrineTakeTestScript_RightAnswer
	goto_if_unset FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2, DragonShrineTakeTestScript_RightAnswer
	goto_if_unset FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2, DragonShrineTakeTestScript_WrongAnswer
	goto DragonShrineTakeTestScript_Question3




DragonShrineClairWalkInMovement:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end


DragonShrineClairBigStepLeftMovement:
	lock_facing_direction
	walk_fast_left
	step_end


DragonShrineClairSlowStepLeftMovement:
	walk_slow_left
	unlock_facing_direction
	step_end


DragonShrineElderWalkToClairMovement:
	walk_slow_left
	walk_slow_left
	walk_slow_left
	face_down
	step_end



DragonShrineClairTwoSlowStepsRightMovement:
	walk_slow_right
	walk_slow_right
	step_end




DragonShrineElderWalkAway1Movement:
	walk_slow_right
	walk_slow_right
	step_end

DragonShrineElderWalkAway2Movement:
	walk_slow_right
	face_down
	step_end



DragonShrineClairWalkOutMovement:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end





DragonShrineElder1Script::
	lock
	faceplayer
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, DragonShrineElder1Script_DontGiveDratiniYet
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_7, DragonShrineElder1Script_ReceivedDratini
	goto_if_unset FLAG_GOT_DRATINI, DragonShrineElder1Script_GiveDratini
	goto_if_set FLAG_BEAT_RIVAL_IN_MT_MOON, DragonShrineElder1Script_BeatRivalInMtMoon
	message DragonShrineClairsGrandfatherText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

DragonShrineElder1Script_DontGiveDratiniYet::
	message DragonShrineComeAgainText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

DragonShrineElder1Script_ReceivedDratini::
	message DragonShrineSymbolicDragonText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

DragonShrineElder1Script_GiveDratini::
	message DragonShrineTakeThisDratiniText
	waitmessage
	waitbuttonpress
	getpartysize
	compare VAR_RESULT, 6
	goto_if_eq DragonShrineElder1Script_PartyFull
	message DragonShrinePlayerReceivedDratiniText
	waitmessage
	playfanfare MUS_CAUGHT
	waitfanfare
	givemon SPECIES_DRATINI, 15, ITEM_NONE
	call Crystal_EventScript_GivePokeResult
	@ TODO: special GiveDratini
	setflag FLAG_GOT_DRATINI
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_7
	message DragonShrineSymbolicDragonText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

DragonShrineElder1Script_BeatRivalInMtMoon::
	message DragonShrineRivalIsInTrainingText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end





DragonShrineElder1Script_PartyFull::
	message DragonShrinePartyFullText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end




DragonShrineElder2Script::
	lock
	faceplayer
	message DragonShrineElder2Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


DragonShrineElder3Script::
	lock
	faceplayer
	message DragonShrineElder3Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


DragonShrine_ObjectEvent::
	lock
	faceplayer
	message DragonShrine_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
