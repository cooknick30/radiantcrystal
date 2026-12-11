TeamRocketBaseB2F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, TeamRocketBaseB2FTransmitterDoorCallback_Callback
	.byte 0


TeamRocketBaseB2FTMThief::
	finditem ITEM_TM46_THIEF
	return


TeamRocketBaseB2FTransmitterDoorCallback_Callback::
	goto_if_set FLAG_OPENED_DOOR_TO_ROCKET_HIDEOUT_TRANSMITTER, TeamRocketBaseB2FTransmitterDoorCallback_OpenDoor_Callback
	end

TeamRocketBaseB2FTransmitterDoorCallback_OpenDoor_Callback::
	setmetatile 14, 12, 642, FALSE
	setmetatile 15, 12, 642, FALSE
	setmetatile 14, 13, 642, FALSE
	setmetatile 15, 13, 642, FALSE
	end

TeamRocketBaseB2F_ObjectEvent::
	lock
	faceplayer
	message TeamRocketBaseB2F_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


TeamRocketBaseB2F_RocketElectrode1::
	lock
	playmoncry SPECIES_ELECTRODE, 0
	setwildbattle SPECIES_ELECTRODE, 23, ITEM_NONE
	dowildbattle
	special Crystal_GetBattleResult
	compare VAR_RESULT, FALSE
	goto_if_ne TeamRocketBaseB2FReloadMap
	removeobject 5
	removeobject 8
	goto_if_unset FLAG_TEAM_ROCKET_BASE_B2F_ELECTRODE_1, TeamRocketBaseB2FReloadMap
	goto_if_unset FLAG_TEAM_ROCKET_BASE_B2F_ELECTRODE_2, TeamRocketBaseB2FReloadMap
	goto_if_unset FLAG_TEAM_ROCKET_BASE_B2F_ELECTRODE_3, TeamRocketBaseB2FReloadMap
	fadedefaultbgm
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB2F_RocketBasePlayerLeavesElectrodesMovement1
	waitmovement 0
	goto TeamRocketBaseB2F_RocketBaseElectrodeScript

TeamRocketBaseB2FReloadMap::
	releaseall
	end

TeamRocketBaseB2F_RocketBasePlayerLeavesElectrodesMovement1:
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

TeamRocketBaseB2F_RocketBaseElectrodeScript::
	setobjectxyperm 3, 18, 6
	clearflag FLAG_TEAM_ROCKET_BASE_B2F_LANCE
	addobject 3
	applymovement 3, TeamRocketBaseB2F_RocketBaseLanceLeavesElectrodesMovement
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	message TeamRocketBaseB2F_RocketBaseLanceElectrodeDoneText
	waitmessage
	waitbuttonpress
	giveitem ITEM_HM06_WHIRLPOOL, 1
	setflag FLAG_GOT_HM06_WHIRLPOOL
	message TeamRocketBaseB2F_RocketBaseLanceWhirlpoolText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 3, DIR_SOUTH
	message TeamRocketBaseB2F_RocketBaseLanceMonMasterText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	applymovement 3, TeamRocketBaseB2F_RocketBaseLanceLeavesBaseMovement
	waitmovement 0
	removeobject 3
	setflag FLAG_CLEARED_ROCKET_HIDEOUT
	clearflag FLAG_ENGINE_ROCKET_SIGNAL_ON_CH20
	setflag FLAG_ROUTE_43_GATE_ROCKETS
	setflag FLAG_MAHOGANY_TOWN_POKEFAN_M_BLOCKS_GYM
	setvar VAR_SCENE_TEAM_ROCKET_BASE_B2F, SCENE_TEAMROCKETBASEB2F_NOOP
	clearflag FLAG_LAKE_OF_RAGE_CIVILIANS
	setflag FLAG_TURNED_OFF_SECURITY_CAMERAS
	setflag FLAG_SECURITY_CAMERA_1
	setflag FLAG_SECURITY_CAMERA_2
	setflag FLAG_SECURITY_CAMERA_3
	setflag FLAG_SECURITY_CAMERA_4
	setflag FLAG_SECURITY_CAMERA_5
	releaseall
	end

TeamRocketBaseB2F_RocketBaseLanceLeavesElectrodesMovement:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	step_end




TeamRocketBaseB2F_RocketBaseLanceLeavesBaseMovement:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

