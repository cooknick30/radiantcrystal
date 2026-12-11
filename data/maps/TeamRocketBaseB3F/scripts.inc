TeamRocketBaseB3F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, TeamRocketBaseB3FCheckGiovanniDoorCallback_Callback
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TeamRocketBaseB3F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

TeamRocketBaseB3F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_TEAM_ROCKET_BASE_B3F, SCENE_TEAMROCKETBASEB3F_LANCE_GETS_PASSWORD, TeamRocketBaseB3FLanceGetsPasswordScene
	.2byte 0


TeamRocketBaseB3FRocketScript::
	msgbox TeamRocketBaseB3F_Text_TeamRocketBaseB3FRocketText, MSGBOX_NPC
	return


TeamRocketBaseB3FProtein::
	finditem ITEM_PROTEIN
	return


TeamRocketBaseB3FXSpecial::
	finditem ITEM_X_SPECIAL
	return


TeamRocketBaseB3FFullHeal::
	finditem ITEM_FULL_HEAL
	return


TeamRocketBaseB3FIceHeal::
	finditem ITEM_ICE_HEAL
	return


TeamRocketBaseB3FUltraBall::
	finditem ITEM_ULTRA_BALL
	return


TeamRocketBaseB3FLanceGetsPasswordScene::
	lockall
	goto TeamRocketBaseB3F_LanceGetPasswordScript

TeamRocketBaseB3F_LanceGetPasswordScript::
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	delay 10
	turnobject 3, DIR_EAST
	delay 40
	applymovement 1, TeamRocketBaseB3F_RocketBaseLanceApproachesPlayerMovement
	waitmovement 0
	message TeamRocketBaseB3F_LanceGetPasswordText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 1, TeamRocketBaseB3F_RocketBaseLanceLeavesMovement
	waitmovement 0
	removeobject 1
	setvar VAR_SCENE_TEAM_ROCKET_BASE_B3F, SCENE_TEAMROCKETBASEB3F_RIVAL_ENCOUNTER
	releaseall
	end

TeamRocketBaseB3F_RocketBaseLanceApproachesPlayerMovement:
	walk_right
	step_end


TeamRocketBaseB3F_RocketBaseLanceLeavesMovement:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

TeamRocketBaseB3FCheckGiovanniDoorCallback_Callback::
	goto_if_set FLAG_OPENED_DOOR_TO_GIOVANNIS_OFFICE, TeamRocketBaseB3FCheckGiovanniDoorCallback_OpenSesame_Callback
	end

TeamRocketBaseB3FCheckGiovanniDoorCallback_OpenSesame_Callback::
	setmetatile 10, 8, 642, FALSE
	setmetatile 11, 8, 642, FALSE
	setmetatile 10, 9, 642, FALSE
	setmetatile 11, 9, 642, FALSE
	end

TeamRocketBaseB3F_ObjectEvent::
	lock
	faceplayer
	message TeamRocketBaseB3F_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


TeamRocketBaseB3F_RocketBaseMurkrow::
	lock
	message TeamRocketBaseB3F_RocketBaseMurkrowText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_LEARNED_HAIL_GIOVANNI
	releaseall
	end


TeamRocketBaseB3F_SlowpokeTailGrunt::
	trainerbattle_single TRAINER_GRUNT_F_5, TeamRocketBaseB3F_GruntF5SeenText, TeamRocketBaseB3F_GruntF5BeatenText
	goto TeamRocketBaseB3F_GruntF5Script



TeamRocketBaseB3F_GruntF5Script::
	message TeamRocketBaseB3F_GruntF5AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_LEARNED_SLOWPOKETAIL
	releaseall
	end


TeamRocketBaseB3F_RaticateTailGrunt::
	trainerbattle_single TRAINER_GRUNT_M_28, TeamRocketBaseB3F_GruntM28SeenText, TeamRocketBaseB3F_GruntM28BeatenText
	goto TeamRocketBaseB3F_GruntM28Script



TeamRocketBaseB3F_GruntM28Script::
	message TeamRocketBaseB3F_GruntM28AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_LEARNED_RATICATE_TAIL
	releaseall
	end


TeamRocketBaseB3F_TrainerScientistRoss::
	trainerbattle_single TRAINER_SCIENTIST_ROSS, TeamRocketBaseB3F_ScientistRossSeenText, TeamRocketBaseB3F_ScientistRossBeatenText
	goto TeamRocketBaseB3F_TrainerScientistRoss_Script



TeamRocketBaseB3F_TrainerScientistRoss_Script::
	message TeamRocketBaseB3F_ScientistRossAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


TeamRocketBaseB3F_TrainerScientistMitch::
	trainerbattle_single TRAINER_SCIENTIST_MITCH, TeamRocketBaseB3F_ScientistMitchSeenText, TeamRocketBaseB3F_ScientistMitchBeatenText
	goto TeamRocketBaseB3F_TrainerScientistMitch_Script



TeamRocketBaseB3F_TrainerScientistMitch_Script::
	message TeamRocketBaseB3F_ScientistMitchAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


TeamRocketBaseB3F_RocketBaseBossLeft::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB3F_RocketBasePlayerApproachesBossLeftMovement
	waitmovement 0
	goto TeamRocketBaseB3F_RocketBaseBoss

