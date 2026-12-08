GoldenrodUndergroundSwitchRoomEntrances_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_Callback
	.byte 0


GoldenrodUndergroundSwitchRoomEntrancesTeacherScript::
	msgbox GoldenrodUndergroundSwitchRoomEntrances_Text_GoldenrodUndergroundSwitchRoomEntrances_TeacherText, MSGBOX_NPC
	return


GoldenrodUndergroundSwitchRoomEntrancesSuperNerdScript::
	msgbox GoldenrodUndergroundSwitchRoomEntrances_Text_GoldenrodUndergroundSwitchRoomEntrances_SuperNerdText, MSGBOX_NPC
	return


GoldenrodUndergroundSwitchRoomEntrancesSmokeBall::
	finditem ITEM_SMOKE_BALL
	return


GoldenrodUndergroundSwitchRoomEntrancesFullHeal::
	finditem ITEM_FULL_HEAL
	return


GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_Callback::
	goto_if_unset FLAG_DOOR_1_OPEN, GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_1_closed_Callback
	setmetatile 16, 6, 647, FALSE
	setmetatile 17, 6, 647, FALSE
	setmetatile 16, 7, 647, FALSE
	setmetatile 17, 7, 647, FALSE
	goto GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_1_closed_Callback

GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_1_closed_Callback::
	goto_if_unset FLAG_DOOR_2_OPEN, GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_2_closed_Callback
	setmetatile 10, 6, 647, FALSE
	setmetatile 11, 6, 647, FALSE
	setmetatile 10, 7, 647, FALSE
	setmetatile 11, 7, 647, FALSE
	goto GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_2_closed_Callback

GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_2_closed_Callback::
	goto_if_unset FLAG_DOOR_3_OPEN, GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_3_closed_Callback
	setmetatile 2, 6, 647, FALSE
	setmetatile 3, 6, 647, FALSE
	setmetatile 2, 7, 647, FALSE
	setmetatile 3, 7, 647, FALSE
	goto GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_3_closed_Callback

GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_3_closed_Callback::
	goto_if_unset FLAG_DOOR_4_OPEN, GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_4_closed_Callback
	setmetatile 2, 10, 647, FALSE
	setmetatile 3, 10, 647, FALSE
	setmetatile 2, 11, 647, FALSE
	setmetatile 3, 11, 647, FALSE
	goto GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_4_closed_Callback

GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_4_closed_Callback::
	goto_if_unset FLAG_DOOR_5_OPEN, GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_5_closed_Callback
	setmetatile 10, 10, 647, FALSE
	setmetatile 11, 10, 647, FALSE
	setmetatile 10, 11, 647, FALSE
	setmetatile 11, 11, 647, FALSE
	goto GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_5_closed_Callback

GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_5_closed_Callback::
	goto_if_unset FLAG_DOOR_6_OPEN, GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_6_closed_Callback
	setmetatile 16, 10, 647, FALSE
	setmetatile 17, 10, 647, FALSE
	setmetatile 16, 11, 647, FALSE
	setmetatile 17, 11, 647, FALSE
	goto GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_6_closed_Callback

GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_6_closed_Callback::
	goto_if_unset FLAG_DOOR_7_OPEN, GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_7_closed_Callback
	setmetatile 12, 6, 655, TRUE
	setmetatile 13, 6, 654, TRUE
	setmetatile 12, 7, 656, TRUE
	setmetatile 13, 7, 656, TRUE
	setmetatile 12, 8, 647, FALSE
	setmetatile 13, 8, 647, FALSE
	setmetatile 12, 9, 647, FALSE
	setmetatile 13, 9, 647, FALSE
	goto GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_7_closed_Callback

GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_7_closed_Callback::
	goto_if_unset FLAG_DOOR_8_OPEN, GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_8_closed_Callback
	setmetatile 6, 6, 655, TRUE
	setmetatile 7, 6, 654, TRUE
	setmetatile 6, 7, 656, TRUE
	setmetatile 7, 7, 656, TRUE
	setmetatile 6, 8, 647, FALSE
	setmetatile 7, 8, 647, FALSE
	setmetatile 6, 9, 647, FALSE
	setmetatile 7, 9, 647, FALSE
	goto GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_8_closed_Callback

GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_8_closed_Callback::
	goto_if_unset FLAG_DOOR_9_OPEN, GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_9_closed_Callback
	setmetatile 12, 10, 655, TRUE
	setmetatile 13, 10, 654, TRUE
	setmetatile 12, 11, 656, TRUE
	setmetatile 13, 11, 656, TRUE
	setmetatile 12, 12, 647, FALSE
	setmetatile 13, 12, 647, FALSE
	setmetatile 12, 13, 647, FALSE
	setmetatile 13, 13, 647, FALSE
	goto GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_9_closed_Callback

GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_9_closed_Callback::
	goto_if_unset FLAG_DOOR_10_OPEN, GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_10_closed_Callback
	setmetatile 6, 10, 655, TRUE
	setmetatile 7, 10, 654, TRUE
	setmetatile 6, 11, 656, TRUE
	setmetatile 7, 11, 656, TRUE
	setmetatile 6, 12, 647, FALSE
	setmetatile 7, 12, 647, FALSE
	setmetatile 6, 13, 647, FALSE
	setmetatile 7, 13, 647, FALSE
	goto GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_10_closed_Callback

GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_10_closed_Callback::
	goto_if_unset FLAG_DOOR_11_OPEN, GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_11_closed_Callback
	setmetatile 18, 10, 655, TRUE
	setmetatile 19, 10, 654, TRUE
	setmetatile 18, 11, 656, TRUE
	setmetatile 19, 11, 656, TRUE
	setmetatile 18, 12, 647, FALSE
	setmetatile 19, 12, 647, FALSE
	setmetatile 18, 13, 647, FALSE
	setmetatile 19, 13, 647, FALSE
	goto GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_11_closed_Callback

GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door_11_closed_Callback::
	end

GoldenrodUndergroundSwitchRoomEntrances_TrainerBurglarDuncan::
	trainerbattle_single TRAINER_BURGLAR_DUNCAN, GoldenrodUndergroundSwitchRoomEntrances_BurglarDuncanSeenText, GoldenrodUndergroundSwitchRoomEntrances_BurglarDuncanBeatenText
	goto GoldenrodUndergroundSwitchRoomEntrances_TrainerBurglarDuncan_Script



GoldenrodUndergroundSwitchRoomEntrances_TrainerBurglarDuncan_Script::
	message GoldenrodUndergroundSwitchRoomEntrances_BurglarDuncanAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


GoldenrodUndergroundSwitchRoomEntrances_TrainerBurglarEddie::
	trainerbattle_single TRAINER_BURGLAR_EDDIE, GoldenrodUndergroundSwitchRoomEntrances_BurglarEddieSeenText, GoldenrodUndergroundSwitchRoomEntrances_BurglarEddieBeatenText
	goto GoldenrodUndergroundSwitchRoomEntrances_TrainerBurglarEddie_Script



GoldenrodUndergroundSwitchRoomEntrances_TrainerBurglarEddie_Script::
	message GoldenrodUndergroundSwitchRoomEntrances_BurglarEddieAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM13::
	trainerbattle_single TRAINER_GRUNT_M_13, GoldenrodUndergroundSwitchRoomEntrances_GruntM13SeenText, GoldenrodUndergroundSwitchRoomEntrances_GruntM13BeatenText
	goto GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM13_Script



GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM13_Script::
	message GoldenrodUndergroundSwitchRoomEntrances_GruntM13AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM11::
	trainerbattle_single TRAINER_GRUNT_M_11, GoldenrodUndergroundSwitchRoomEntrances_GruntM11SeenText, GoldenrodUndergroundSwitchRoomEntrances_GruntM11BeatenText
	goto GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM11_Script



GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM11_Script::
	message GoldenrodUndergroundSwitchRoomEntrances_GruntM11AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM25::
	trainerbattle_single TRAINER_GRUNT_M_25, GoldenrodUndergroundSwitchRoomEntrances_GruntM25SeenText, GoldenrodUndergroundSwitchRoomEntrances_GruntM25BeatenText
	goto GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM25_Script



GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM25_Script::
	message GoldenrodUndergroundSwitchRoomEntrances_GruntM25AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntF3::
	trainerbattle_single TRAINER_GRUNT_F_3, GoldenrodUndergroundSwitchRoomEntrances_GruntF3SeenText, GoldenrodUndergroundSwitchRoomEntrances_GruntF3BeatenText
	goto GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntF3_Script



GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntF3_Script::
	message GoldenrodUndergroundSwitchRoomEntrances_GruntF3AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


