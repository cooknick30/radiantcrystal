CeruleanGym_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CeruleanGym_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

CeruleanGym_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_CERULEAN_GYM, SCENE_CERULEANGYM_GRUNT_RUNS_OUT, CeruleanGymGruntRunsOutScene
	.2byte 0


CeruleanGymGruntRunsOutScene::
	lockall
	goto CeruleanGymGruntRunsOutScript

CeruleanGymGruntRunsOutScript::
	applymovement 1, CeruleanGymGruntRunsDownMovement
	waitmovement 0
	playse SE_SELECT
	applymovement 1, CeruleanGymGruntRunsIntoYouMovement
	waitmovement 0
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	message CeruleanGymGruntIntroText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 1, Crystal_Movement_EmoteShock
	waitmovement 0
	applymovement 1, CeruleanGymGruntBacksAwayMovement
	waitmovement 0
	message CeruleanGymGruntBigMistakeText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 1, CeruleanGymGruntMovesCloseMovement
	waitmovement 0
	message CeruleanGymGruntByeText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 1, CeruleanGymGruntRunsOutMovement
	waitmovement 0
	playse SE_EXIT
	removeobject 1
	setflag FLAG_MET_ROCKET_GRUNT_AT_CERULEAN_GYM
	clearflag FLAG_ROUTE_24_ROCKET
	clearflag FLAG_ROUTE_25_MISTY_BOYFRIEND
	setvar VAR_SCENE_CERULEAN_GYM, SCENE_CERULEANGYM_NOOP
	setvar VAR_SCENE_ROUTE_25, SCENE_ROUTE25_MISTYS_DATE
	setvar VAR_SCENE_POWER_PLANT, SCENE_POWERPLANT_NOOP
	waitse
	fadedefaultbgm
	delay 30
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	delay 30
	releaseall
	end

CeruleanGymGruntRunsDownMovement:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

CeruleanGymGruntRunsIntoYouMovement:
	lock_facing_direction
	@ set_sliding: no walking animation in Crystal; Emerald walks normally
	jump_2_up
	@ remove_sliding: no walking animation in Crystal; Emerald walks normally
	unlock_facing_direction
	delay_8
	delay_8
	walk_down
	walk_down
	step_end


CeruleanGymGruntBacksAwayMovement:
	lock_facing_direction
	walk_slow_up
	unlock_facing_direction
	step_end


CeruleanGymGruntMovesCloseMovement:
	walk_fast_down
	step_end


CeruleanGymGruntRunsOutMovement:
	walk_fast_right
	walk_fast_down
	step_end

CeruleanGym_ObjectEvent::
	lock
	faceplayer
	message CeruleanGym_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


CeruleanGymMistyScript::
	lock
	faceplayer
	goto_if_set FLAG_ENGINE_CASCADEBADGE, CeruleanGymMistyScript_FightDone
	message CeruleanGym_MistyIntroText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_MISTY, CeruleanGym_MistyWinLossText
	setflag FLAG_BEAT_MISTY
	settrainerflag TRAINER_SWIMMER_F_DIANA
	settrainerflag TRAINER_SWIMMER_F_BRIANA
	settrainerflag TRAINER_SWIMMER_M_PARKER
	message CeruleanGym_ReceivedCascadeBadgeText
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	setflag FLAG_ENGINE_CASCADEBADGE
	goto CeruleanGymMistyScript_FightDone

CeruleanGymMistyScript_FightDone::
	message CeruleanGym_MistyFightDoneText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end





CeruleanGym_TrainerSwimmerfDiana::
	trainerbattle_single TRAINER_SWIMMER_F_DIANA, CeruleanGym_SwimmerfDianaSeenText, CeruleanGym_SwimmerfDianaBeatenText
	goto CeruleanGym_TrainerSwimmerfDiana_Script



CeruleanGym_TrainerSwimmerfDiana_Script::
	message CeruleanGym_SwimmerfDianaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


CeruleanGym_TrainerSwimmerfBriana::
	trainerbattle_single TRAINER_SWIMMER_F_BRIANA, CeruleanGym_SwimmerfBrianaSeenText, CeruleanGym_SwimmerfBrianaBeatenText
	goto CeruleanGym_TrainerSwimmerfBriana_Script



CeruleanGym_TrainerSwimmerfBriana_Script::
	message CeruleanGym_SwimmerfBrianaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


CeruleanGym_TrainerSwimmermParker::
	trainerbattle_single TRAINER_SWIMMER_M_PARKER, CeruleanGym_SwimmermParkerSeenText, CeruleanGym_SwimmermParkerBeatenText
	goto CeruleanGym_TrainerSwimmermParker_Script



CeruleanGym_TrainerSwimmermParker_Script::
	message CeruleanGym_SwimmermParkerAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


CeruleanGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_MISTY, CeruleanGymGuideScript_CeruleanGymGuideWinScript
	message CeruleanGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeruleanGymGuideScript_CeruleanGymGuideWinScript::
	message CeruleanGymGuideWinText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



CeruleanGymStatue1::
	lockall
	goto_if_unset FLAG_TRAINERS_IN_CERULEAN_GYM, CeruleanGymStatue
	message CeruleanGymNote1Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeruleanGymStatue::
	goto_if_set FLAG_ENGINE_CASCADEBADGE, CeruleanGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script


CeruleanGym_TrainerName_MISTY1:
	.string "MISTY$"

CeruleanGymStatue_Beaten::
	bufferstring 1, CeruleanGym_TrainerName_MISTY1
	goto Crystal_Std_GymStatue2Script

CeruleanGymStatue2::
	lockall
	goto_if_unset FLAG_TRAINERS_IN_CERULEAN_GYM, CeruleanGymStatue
	message CeruleanGymNote2Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