TeamRocketBaseB3F_RocketBasePlayerApproachesBossLeftMovement:
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	face_up
	step_end

TeamRocketBaseB3F_RocketBaseBoss::
	delay 60
	applymovement 2, Crystal_Movement_EmoteShock
	waitmovement 0
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	turnobject 2, DIR_SOUTH
	message TeamRocketBaseB3F_ExecutiveM4BeforeText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 2, TeamRocketBaseB3F_RocketBaseBossApproachesPlayerMovement
	waitmovement 0
	setvar VAR_LAST_TALKED, 2
	trainerbattle_no_intro TRAINER_EXECUTIVE_M_4, TeamRocketBaseB3F_ExecutiveM4BeatenText
	setflag FLAG_BEAT_ROCKET_EXECUTIVEM_4
	message TeamRocketBaseB3F_ExecutiveM4AfterText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 2, TeamRocketBaseB3F_RocketBaseBossHitsTableMovement
	waitmovement 0
	playse SE_SELECT
	applymovement 2, TeamRocketBaseB3F_RocketBaseBossLeavesMovement
	waitmovement 0
	removeobject 2
	setvar VAR_SCENE_TEAM_ROCKET_BASE_B3F, SCENE_TEAMROCKETBASEB3F_NOOP
	releaseall
	end


TeamRocketBaseB3F_RocketBaseBossApproachesPlayerMovement:
	walk_down
	step_end



TeamRocketBaseB3F_RocketBaseBossHitsTableMovement:
	walk_fast_right
	walk_fast_right
	step_end

TeamRocketBaseB3F_RocketBaseBossLeavesMovement:
	lock_facing_direction
	jump_2_left
	unlock_facing_direction
	delay_8
	delay_8
	walk_slow_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	step_end

TeamRocketBaseB3F_RocketBaseBossRight::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB3F_RocketBasePlayerApproachesBossRightMovement
	waitmovement 0
	goto TeamRocketBaseB3F_RocketBaseBoss

TeamRocketBaseB3F_RocketBasePlayerApproachesBossRightMovement:
	walk_up
	walk_up
	walk_left
	walk_up
	walk_left
	walk_left
	face_up
	step_end

TeamRocketBaseB3F_RocketBaseRival::
	lockall
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	fadeoutbgm 0
	clearflag FLAG_RIVAL_TEAM_ROCKET_BASE
	addobject 9
	applymovement 9, TeamRocketBaseB3F_RocketBaseRivalEnterMovement
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	playbgm MUS_ENCOUNTER_RIVAL, FALSE
	message TeamRocketBaseB3F_RocketBaseRivalText
	waitmessage
	waitbuttonpress
	closemessage
	playse SE_SELECT
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB3F_RocketBaseRivalShovesPlayerMovement
	waitmovement 0
	applymovement 9, TeamRocketBaseB3F_RocketBaseRivalLeavesMovement
	waitmovement 0
	removeobject 9
	setvar VAR_SCENE_TEAM_ROCKET_BASE_B3F, SCENE_TEAMROCKETBASEB3F_ROCKET_BOSS
	fadedefaultbgm
	releaseall
	end

TeamRocketBaseB3F_RocketBaseRivalEnterMovement:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	step_end


TeamRocketBaseB3F_RocketBaseRivalShovesPlayerMovement:
	lock_facing_direction
	walk_fast_right
	unlock_facing_direction
	step_end

TeamRocketBaseB3F_RocketBaseRivalLeavesMovement:
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

TeamRocketBaseB3FLockedDoor::
	lockall
	@ Crystal's BGEVENT_IFNOTSET: the door answers until it has been opened.
	goto_if_unset FLAG_OPENED_DOOR_TO_GIOVANNIS_OFFICE, TeamRocketBaseB3FLockedDoor_Script
	releaseall
	end

TeamRocketBaseB3FLockedDoor_Script::
	goto_if_unset FLAG_LEARNED_SLOWPOKETAIL, TeamRocketBaseB3FLockedDoor_NeedsPassword
	goto_if_unset FLAG_LEARNED_RATICATE_TAIL, TeamRocketBaseB3FLockedDoor_NeedsPassword
	goto TeamRocketBaseB3FLockedDoor_OpenSesame

TeamRocketBaseB3FLockedDoor_NeedsPassword::
	message TeamRocketBaseB3FLockedDoorNeedsPasswordText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

TeamRocketBaseB3FLockedDoor_OpenSesame::
	message TeamRocketBaseB3FLockedDoorOpenSesameText
	waitmessage
	waitbuttonpress
	playse SE_DOOR
	setmetatile 10, 8, 642, FALSE
	setmetatile 11, 8, 642, FALSE
	setmetatile 10, 9, 642, FALSE
	setmetatile 11, 9, 642, FALSE
	special DrawWholeMapView
	closemessage
	setflag FLAG_OPENED_DOOR_TO_GIOVANNIS_OFFICE
	waitse
	releaseall
	end



TeamRocketBaseB3FOathScript::
	lockall
	goto Crystal_Std_TeamRocketOathScript
