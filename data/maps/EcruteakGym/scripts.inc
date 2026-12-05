EcruteakGym_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EcruteakGym_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

EcruteakGym_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_ECRUTEAK_GYM, SCENE_ECRUTEAKGYM_FORCED_TO_LEAVE, EcruteakGymForcedToLeaveScene
	.2byte 0


EcruteakGymForcedToLeaveScene::
	lockall
	goto EcruteakGymClosed

EcruteakGymClosed::
	applymovement OBJ_EVENT_ID_PLAYER, EcruteakGymPlayerStepUpMovement
	waitmovement 0
	applymovement 7, EcruteakGymGrampsSlowStepDownMovement
	waitmovement 0
	message EcruteakGymClosedText
	waitmessage
	waitbuttonpress
	closemessage
	@ TODO: follow PLAYER, ECRUTEAKGYM_GRAMPS (no follow in this engine yet)
	applymovement OBJ_EVENT_ID_PLAYER, EcruteakGymPlayerSlowStepDownMovement
	waitmovement 0
	@ TODO: stopfollow (no follow in this engine yet)
	fadescreen FADE_TO_WHITE
	playse SE_DOOR
	waitse
	warp MAP_ECRUTEAK_CITY, 255, 6, 27
	waitstate
	releaseall
	end

EcruteakGymPlayerStepUpMovement:
	walk_up
	step_end

EcruteakGymGrampsSlowStepDownMovement:
	walk_slow_down
	step_end

EcruteakGymClosedText:
	.string "MORTY, the GYM\n"
	.string "LEADER, is absent.\p"
	.string "Sorry, but you'll\n"
	.string "have to leave.\p"
	.string "Hohohoho.$"

EcruteakGymPlayerSlowStepDownMovement:
	lock_facing_direction
	walk_slow_down
	unlock_facing_direction
	step_end

EcruteakGymMortyScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_MORTY, EcruteakGymMortyScript_FightDone
	message EcruteakGym_MortyIntroText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_MORTY, EcruteakGym_MortyWinLossText
	setflag FLAG_BEAT_MORTY
	message EcruteakGym_Text_ReceivedFogBadge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	setflag FLAG_BADGE04_GET
	specialvar VAR_RESULT, Crystal_CountBadges
	call EcruteakGymActivateRockets_Call
	setvar VAR_SCENE_ECRUTEAK_TIN_TOWER_ENTRANCE, SCENE_ECRUTEAKTINTOWERENTRANCE_NOOP
	setflag FLAG_RANG_CLEAR_BELL_1
	setflag FLAG_RANG_CLEAR_BELL_2
	goto EcruteakGymMortyScript_FightDone

EcruteakGymMortyScript_FightDone::
	goto_if_set FLAG_GOT_TM30_SHADOW_BALL, EcruteakGymMortyScript_GotShadowBall
	settrainerflag TRAINER_SAGE_JEFFREY
	settrainerflag TRAINER_SAGE_PING
	settrainerflag TRAINER_MEDIUM_MARTHA
	settrainerflag TRAINER_MEDIUM_GRACE
	message EcruteakGym_MortyText_FogBadgeSpeech
	waitmessage
	waitbuttonpress
	giveitem ITEM_TM30_SHADOW_BALL, 1
	compare VAR_RESULT, FALSE
	goto_if_eq EcruteakGymMortyScript_NoRoomForShadowBall
	setflag FLAG_GOT_TM30_SHADOW_BALL
	message EcruteakGym_MortyText_ShadowBallSpeech
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

EcruteakGym_MortyIntroText:
	.string "Good of you to\n"
	.string "have come.\p"
	.string "Here in ECRUTEAK,\n"
	.string "POKéMON have been\l"
	.string "revered.\p"
	.string "It's said that a\n"
	.string "rainbow-colored\p"
	.string "POKéMON will come\n"
	.string "down to appear\p"
	.string "before a truly\n"
	.string "powerful trainer.\p"
	.string "I believed that\n"
	.string "tale, so I have\p"
	.string "secretly trained\n"
	.string "here all my life.\p"
	.string "As a result, I can\n"
	.string "now see what\l"
	.string "others cannot.\p"
	.string "Just a bit more…\p"
	.string "With a little\n"
	.string "more, I could see\p"
	.string "a future in which\n"
	.string "I meet the POKéMON\l"
	.string "of rainbow colors.\p"
	.string "You're going to\n"
	.string "help me reach that\l"
	.string "level!$"

EcruteakGym_MortyWinLossText:
	.string "I'm not good\n"
	.string "enough yet…\p"
	.string "All right. This\n"
	.string "BADGE is yours.$"

EcruteakGym_Text_ReceivedFogBadge:
	.string "{PLAYER} received\n"
	.string "FOGBADGE.$"

EcruteakGymActivateRockets_Call::
	compare VAR_RESULT, 7
	goto_if_eq EcruteakGymActivateRockets_RadioTowerRockets_Call
	compare VAR_RESULT, 6
	goto_if_eq EcruteakGymActivateRockets_GoldenrodRockets_Call
	return

EcruteakGymMortyScript_GotShadowBall::
	message EcruteakGym_MortyFightDoneText
	waitmessage
	waitbuttonpress
	goto EcruteakGymMortyScript_NoRoomForShadowBall

EcruteakGym_MortyText_FogBadgeSpeech:
	.string "By having FOG-\n"
	.string "BADGE, POKéMON up\p"
	.string "to L50 will obey\n"
	.string "you.\p"
	.string "Also, POKéMON that\n"
	.string "know SURF will be\p"
	.string "able to use that\n"
	.string "move anytime.\p"
	.string "I want you to have\n"
	.string "this too.$"

EcruteakGymMortyScript_NoRoomForShadowBall::
	closemessage
	releaseall
	end

EcruteakGym_MortyText_ShadowBallSpeech:
	.string "It's SHADOW BALL.\n"
	.string "It causes damage\p"
	.string "and may reduce\n"
	.string "SPCL.DEF.\p"
	.string "Use it if it\n"
	.string "appeals to you.$"

EcruteakGymActivateRockets_RadioTowerRockets_Call::
	goto Crystal_Std_RadioTowerRocketsScript_Call

EcruteakGymActivateRockets_GoldenrodRockets_Call::
	goto Crystal_Std_GoldenrodRocketsScript_Call

EcruteakGym_MortyFightDoneText:
	.string "I see…\p"
	.string "Your journey has\n"
	.string "taken you to far-\l"
	.string "away places.\p"
	.string "And you have wit-\n"
	.string "nessed much more\l"
	.string "than I.\p"
	.string "I envy you for\n"
	.string "that…$"

EcruteakGym_TrainerSageJeffrey::
	trainerbattle_single TRAINER_SAGE_JEFFREY, EcruteakGym_SageJeffreySeenText, EcruteakGym_SageJeffreyBeatenText
	goto EcruteakGym_TrainerSageJeffrey_Script

EcruteakGym_SageJeffreySeenText:
	.string "I spent the spring\n"
	.string "with my POKéMON.\p"
	.string "Then summer, fall\n"
	.string "and winter…\p"
	.string "Then spring came\n"
	.string "again. We have\p"
	.string "lived together\n"
	.string "for a long time.$"

EcruteakGym_SageJeffreyBeatenText:
	.string "Wins and losses, I\n"
	.string "experienced both.$"

EcruteakGym_TrainerSageJeffrey_Script::
	message EcruteakGym_SageJeffreyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

EcruteakGym_SageJeffreyAfterBattleText:
	.string "Where did POKéMON\n"
	.string "come from?$"

EcruteakGym_TrainerSagePing::
	trainerbattle_single TRAINER_SAGE_PING, EcruteakGym_SagePingSeenText, EcruteakGym_SagePingBeatenText
	goto EcruteakGym_TrainerSagePing_Script

EcruteakGym_SagePingSeenText:
	.string "Can you inflict\n"
	.string "any damage on our\l"
	.string "POKéMON?$"

EcruteakGym_SagePingBeatenText:
	.string "Ah! Well done!$"

EcruteakGym_TrainerSagePing_Script::
	message EcruteakGym_SagePingAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

EcruteakGym_SagePingAfterBattleText:
	.string "We use only ghost-\n"
	.string "type POKéMON.\p"
	.string "No normal-type\n"
	.string "attack can harm\l"
	.string "them!$"

EcruteakGym_TrainerMediumMartha::
	trainerbattle_single TRAINER_MEDIUM_MARTHA, EcruteakGym_MediumMarthaSeenText, EcruteakGym_MediumMarthaBeatenText
	goto EcruteakGym_TrainerMediumMartha_Script

EcruteakGym_MediumMarthaSeenText:
	.string "I shall win!$"

EcruteakGym_MediumMarthaBeatenText:
	.string "I, I, I lost!$"

EcruteakGym_TrainerMediumMartha_Script::
	message EcruteakGym_MediumMarthaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

EcruteakGym_MediumMarthaAfterBattleText:
	.string "The one who wants\n"
	.string "to win most--will!$"

EcruteakGym_TrainerMediumGrace::
	trainerbattle_single TRAINER_MEDIUM_GRACE, EcruteakGym_MediumGraceSeenText, EcruteakGym_MediumGraceBeatenText
	goto EcruteakGym_TrainerMediumGrace_Script

EcruteakGym_MediumGraceSeenText:
	.string "Stumped by our in-\n"
	.string "visible floor?\p"
	.string "Defeat me if you\n"
	.string "want a hint!$"

EcruteakGym_MediumGraceBeatenText:
	.string "Wha-what?$"

EcruteakGym_TrainerMediumGrace_Script::
	message EcruteakGym_MediumGraceAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

EcruteakGym_MediumGraceAfterBattleText:
	.string "Fine. I shall tell\n"
	.string "you the secret of\p"
	.string "the invisible\n"
	.string "floor.\p"
	.string "The path is right\n"
	.string "before our eyes!$"

EcruteakGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_MORTY, EcruteakGymGuideScript_EcruteakGymGuideWinScript
	message EcruteakGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

EcruteakGymGuideScript_EcruteakGymGuideWinScript::
	message EcruteakGymGuideWinText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

EcruteakGymGuideText:
	.string "The trainers here\n"
	.string "have secret mo-\l"
	.string "tives.\p"
	.string "If you win, they\n"
	.string "may tell you some\p"
	.string "deep secrets about\n"
	.string "ECRUTEAK.$"

EcruteakGymGuideWinText:
	.string "Whew, {PLAYER}.\n"
	.string "You did great!\p"
	.string "I was cowering in\n"
	.string "the corner out of\l"
	.string "pure terror!$"

EcruteakGym_ObjectEvent::
	lock
	faceplayer
	message EcruteakGym_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

EcruteakGym_ObjectEventText:
	.string "Object event$"

EcruteakGymStatue::
	lockall
	goto_if_set FLAG_BADGE04_GET, EcruteakGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

EcruteakGym_TrainerName_MORTY1:
	.string "MORTY$"

EcruteakGymStatue_Beaten::
	bufferstring 1, EcruteakGym_TrainerName_MORTY1
	goto Crystal_Std_GymStatue2Script