TeamRocketBaseB2F_RocketElectrode2::
	lock
	playmoncry SPECIES_ELECTRODE, 0
	setwildbattle SPECIES_ELECTRODE, 23, ITEM_NONE
	dowildbattle
	special Crystal_GetBattleResult
	compare VAR_RESULT, FALSE
	goto_if_ne TeamRocketBaseB2FReloadMap
	removeobject 6
	removeobject 9
	goto_if_unset FLAG_TEAM_ROCKET_BASE_B2F_ELECTRODE_1, TeamRocketBaseB2FReloadMap
	goto_if_unset FLAG_TEAM_ROCKET_BASE_B2F_ELECTRODE_2, TeamRocketBaseB2FReloadMap
	goto_if_unset FLAG_TEAM_ROCKET_BASE_B2F_ELECTRODE_3, TeamRocketBaseB2FReloadMap
	fadedefaultbgm
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB2F_RocketBasePlayerLeavesElectrodesMovement2
	waitmovement 0
	goto TeamRocketBaseB2F_RocketBaseElectrodeScript

TeamRocketBaseB2F_RocketBasePlayerLeavesElectrodesMovement2:
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

TeamRocketBaseB2F_RocketElectrode3::
	lock
	playmoncry SPECIES_ELECTRODE, 0
	setwildbattle SPECIES_ELECTRODE, 23, ITEM_NONE
	dowildbattle
	special Crystal_GetBattleResult
	compare VAR_RESULT, FALSE
	goto_if_ne TeamRocketBaseB2FReloadMap
	removeobject 7
	removeobject 10
	goto_if_unset FLAG_TEAM_ROCKET_BASE_B2F_ELECTRODE_1, TeamRocketBaseB2FReloadMap
	goto_if_unset FLAG_TEAM_ROCKET_BASE_B2F_ELECTRODE_2, TeamRocketBaseB2FReloadMap
	goto_if_unset FLAG_TEAM_ROCKET_BASE_B2F_ELECTRODE_3, TeamRocketBaseB2FReloadMap
	fadedefaultbgm
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB2F_RocketBasePlayerLeavesElectrodesMovement3
	waitmovement 0
	goto TeamRocketBaseB2F_RocketBaseElectrodeScript

TeamRocketBaseB2F_RocketBasePlayerLeavesElectrodesMovement3:
	walk_right
	walk_right
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

TeamRocketBaseB2F_TrainerGruntM17::
	trainerbattle_single TRAINER_GRUNT_M_17, TeamRocketBaseB2F_GruntM17SeenText, TeamRocketBaseB2F_GruntM17BeatenText
	goto TeamRocketBaseB2F_TrainerGruntM17_Script



TeamRocketBaseB2F_TrainerGruntM17_Script::
	message TeamRocketBaseB2F_GruntM17AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


TeamRocketBaseB2F_TrainerGruntM18::
	trainerbattle_single TRAINER_GRUNT_M_18, TeamRocketBaseB2F_GruntM18SeenText, TeamRocketBaseB2F_GruntM18BeatenText
	goto TeamRocketBaseB2F_TrainerGruntM18_Script



TeamRocketBaseB2F_TrainerGruntM18_Script::
	message TeamRocketBaseB2F_GruntM18AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


TeamRocketBaseB2F_TrainerGruntM19::
	trainerbattle_single TRAINER_GRUNT_M_19, TeamRocketBaseB2F_GruntM19SeenText, TeamRocketBaseB2F_GruntM19BeatenText
	goto TeamRocketBaseB2F_TrainerGruntM19_Script



TeamRocketBaseB2F_TrainerGruntM19_Script::
	message TeamRocketBaseB2F_GruntM19AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


TeamRocketBaseB2F_LanceHealsScript1::
	lockall
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	goto TeamRocketBaseB2F_LanceHealsCommon

TeamRocketBaseB2F_LanceHealsCommon::
	message TeamRocketBaseB2F_LanceHealsText1
	waitmessage
	waitbuttonpress
	closemessage
	fadescreen FADE_TO_WHITE
	playse SE_USE_ITEM
	special HealPlayerParty
	fadescreen FADE_FROM_WHITE
	message TeamRocketBaseB2F_LanceHealsText2
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_SCENE_TEAM_ROCKET_BASE_B2F, SCENE_TEAMROCKETBASEB2F_ROCKET_BOSS
	setflag FLAG_LANCE_HEALED_YOU_IN_TEAM_ROCKET_BASE
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 3
	goto_if_eq TeamRocketBaseB2F_LanceHealsCommon_FacingRight
	applymovement 3, TeamRocketBaseB2F_RocketBaseLanceLeavesAfterHealMovement
	waitmovement 0
	removeobject 3
	releaseall
	end



TeamRocketBaseB2F_LanceHealsCommon_FacingRight::
	applymovement 3, TeamRocketBaseB2F_RocketBaseLanceLeavesAfterHealRightMovement
	waitmovement 0
	removeobject 3
	releaseall
	end

TeamRocketBaseB2F_RocketBaseLanceLeavesAfterHealMovement:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

TeamRocketBaseB2F_RocketBaseLanceLeavesAfterHealRightMovement:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

