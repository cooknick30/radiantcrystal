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

DragonShrineElderGreetingText:
	.string "Hm… Good to see\n"
	.string "you here.\p"
	.string "No need to explain\n"
	.string "why you came.\p"
	.string "CLAIR sent you\n"
	.string "here, didn't she?\p"
	.string "That girl is a\n"
	.string "handful…\p"
	.string "I am sorry, but I\n"
	.string "must test you.\p"
	.string "Not to worry, you\n"
	.string "are to answer only\l"
	.string "a few questions.\p"
	.string "Ready?$"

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

DragonShrineQuestion1Text:
	.string "What are POKéMON\n"
	.string "to you?$"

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

DragonShrineRightAnswerText:
	.string "Oh, I understand…$"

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

DragonShrineWrongAnswerText1:
	.string "Hah? I didn't\n"
	.string "quite catch that…$"

DragonShrineWrongAnswerText2:
	.string "What was it you\n"
	.string "said?$"

DragonShrinePassedTestText:
	.string "Hm… I see…\p"
	.string "You care deeply\n"
	.string "for POKéMON.\p"
	.string "Very commendable.\p"
	.string "That conviction is\n"
	.string "what is important!\p"
	.string "{PLAYER}, don't\n"
	.string "lose that belief.\p"
	.string "It will see you\n"
	.string "through at the\l"
	.string "POKéMON LEAGUE.$"

DragonShrineClairWalkInMovement:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

DragonShrineClairYouPassedText:
	.string "So how did it go?\p"
	.string "I guess there's no\n"
	.string "point in asking.\p"
	.string "You did fail?\p"
	.string "………………………………\p"
	.string "…What? You passed?$"

DragonShrineClairBigStepLeftMovement:
	lock_facing_direction
	walk_fast_left
	step_end

DragonShrineClairThatCantBeText:
	.string "That can't be!$"

DragonShrineClairSlowStepLeftMovement:
	walk_slow_left
	unlock_facing_direction
	step_end

DragonShrineClairYoureLyingText:
	.string "You're lying!\p"
	.string "Even I haven't\n"
	.string "been approved!$"

DragonShrineElderWalkToClairMovement:
	walk_slow_left
	walk_slow_left
	walk_slow_left
	face_down
	step_end

DragonShrineMustIInformLanceText:
	.string "CLAIR!\p"
	.string "This child is\n"
	.string "impeccable, in\l"
	.string "skill and spirit!\p"
	.string "Admit defeat and\n"
	.string "confer the RISING-\l"
	.string "BADGE!\p"
	.string "…Or must I inform\n"
	.string "LANCE of this?$"

DragonShrineIUnderstandText:
	.string "I-I understand…$"

DragonShrineClairTwoSlowStepsRightMovement:
	walk_slow_right
	walk_slow_right
	step_end

DragonShrineHereRisingBadgeText:
	.string "Here, this is the\n"
	.string "RISINGBADGE…\p"
	.string "Hurry up! Take it!$"

DragonShrinePlayerReceivedRisingBadgeText:
	.string "{PLAYER} received\n"
	.string "RISINGBADGE.$"

DragonShrineRisingBadgeExplanationText:
	.string "RISINGBADGE will\n"
	.string "enable your\p"
	.string "POKéMON to use the\n"
	.string "move for climbing\l"
	.string "waterfalls.\p"
	.string "Also, all POKéMON\n"
	.string "will recognize you\p"
	.string "as a trainer and\n"
	.string "obey your every\p"
	.string "command without\n"
	.string "question.$"

DragonShrineElderWalkAway1Movement:
	walk_slow_right
	walk_slow_right
	step_end

DragonShrineElderWalkAway2Movement:
	walk_slow_right
	face_down
	step_end

DragonShrineElderScoldsClairText:
	.string "CLAIR…\p"
	.string "Reflect upon what\n"
	.string "it is that you\p"
	.string "lack and this\n"
	.string "child has.$"

DragonShrineSpeechlessText:
	.string "………………………………$"

DragonShrineClairWalkOutMovement:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

DragonShrineQuestion5Text:
	.string "Strong POKéMON.\n"
	.string "Weak POKéMON.\p"
	.string "Which is more\n"
	.string "important?$"

DragonShrineQuestion4Text:
	.string "What is most\n"
	.string "important for\l"
	.string "raising POKéMON?$"

DragonShrineQuestion3Text:
	.string "What kind of\n"
	.string "trainer do you\l"
	.string "wish to battle?$"

DragonShrineQuestion2Text:
	.string "What helps you to\n"
	.string "win battles?$"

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

DragonShrineClairsGrandfatherText:
	.string "CLAIR appears to\n"
	.string "have learned an\p"
	.string "invaluable lesson\n"
	.string "from you.\p"
	.string "I thank you as her\n"
	.string "grandfather.$"

DragonShrineComeAgainText:
	.string "Come again, if you\n"
	.string "so desire.$"

DragonShrineSymbolicDragonText:
	.string "Dragon POKéMON are\n"
	.string "symbolic of our\l"
	.string "clan.\p"
	.string "You have shown\n"
	.string "that you can be\p"
	.string "entrusted with\n"
	.string "one.$"

DragonShrineTakeThisDratiniText:
	.string "Hm… Good to see\n"
	.string "you here.\p"
	.string "Your arrival is\n"
	.string "most fortunate.\p"
	.string "I have something\n"
	.string "for you.\p"
	.string "Take this DRATINI\n"
	.string "as proof that I\p"
	.string "have recognized\n"
	.string "your worth.$"

DragonShrineElder1Script_PartyFull::
	message DragonShrinePartyFullText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

DragonShrinePlayerReceivedDratiniText:
	.string "{PLAYER} received\n"
	.string "DRATINI!$"

DragonShrineRivalIsInTrainingText:
	.string "A boy close to\n"
	.string "your age is in\l"
	.string "training here.\p"
	.string "He is much like\n"
	.string "CLAIR when she was\p"
	.string "younger. It is a\n"
	.string "little worrisome…$"

DragonShrinePartyFullText:
	.string "Hm? Your POKéMON\n"
	.string "party is full.$"

DragonShrineElder2Script::
	lock
	faceplayer
	message DragonShrineElder2Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

DragonShrineElder2Text:
	.string "It's been quite\n"
	.string "some time since a\p"
	.string "trainer has gained\n"
	.string "our MASTER's rare\l"
	.string "approval.\p"
	.string "In fact, not since\n"
	.string "Master LANCE.$"

DragonShrineElder3Script::
	lock
	faceplayer
	message DragonShrineElder3Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

DragonShrineElder3Text:
	.string "You know young\n"
	.string "Master LANCE?\p"
	.string "He looks so much\n"
	.string "like our MASTER\l"
	.string "did in his youth.\p"
	.string "It's in their\n"
	.string "blood.$"

DragonShrine_ObjectEvent::
	lock
	faceplayer
	message DragonShrine_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

DragonShrine_ObjectEventText:
	.string "Object event$"