GoldenrodUndergroundSwitchRoomEntrances_ObjectEvent::
	lock
	faceplayer
	message GoldenrodUndergroundSwitchRoomEntrances_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalScene1::
	lockall
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	fadeoutbgm 0
	delay 30
	playse SE_EXIT
	clearflag FLAG_RIVAL_GOLDENROD_UNDERGROUND
	addobject 11
	waitse
	applymovement 11, GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalApproachMovement1
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	call GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_Call
	applymovement 11, GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalRetreatMovement1
	waitmovement 0
	playse SE_EXIT
	removeobject 11
	setvar VAR_SCENE_GOLDENROD_UNDERGROUND_SWITCH_ROOM_ENTRANCES, SCENE_GOLDENRODUNDERGROUNDSWITCHROOMENTRANCES_NOOP
	waitse
	fadedefaultbgm
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalApproachMovement1:
	walk_down
	walk_left
	walk_left
	walk_left
	step_end

GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_Call::
	goto_if_set FLAG_RIVAL_BURNED_TOWER, GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_Continue_Call
	setflag FLAG_RIVAL_BURNED_TOWER
	setvar VAR_SCENE_BURNED_TOWER_1F, SCENE_BURNEDTOWER1F_RIVAL_BATTLE
	goto GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_Continue_Call

GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalRetreatMovement1:
	walk_right
	walk_right
	walk_right
	walk_up
	step_end

GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_Continue_Call::
	playbgm MUS_ENCOUNTER_RIVAL, FALSE
	message GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBeforeText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_RIVAL_GOLDENROD_UNDERGROUND
	compare VAR_STARTER_MON, 1
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_Totodile_Call
	compare VAR_STARTER_MON, 0
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_Chikorita_Call
	setvar VAR_LAST_TALKED, 11
	trainerbattle_wintext TRAINER_RIVAL1_4_TOTODILE, 0, GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalWinText, GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalLossText
	goto GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_FinishRivalBattle_Call


GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_Totodile_Call::
	setvar VAR_LAST_TALKED, 11
	trainerbattle_wintext TRAINER_RIVAL1_4_CHIKORITA, 0, GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalWinText, GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalLossText
	goto GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_FinishRivalBattle_Call

GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_Chikorita_Call::
	setvar VAR_LAST_TALKED, 11
	trainerbattle_wintext TRAINER_RIVAL1_4_CYNDAQUIL, 0, GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalWinText, GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalLossText
	goto GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_FinishRivalBattle_Call



GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_FinishRivalBattle_Call::
	playbgm MUS_RIVAL_EXIT, FALSE
	message GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalAfterText
	waitmessage
	waitbuttonpress
	closemessage
	return


GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalScene2::
	lockall
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	fadeoutbgm 0
	delay 30
	playse SE_EXIT
	clearflag FLAG_RIVAL_GOLDENROD_UNDERGROUND
	addobject 11
	waitse
	applymovement 11, GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalApproachMovement2
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	call GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_Call
	applymovement 11, GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalRetreatMovement2
	waitmovement 0
	playse SE_EXIT
	removeobject 11
	setvar VAR_SCENE_GOLDENROD_UNDERGROUND_SWITCH_ROOM_ENTRANCES, SCENE_GOLDENRODUNDERGROUNDSWITCHROOMENTRANCES_NOOP
	waitse
	fadedefaultbgm
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalApproachMovement2:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	step_end

GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalRetreatMovement2:
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	step_end

GoldenrodUndergroundSwitchRoomEntrances_Switch1Script::
	lockall
	message GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_Switch1
	waitmessage
	waitbuttonpress
	goto_if_set FLAG_SWITCH_1, GoldenrodUndergroundSwitchRoomEntrances_Switch1Script_On
	message GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_OffTurnOn
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_DontToggle
	copyvar VAR_RESULT, VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS
	addvar VAR_RESULT, 1
	copyvar VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS, VAR_RESULT
	setflag FLAG_SWITCH_1
	goto GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors


GoldenrodUndergroundSwitchRoomEntrances_Switch1Script_On::
	message GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_OnTurnOff
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_DontToggle
	copyvar VAR_RESULT, VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS
	addvar VAR_RESULT, -1
	copyvar VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS, VAR_RESULT
	clearflag FLAG_SWITCH_1
	goto GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors


GoldenrodUndergroundSwitchRoomEntrances_DontToggle::
	closemessage
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors::
	copyvar VAR_RESULT, VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS
	compare VAR_RESULT, 0
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position0
	compare VAR_RESULT, 1
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position1
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position2
	compare VAR_RESULT, 3
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position3
	compare VAR_RESULT, 4
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position4
	compare VAR_RESULT, 5
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position5
	compare VAR_RESULT, 6
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position6
	compare VAR_RESULT, 7
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_EmergencyPosition
	goto GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position0


GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position0::
	playse SE_DOOR
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor1_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor2_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor3_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor4_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor5_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor6_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor7_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor8_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor9_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor10_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor11_Call
	special DrawWholeMapView
	closemessage
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position1::
	playse SE_DOOR
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor1_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor7_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor10_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor6_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor8_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor9_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor11_Call
	special DrawWholeMapView
	closemessage
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position2::
	playse SE_DOOR
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor2_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor8_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor9_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor5_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor7_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor10_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor11_Call
	special DrawWholeMapView
	closemessage
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position3::
	playse SE_DOOR
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor3_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor7_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor10_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor4_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor8_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor9_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor11_Call
	special DrawWholeMapView
	closemessage
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position4::
	playse SE_DOOR
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor4_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor8_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor9_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor3_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor7_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor10_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor11_Call
	special DrawWholeMapView
	closemessage
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position5::
	playse SE_DOOR
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor5_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor7_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor10_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor2_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor8_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor9_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor11_Call
	special DrawWholeMapView
	closemessage
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position6::
	playse SE_DOOR
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor6_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor8_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor9_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor11_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor1_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor7_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor10_Call
	special DrawWholeMapView
	closemessage
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_EmergencyPosition::
	playse SE_DOOR
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor1_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor2_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor3_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor4_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor5_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor6_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor7_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor8_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor9_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor10_Call
	call GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor11_Call
	special DrawWholeMapView
	closemessage
	setvar VAR_RESULT, 6
	copyvar VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS, VAR_RESULT
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor1_Call::
	setmetatile 16, 6, 655, TRUE
	setmetatile 17, 6, 654, TRUE
	setmetatile 16, 7, 697, TRUE
	setmetatile 17, 7, 697, TRUE
	clearflag FLAG_DOOR_1_OPEN
	return

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor2_Call::
	setmetatile 10, 6, 655, TRUE
	setmetatile 11, 6, 654, TRUE
	setmetatile 10, 7, 697, TRUE
	setmetatile 11, 7, 697, TRUE
	clearflag FLAG_DOOR_2_OPEN
	return

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor3_Call::
	setmetatile 2, 6, 655, TRUE
	setmetatile 3, 6, 654, TRUE
	setmetatile 2, 7, 697, TRUE
	setmetatile 3, 7, 697, TRUE
	clearflag FLAG_DOOR_3_OPEN
	return

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor4_Call::
	setmetatile 2, 10, 655, TRUE
	setmetatile 3, 10, 654, TRUE
	setmetatile 2, 11, 697, TRUE
	setmetatile 3, 11, 697, TRUE
	clearflag FLAG_DOOR_4_OPEN
	return

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor5_Call::
	setmetatile 10, 10, 655, TRUE
	setmetatile 11, 10, 654, TRUE
	setmetatile 10, 11, 697, TRUE
	setmetatile 11, 11, 697, TRUE
	clearflag FLAG_DOOR_5_OPEN
	return

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor6_Call::
	setmetatile 16, 10, 655, TRUE
	setmetatile 17, 10, 654, TRUE
	setmetatile 16, 11, 697, TRUE
	setmetatile 17, 11, 697, TRUE
	clearflag FLAG_DOOR_6_OPEN
	return

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor7_Call::
	setmetatile 12, 6, 655, TRUE
	setmetatile 13, 6, 654, TRUE
	setmetatile 12, 7, 696, TRUE
	setmetatile 13, 7, 656, TRUE
	setmetatile 12, 8, 696, TRUE
	setmetatile 13, 8, 647, FALSE
	setmetatile 12, 9, 696, TRUE
	setmetatile 13, 9, 647, FALSE
	clearflag FLAG_DOOR_7_OPEN
	return

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor8_Call::
	setmetatile 6, 6, 655, TRUE
	setmetatile 7, 6, 654, TRUE
	setmetatile 6, 7, 696, TRUE
	setmetatile 7, 7, 656, TRUE
	setmetatile 6, 8, 696, TRUE
	setmetatile 7, 8, 647, FALSE
	setmetatile 6, 9, 696, TRUE
	setmetatile 7, 9, 647, FALSE
	clearflag FLAG_DOOR_8_OPEN
	return

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor9_Call::
	setmetatile 12, 10, 655, TRUE
	setmetatile 13, 10, 654, TRUE
	setmetatile 12, 11, 696, TRUE
	setmetatile 13, 11, 656, TRUE
	setmetatile 12, 12, 696, TRUE
	setmetatile 13, 12, 647, FALSE
	setmetatile 12, 13, 696, TRUE
	setmetatile 13, 13, 647, FALSE
	clearflag FLAG_DOOR_9_OPEN
	return

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor10_Call::
	setmetatile 6, 10, 655, TRUE
	setmetatile 7, 10, 654, TRUE
	setmetatile 6, 11, 696, TRUE
	setmetatile 7, 11, 656, TRUE
	setmetatile 6, 12, 696, TRUE
	setmetatile 7, 12, 647, FALSE
	setmetatile 6, 13, 696, TRUE
	setmetatile 7, 13, 647, FALSE
	clearflag FLAG_DOOR_10_OPEN
	return

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_CloseDoor11_Call::
	setmetatile 18, 10, 655, TRUE
	setmetatile 19, 10, 654, TRUE
	setmetatile 18, 11, 696, TRUE
	setmetatile 19, 11, 656, TRUE
	setmetatile 18, 12, 696, TRUE
	setmetatile 19, 12, 647, FALSE
	setmetatile 18, 13, 696, TRUE
	setmetatile 19, 13, 647, FALSE
	clearflag FLAG_DOOR_11_OPEN
	return

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor1_Call::
	setmetatile 16, 6, 647, FALSE
	setmetatile 17, 6, 647, FALSE
	setmetatile 16, 7, 647, FALSE
	setmetatile 17, 7, 647, FALSE
	setflag FLAG_DOOR_1_OPEN
	return

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor7_Call::
	setmetatile 12, 6, 655, TRUE
	setmetatile 13, 6, 654, TRUE
	setmetatile 12, 7, 656, TRUE
	setmetatile 13, 7, 656, TRUE
	setmetatile 12, 8, 647, FALSE
	setmetatile 13, 8, 647, FALSE
	setmetatile 12, 9, 647, FALSE
	setmetatile 13, 9, 647, FALSE
	setflag FLAG_DOOR_7_OPEN
	return

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor10_Call::
	setmetatile 6, 10, 655, TRUE
	setmetatile 7, 10, 654, TRUE
	setmetatile 6, 11, 656, TRUE
	setmetatile 7, 11, 656, TRUE
	setmetatile 6, 12, 647, FALSE
	setmetatile 7, 12, 647, FALSE
	setmetatile 6, 13, 647, FALSE
	setmetatile 7, 13, 647, FALSE
	setflag FLAG_DOOR_10_OPEN
	return

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor2_Call::
	setmetatile 10, 6, 647, FALSE
	setmetatile 11, 6, 647, FALSE
	setmetatile 10, 7, 647, FALSE
	setmetatile 11, 7, 647, FALSE
	setflag FLAG_DOOR_2_OPEN
	return

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor8_Call::
	setmetatile 6, 6, 655, TRUE
	setmetatile 7, 6, 654, TRUE
	setmetatile 6, 7, 656, TRUE
	setmetatile 7, 7, 656, TRUE
	setmetatile 6, 8, 647, FALSE
	setmetatile 7, 8, 647, FALSE
	setmetatile 6, 9, 647, FALSE
	setmetatile 7, 9, 647, FALSE
	setflag FLAG_DOOR_8_OPEN
	return

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor9_Call::
	setmetatile 12, 10, 655, TRUE
	setmetatile 13, 10, 654, TRUE
	setmetatile 12, 11, 656, TRUE
	setmetatile 13, 11, 656, TRUE
	setmetatile 12, 12, 647, FALSE
	setmetatile 13, 12, 647, FALSE
	setmetatile 12, 13, 647, FALSE
	setmetatile 13, 13, 647, FALSE
	setflag FLAG_DOOR_9_OPEN
	return

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor3_Call::
	setmetatile 2, 6, 647, FALSE
	setmetatile 3, 6, 647, FALSE
	setmetatile 2, 7, 647, FALSE
	setmetatile 3, 7, 647, FALSE
	setflag FLAG_DOOR_3_OPEN
	return

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor4_Call::
	setmetatile 2, 10, 647, FALSE
	setmetatile 3, 10, 647, FALSE
	setmetatile 2, 11, 647, FALSE
	setmetatile 3, 11, 647, FALSE
	setflag FLAG_DOOR_4_OPEN
	return

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor5_Call::
	setmetatile 10, 10, 647, FALSE
	setmetatile 11, 10, 647, FALSE
	setmetatile 10, 11, 647, FALSE
	setmetatile 11, 11, 647, FALSE
	setflag FLAG_DOOR_5_OPEN
	return

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor6_Call::
	setmetatile 16, 10, 647, FALSE
	setmetatile 17, 10, 647, FALSE
	setmetatile 16, 11, 647, FALSE
	setmetatile 17, 11, 647, FALSE
	setflag FLAG_DOOR_6_OPEN
	return

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_OpenDoor11_Call::
	setmetatile 18, 10, 655, TRUE
	setmetatile 19, 10, 654, TRUE
	setmetatile 18, 11, 656, TRUE
	setmetatile 19, 11, 656, TRUE
	setmetatile 18, 12, 647, FALSE
	setmetatile 19, 12, 647, FALSE
	setmetatile 18, 13, 647, FALSE
	setmetatile 19, 13, 647, FALSE
	setflag FLAG_DOOR_11_OPEN
	return