TeamRocketBaseB2F_LanceHealsScript2::
	lockall
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	turnobject 3, DIR_WEST
	goto TeamRocketBaseB2F_LanceHealsCommon

TeamRocketBaseB2F_RocketBaseBossFLeft::
	lockall
	setobjectxyperm 3, 9, 13
	goto TeamRocketBaseB2F_RocketBaseBossFScript

TeamRocketBaseB2F_RocketBaseBossFScript::
	clearflag FLAG_TEAM_ROCKET_BASE_B2F_EXECUTIVE
	addobject 2
	clearflag FLAG_TEAM_ROCKET_BASE_B2F_GRUNT_WITH_EXECUTIVE
	addobject 1
	message TeamRocketBaseB2F_RocketBaseExecutiveFHoldItText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB2F_RocketBasePlayerApproachesBossFMovement
	waitmovement 0
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	applymovement 2, TeamRocketBaseB2F_RocketBaseBossFApproachesPlayerMovement
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	applymovement 1, TeamRocketBaseB2F_RocketBaseGruntApproachesPlayerMovement
	waitmovement 0
	message TeamRocketBaseB2F_RocketBaseBossFThrashText
	waitmessage
	waitbuttonpress
	closemessage
	playmoncry SPECIES_DRAGONITE, 0
	turnobject 2, DIR_WEST
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	clearflag FLAG_TEAM_ROCKET_BASE_B2F_DRAGONITE
	addobject 4
	applymovement 4, TeamRocketBaseB2F_RocketBaseDragoniteAttacksMovement
	waitmovement 0
	applymovement 2, TeamRocketBaseB2F_RocketBaseBossFHitMovement
	waitmovement 0
	applymovement 1, TeamRocketBaseB2F_RocketBaseGruntProtectsBossFMovement
	waitmovement 0
	clearflag FLAG_TEAM_ROCKET_BASE_B2F_LANCE
	addobject 3
	applymovement 3, TeamRocketBaseB2F_RocketBaseLanceApproachesBossFMovement
	waitmovement 0
	message TeamRocketBaseB2F_RocketBaseLanceShareFunText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	applymovement 2, TeamRocketBaseB2F_RocketBaseBossFFacesPlayerMovement
	waitmovement 0
	message TeamRocketBaseB2F_RocketBaseBossDontMeddleText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 1, TeamRocketBaseB2F_RocketBaseGruntBattlesLanceMovement
	waitmovement 0
	applymovement 2, TeamRocketBaseB2F_RocketBaseBossFBattlesPlayerMovement
	waitmovement 0
	setvar VAR_LAST_TALKED, 2
	trainerbattle_no_intro TRAINER_EXECUTIVE_F_2, TeamRocketBaseB2F_RocketBaseBossWinText
	removeobject 4
	setflag FLAG_TEAM_ROCKET_BASE_B2F_EXECUTIVE
	setflag FLAG_TEAM_ROCKET_BASE_B2F_GRUNT_WITH_EXECUTIVE
	setflag FLAG_TEAM_ROCKET_BASE_B2F_LANCE
	setflag FLAG_BEAT_ROCKET_EXECUTIVEF_2
	message TeamRocketBaseB2F_RocketBaseBossRetreatText
	waitmessage
	waitbuttonpress
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject 1
	removeobject 2
	removeobject 11
	removeobject 12
	removeobject 13
	delay 30
	fadescreen FADE_FROM_BLACK
	setvar VAR_SCENE_TEAM_ROCKET_BASE_B2F, SCENE_TEAMROCKETBASEB2F_ELECTRODES
	clearflag FLAG_TEAM_ROCKET_BASE_B2F_LANCE
	turnobject 3, DIR_SOUTH
	message TeamRocketBaseB2F_RocketBaseLancePostBattleText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 3, TeamRocketBaseB2F_RocketBaseLanceChecksPlayerMovement
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	message TeamRocketBaseB2F_RocketBaseLancePowerOffText
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, OBJ_EVENT_ID_PLAYER
	special Crystal_StartFollow
	applymovement 3, TeamRocketBaseB2F_RocketBaseLanceApproachesMachineMovement
	waitmovement 0
	special Crystal_StopFollow
	applymovement 3, TeamRocketBaseB2F_RocketBaseLancePacesMovement
	waitmovement 0
	message TeamRocketBaseB2F_RockerBaseLanceElectrodeFaintText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 3, TeamRocketBaseB2F_RocketBaseLanceApproachesElectrodesMovement
	waitmovement 0
	removeobject 3
	goto TeamRocketBaseB2F_RocketBaseCantLeaveScript


TeamRocketBaseB2F_RocketBasePlayerApproachesBossFMovement:
	walk_down
	walk_down
	walk_down
	face_right
	step_end

