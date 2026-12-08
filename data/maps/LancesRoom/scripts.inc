LancesRoom_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, LancesRoomDoorsCallback_Callback
	map_script MAP_SCRIPT_ON_FRAME_TABLE, LancesRoom_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

LancesRoom_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_LANCES_ROOM, SCENE_LANCESROOM_LOCK_DOOR, LancesRoomLockDoorScene
	.2byte 0


LancesRoomLockDoorScene::
	lockall
	goto LancesRoomDoorLocksBehindYouScript

LancesRoomDoorLocksBehindYouScript::
	applymovement OBJ_EVENT_ID_PLAYER, LancesRoom_EnterMovement
	waitmovement 0
	playse SE_M_STRENGTH
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 20
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	setmetatile 5, 14, METATILE_FrlgLeague_Entry_TopLeft_Closed, TRUE
	setmetatile 6, 14, METATILE_FrlgLeague_Entry_TopMid_Closed, TRUE
	setmetatile 7, 14, METATILE_FrlgLeague_Entry_TopRight_Closed, TRUE
	setmetatile 5, 15, METATILE_FrlgLeague_Entry_BottomLeft_Closed, TRUE
	setmetatile 6, 15, METATILE_FrlgLeague_Entry_BottomMid_Closed, TRUE
	setmetatile 7, 15, METATILE_FrlgLeague_Entry_BottomRight_Closed, TRUE
	setmetatile 6, 16, METATILE_FrlgLeague_Floor_ShadeFull_Lance, FALSE
	setmetatile 7, 16, METATILE_FrlgLeague_Floor_ShadeFull_Lance, FALSE
	special DrawWholeMapView
	closemessage
	setvar VAR_SCENE_LANCES_ROOM, SCENE_LANCESROOM_APPROACH_LANCE
	setflag FLAG_LANCES_ROOM_ENTRANCE_CLOSED
	releaseall
	end

LancesRoom_EnterMovement:
	@ FireRed's walk through the corridor of statues into the arena
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

LancesRoomDoorsCallback_Callback::
	goto_if_unset FLAG_LANCES_ROOM_ENTRANCE_CLOSED, LancesRoomDoorsCallback_KeepEntranceOpen_Callback
	setmetatile 5, 14, METATILE_FrlgLeague_Entry_TopLeft_Closed, TRUE
	setmetatile 6, 14, METATILE_FrlgLeague_Entry_TopMid_Closed, TRUE
	setmetatile 7, 14, METATILE_FrlgLeague_Entry_TopRight_Closed, TRUE
	setmetatile 5, 15, METATILE_FrlgLeague_Entry_BottomLeft_Closed, TRUE
	setmetatile 6, 15, METATILE_FrlgLeague_Entry_BottomMid_Closed, TRUE
	setmetatile 7, 15, METATILE_FrlgLeague_Entry_BottomRight_Closed, TRUE
	setmetatile 6, 16, METATILE_FrlgLeague_Floor_ShadeFull_Lance, FALSE
	setmetatile 7, 16, METATILE_FrlgLeague_Floor_ShadeFull_Lance, FALSE
	goto LancesRoomDoorsCallback_KeepEntranceOpen_Callback

LancesRoomDoorsCallback_KeepEntranceOpen_Callback::
	goto_if_unset FLAG_LANCES_ROOM_EXIT_OPEN, LancesRoomDoorsCallback_KeepExitClosed_Callback
	setmetatile 6, 4, METATILE_FrlgLeague_Door_Top_Open, TRUE
	setmetatile 6, 5, METATILE_FrlgLeague_Door_Mid_Open, FALSE
	goto LancesRoomDoorsCallback_KeepExitClosed_Callback

LancesRoomDoorsCallback_KeepExitClosed_Callback::
	end