GoldenrodUndergroundSwitchRoomEntrances_Switch2Script::
	lockall
	message GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_Switch2
	waitmessage
	waitbuttonpress
	goto_if_set FLAG_SWITCH_2, GoldenrodUndergroundSwitchRoomEntrances_Switch2Script_On
	message GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_OffTurnOn
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_DontToggle
	copyvar VAR_RESULT, VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS
	addvar VAR_RESULT, 2
	copyvar VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS, VAR_RESULT
	setflag FLAG_SWITCH_2
	goto GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors


GoldenrodUndergroundSwitchRoomEntrances_Switch2Script_On::
	message GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_OnTurnOff
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_DontToggle
	copyvar VAR_RESULT, VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS
	addvar VAR_RESULT, -2
	copyvar VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS, VAR_RESULT
	clearflag FLAG_SWITCH_2
	goto GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors

GoldenrodUndergroundSwitchRoomEntrances_Switch3Script::
	lockall
	message GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_Switch3
	waitmessage
	waitbuttonpress
	goto_if_set FLAG_SWITCH_3, GoldenrodUndergroundSwitchRoomEntrances_Switch3Script_On
	message GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_OffTurnOn
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_DontToggle
	copyvar VAR_RESULT, VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS
	addvar VAR_RESULT, 3
	copyvar VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS, VAR_RESULT
	setflag FLAG_SWITCH_3
	goto GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors


GoldenrodUndergroundSwitchRoomEntrances_Switch3Script_On::
	message GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_OnTurnOff
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_DontToggle
	copyvar VAR_RESULT, VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS
	addvar VAR_RESULT, -3
	copyvar VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS, VAR_RESULT
	clearflag FLAG_SWITCH_3
	goto GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors

GoldenrodUndergroundSwitchRoomEntrances_EmergencySwitchScript::
	lockall
	message GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_Emergency
	waitmessage
	waitbuttonpress
	goto_if_set FLAG_EMERGENCY_SWITCH, GoldenrodUndergroundSwitchRoomEntrances_EmergencySwitchScript_On
	message GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_OffTurnOn
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_DontToggle
	setvar VAR_RESULT, 7
	copyvar VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS, VAR_RESULT
	setflag FLAG_EMERGENCY_SWITCH
	setflag FLAG_SWITCH_1
	setflag FLAG_SWITCH_2
	setflag FLAG_SWITCH_3
	goto GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors


GoldenrodUndergroundSwitchRoomEntrances_EmergencySwitchScript_On::
	message GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_OnTurnOff
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_DontToggle
	setvar VAR_RESULT, 0
	copyvar VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS, VAR_RESULT
	clearflag FLAG_EMERGENCY_SWITCH
	clearflag FLAG_SWITCH_1
	clearflag FLAG_SWITCH_2
	clearflag FLAG_SWITCH_3
	goto GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors
