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


EcruteakGymMortyScript_NoRoomForShadowBall::
	closemessage
	releaseall
	end


EcruteakGymActivateRockets_RadioTowerRockets_Call::
	goto Crystal_Std_RadioTowerRocketsScript_Call

EcruteakGymActivateRockets_GoldenrodRockets_Call::
	goto Crystal_Std_GoldenrodRocketsScript_Call


EcruteakGym_TrainerSageJeffrey::
	trainerbattle_single TRAINER_SAGE_JEFFREY, EcruteakGym_SageJeffreySeenText, EcruteakGym_SageJeffreyBeatenText
	goto EcruteakGym_TrainerSageJeffrey_Script



EcruteakGym_TrainerSageJeffrey_Script::
	message EcruteakGym_SageJeffreyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


EcruteakGym_TrainerSagePing::
	trainerbattle_single TRAINER_SAGE_PING, EcruteakGym_SagePingSeenText, EcruteakGym_SagePingBeatenText
	goto EcruteakGym_TrainerSagePing_Script



EcruteakGym_TrainerSagePing_Script::
	message EcruteakGym_SagePingAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


EcruteakGym_TrainerMediumMartha::
	trainerbattle_single TRAINER_MEDIUM_MARTHA, EcruteakGym_MediumMarthaSeenText, EcruteakGym_MediumMarthaBeatenText
	goto EcruteakGym_TrainerMediumMartha_Script



EcruteakGym_TrainerMediumMartha_Script::
	message EcruteakGym_MediumMarthaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


EcruteakGym_TrainerMediumGrace::
	trainerbattle_single TRAINER_MEDIUM_GRACE, EcruteakGym_MediumGraceSeenText, EcruteakGym_MediumGraceBeatenText
	goto EcruteakGym_TrainerMediumGrace_Script



EcruteakGym_TrainerMediumGrace_Script::
	message EcruteakGym_MediumGraceAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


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



EcruteakGym_ObjectEvent::
	lock
	faceplayer
	message EcruteakGym_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


EcruteakGymStatue::
	lockall
	goto_if_set FLAG_BADGE04_GET, EcruteakGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

EcruteakGym_TrainerName_MORTY1:
	.string "MORTY$"

EcruteakGymStatue_Beaten::
	bufferstring 1, EcruteakGym_TrainerName_MORTY1
	goto Crystal_Std_GymStatue2Script