LancesRoomLanceScript::
	lock
	turnobject 1, DIR_WEST
	message LancesRoom_LanceBattleIntroText
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_LAST_TALKED, 1
	trainerbattle_no_intro TRAINER_CHAMPION_LANCE, LancesRoom_LanceBattleWinText
	setflag FLAG_BEAT_CHAMPION_LANCE
	message LancesRoom_LanceBattleAfterText
	waitmessage
	waitbuttonpress
	closemessage
	playse SE_DOOR
	setmetatile 6, 4, METATILE_FrlgLeague_Door_Top_Open, TRUE
	setmetatile 6, 5, METATILE_FrlgLeague_Door_Mid_Open, FALSE
	special DrawWholeMapView
	closemessage
	setflag FLAG_LANCES_ROOM_ENTRANCE_CLOSED
	fadeoutbgm 0
	delay 60
	applymovement 1, Crystal_Movement_EmoteShock
	waitmovement 0
	turnobject 1, DIR_SOUTH
	delay 20
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	clearflag FLAG_LANCES_ROOM_OAK_AND_MARY
	addobject 2
	applymovement 2, LancesRoomMovementData_MaryRushesIn
	waitmovement 0
	message LancesRoomMaryOhNoOakText
	waitmessage
	waitbuttonpress
	closemessage
	clearflag FLAG_LANCES_ROOM_OAK_AND_MARY
	addobject 3
	applymovement 3, LancesRoomMovementData_OakWalksIn
	waitmovement 0
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 3
	special Crystal_StartFollow
	applymovement 2, LancesRoomMovementData_MaryYieldsToOak
	waitmovement 0
	special Crystal_StopFollow
	turnobject 3, DIR_NORTH
	turnobject 1, DIR_WEST
	message LancesRoomOakCongratulationsText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 2, LancesRoomMovementData_MaryInterviewChampion
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	message LancesRoomMaryInterviewText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 1, LancesRoomMovementData_LancePositionsSelfToGuidePlayerAway
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	message LancesRoomNoisyText
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, OBJ_EVENT_ID_PLAYER
	special Crystal_StartFollow
	turnobject 2, DIR_NORTH
	turnobject 3, DIR_NORTH
	applymovement 1, LancesRoomMovementData_LanceLeadsPlayerToHallOfFame
	waitmovement 0
	special Crystal_StopFollow
	playse SE_EXIT
	removeobject 1
	applymovement OBJ_EVENT_ID_PLAYER, LancesRoomMovementData_PlayerExits
	waitmovement 0
	playse SE_EXIT
	removeobject OBJ_EVENT_ID_PLAYER
	applymovement 2, LancesRoomMovementData_MaryTriesToFollow
	waitmovement 0
	applymovement 2, Crystal_Movement_EmoteShock
	waitmovement 0
	message LancesRoomMaryNoInterviewText
	waitmessage
	delay 60
	closemessage
	applymovement 2, LancesRoomMovementData_MaryRunsBackAndForth
	waitmovement 0
	fadescreen FADE_TO_WHITE
	delay 30
	warp MAP_HALL_OF_FAME, 255, 5, 12
	waitstate
	releaseall
	end




LancesRoomMovementData_MaryRushesIn:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_up
	face_down
	step_end


LancesRoomMovementData_OakWalksIn:
	walk_up
	walk_up
	walk_up
	walk_left
	step_end

LancesRoomMovementData_MaryYieldsToOak:
	walk_left
	face_right
	step_end


LancesRoomMovementData_MaryInterviewChampion:
	walk_fast_up
	face_right
	step_end


LancesRoomMovementData_LancePositionsSelfToGuidePlayerAway:
	walk_up
	walk_left
	face_down
	step_end


LancesRoomMovementData_LanceLeadsPlayerToHallOfFame:
	walk_right
	walk_up
	walk_up
	step_end

LancesRoomMovementData_PlayerExits:
	walk_up
	step_end

LancesRoomMovementData_MaryTriesToFollow:
	walk_up
	walk_right
	walk_right
	face_up
	step_end


LancesRoomMovementData_MaryRunsBackAndForth:
	walk_fast_right
	walk_fast_right
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_left
	walk_fast_left
	face_up
	step_end

LancesRoom_ObjectEvent::
	lock
	faceplayer
	message LancesRoom_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


LancesRoom_Script_ApproachLance::
	@ the arena's row 10, wherever the player crosses it: along the row to
	@ Lance's left side's column, then up beside him
	lockall
	fadeoutbgm 0
	getplayerxy VAR_0x8004, VAR_0x8005
	goto LancesRoom_Script_ApproachLance_Column

LancesRoom_Script_ApproachLance_Column::
	compare VAR_0x8004, 5
	goto_if_eq LancesRoom_Script_ApproachLance_Up
	goto_if_lt LancesRoom_Script_ApproachLance_StepRight
	applymovement OBJ_EVENT_ID_PLAYER, LancesRoom_MovementData_StepLeft
	waitmovement 0
	subvar VAR_0x8004, 1
	goto LancesRoom_Script_ApproachLance_Column

LancesRoom_Script_ApproachLance_StepRight::
	applymovement OBJ_EVENT_ID_PLAYER, LancesRoom_MovementData_StepRight
	waitmovement 0
	addvar VAR_0x8004, 1
	goto LancesRoom_Script_ApproachLance_Column

LancesRoom_Script_ApproachLance_Up::
	applymovement OBJ_EVENT_ID_PLAYER, LancesRoom_MovementData_ApproachLance
	waitmovement 0
	goto LancesRoomLanceScript

LancesRoom_MovementData_StepLeft:
	walk_left
	step_end

LancesRoom_MovementData_StepRight:
	walk_right
	step_end

LancesRoom_MovementData_ApproachLance:
	walk_up
	walk_up
	face_right
	step_end