TeamRocketBaseB2F_RocketBaseBossFApproachesPlayerMovement:
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	face_down
	step_end

TeamRocketBaseB2F_RocketBaseGruntApproachesPlayerMovement:
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	step_end


TeamRocketBaseB2F_RocketBaseDragoniteAttacksMovement:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

TeamRocketBaseB2F_RocketBaseBossFHitMovement:
	lock_facing_direction
	@ set_sliding: no walking animation in Crystal; Emerald walks normally
	jump_2_right
	@ remove_sliding: no walking animation in Crystal; Emerald walks normally
	unlock_facing_direction
	step_end

TeamRocketBaseB2F_RocketBaseGruntProtectsBossFMovement:
	walk_fast_left
	walk_fast_up
	face_left
	step_end

TeamRocketBaseB2F_RocketBaseLanceApproachesBossFMovement:
	walk_right
	walk_right
	walk_right
	step_end


TeamRocketBaseB2F_RocketBaseBossFFacesPlayerMovement:
	walk_slow_down
	face_left
	step_end


TeamRocketBaseB2F_RocketBaseGruntBattlesLanceMovement:
	walk_fast_left
	step_end

TeamRocketBaseB2F_RocketBaseBossFBattlesPlayerMovement:
	walk_fast_left
	step_end




TeamRocketBaseB2F_RocketBaseLanceChecksPlayerMovement:
	walk_right
	walk_right
	face_down
	step_end


TeamRocketBaseB2F_RocketBaseLanceApproachesMachineMovement:
	walk_up
	walk_up
	walk_up
	step_end

TeamRocketBaseB2F_RocketBaseLancePacesMovement:
	delay_8
	walk_left
	walk_left
	face_up
	delay_8
	walk_right
	walk_right
	walk_right
	walk_right
	face_up
	delay_8
	walk_left
	walk_left
	face_down
	step_end


TeamRocketBaseB2F_RocketBaseLanceApproachesElectrodesMovement:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

TeamRocketBaseB2F_RocketBaseCantLeaveScript::
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB2F_RocketBasePlayerCantLeaveElectrodesMovement
	waitmovement 0
	releaseall
	end

TeamRocketBaseB2F_RocketBasePlayerCantLeaveElectrodesMovement:
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	face_up
	step_end

TeamRocketBaseB2F_RocketBaseBossFRight::
	lockall
	setobjectxyperm 2, 21, 16
	setobjectxyperm 1, 21, 16
	setobjectxyperm 4, 10, 13
	setobjectxyperm 3, 10, 13
	goto TeamRocketBaseB2F_RocketBaseBossFScript

TeamRocketBaseB2F_RocketBaseLancesSideScript::
	lockall
	message TeamRocketBaseB2F_RocketBaseLancesSideText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB2F_RocketBasePlayerCantGoRightMovement
	waitmovement 0
	releaseall
	end


TeamRocketBaseB2F_RocketBasePlayerCantGoRightMovement:
	walk_left
	step_end

TeamRocketBaseB2FLockedDoor::
	lockall
	@ Crystal's BGEVENT_IFNOTSET: the door answers until it has been opened.
	goto_if_unset FLAG_OPENED_DOOR_TO_ROCKET_HIDEOUT_TRANSMITTER, TeamRocketBaseB2FLockedDoor_Script
	releaseall
	end

TeamRocketBaseB2FLockedDoor_Script::
	goto_if_set FLAG_LEARNED_HAIL_GIOVANNI, TeamRocketBaseB2FLockedDoor_KnowsPassword
	message TeamRocketBaseB2F_RocketBaseDoorNoPasswordText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

TeamRocketBaseB2FLockedDoor_KnowsPassword::
	message TeamRocketBaseB2F_RocketBaseDoorKnowPasswordText
	waitmessage
	waitbuttonpress
	playse SE_DOOR
	setmetatile 14, 12, 642, FALSE
	setmetatile 15, 12, 642, FALSE
	setmetatile 14, 13, 642, FALSE
	setmetatile 15, 13, 642, FALSE
	special DrawWholeMapView
	closemessage
	setflag FLAG_OPENED_DOOR_TO_ROCKET_HIDEOUT_TRANSMITTER
	waitse
	releaseall
	end



TeamRocketBaseB2FTransmitterScript::
	lockall
	goto_if_set FLAG_CLEARED_ROCKET_HIDEOUT, TeamRocketBaseB2FTransmitterScript_Deactivated
	message TeamRocketBaseB2F_RocketBaseB2FTransmitterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

TeamRocketBaseB2FTransmitterScript_Deactivated::
	message TeamRocketBaseB2F_RocketBaseB2FDeactivateTransmitterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
