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
	setmetatile 4, 22, 717, FALSE
	setmetatile 5, 22, 718, FALSE
	setmetatile 4, 23, 672, TRUE
	setmetatile 5, 23, 673, TRUE
	special DrawWholeMapView
	closemessage
	setvar VAR_SCENE_LANCES_ROOM, SCENE_LANCESROOM_APPROACH_LANCE
	setflag FLAG_LANCES_ROOM_ENTRANCE_CLOSED
	releaseall
	end

LancesRoom_EnterMovement:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

LancesRoomDoorsCallback_Callback::
	goto_if_unset FLAG_LANCES_ROOM_ENTRANCE_CLOSED, LancesRoomDoorsCallback_KeepEntranceOpen_Callback
	setmetatile 4, 22, 717, FALSE
	setmetatile 5, 22, 718, FALSE
	setmetatile 4, 23, 672, TRUE
	setmetatile 5, 23, 673, TRUE
	goto LancesRoomDoorsCallback_KeepEntranceOpen_Callback

LancesRoomDoorsCallback_KeepEntranceOpen_Callback::
	goto_if_unset FLAG_LANCES_ROOM_EXIT_OPEN, LancesRoomDoorsCallback_KeepExitClosed_Callback
	setmetatile 4, 0, 663, TRUE
	setmetatile 5, 0, 664, TRUE
	setmetatile 4, 1, 665, FALSE
	setmetatile 5, 1, 666, FALSE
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
	setmetatile 4, 0, 663, TRUE
	setmetatile 5, 0, 664, TRUE
	setmetatile 4, 1, 665, FALSE
	setmetatile 5, 1, 666, FALSE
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
	@ TODO: follow LANCESROOM_MARY, LANCESROOM_OAK (no follow in this engine yet)
	applymovement 2, LancesRoomMovementData_MaryYieldsToOak
	waitmovement 0
	@ TODO: stopfollow (no follow in this engine yet)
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
	@ TODO: follow LANCESROOM_LANCE, PLAYER (no follow in this engine yet)
	turnobject 2, DIR_NORTH
	turnobject 3, DIR_NORTH
	applymovement 1, LancesRoomMovementData_LanceLeadsPlayerToHallOfFame
	waitmovement 0
	@ TODO: stopfollow (no follow in this engine yet)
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
	warp MAP_HALL_OF_FAME, 255, 4, 13
	waitstate
	releaseall
	end




LancesRoomMovementData_MaryRushesIn:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	face_down
	step_end


LancesRoomMovementData_OakWalksIn:
	walk_up
	walk_up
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
	walk_up
	step_end

LancesRoomMovementData_PlayerExits:
	walk_up
	step_end

LancesRoomMovementData_MaryTriesToFollow:
	walk_up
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


LancesRoom_Script_ApproachLanceFromLeft::
	lockall
	fadeoutbgm 0
	applymovement OBJ_EVENT_ID_PLAYER, LancesRoom_MovementData_ApproachLanceFromLeft
	waitmovement 0
	goto LancesRoomLanceScript

LancesRoom_MovementData_ApproachLanceFromLeft:
	walk_up
	walk_up
	face_right
	step_end

LancesRoom_Script_ApproachLanceFromRight::
	lockall
	fadeoutbgm 0
	applymovement OBJ_EVENT_ID_PLAYER, LancesRoom_MovementData_ApproachLanceFromRight
	waitmovement 0
	goto LancesRoomLanceScript

LancesRoom_MovementData_ApproachLanceFromRight:
	walk_up
	walk_left
	walk_up
	face_right
	step_end
