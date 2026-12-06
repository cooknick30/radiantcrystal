BrunosRoom_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, BrunosRoomDoorsCallback_Callback
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BrunosRoom_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

BrunosRoom_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_BRUNOS_ROOM, SCENE_BRUNOSROOM_LOCK_DOOR, BrunosRoomLockDoorScene
	.2byte 0


BrunosRoomLockDoorScene::
	lockall
	goto BrunosRoomDoorLocksBehindYouScript

BrunosRoomDoorLocksBehindYouScript::
	applymovement OBJ_EVENT_ID_PLAYER, BrunosRoom_EnterMovement
	waitmovement 0
	playse SE_M_STRENGTH
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 20
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	setmetatile 4, 14, 655, TRUE
	setmetatile 5, 14, 654, TRUE
	setmetatile 4, 15, 656, TRUE
	setmetatile 5, 15, 656, TRUE
	special DrawWholeMapView
	closemessage
	setvar VAR_SCENE_BRUNOS_ROOM, SCENE_BRUNOSROOM_NOOP
	setflag FLAG_BRUNOS_ROOM_ENTRANCE_CLOSED
	waitse
	releaseall
	end

BrunosRoom_EnterMovement:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

BrunosRoomDoorsCallback_Callback::
	goto_if_unset FLAG_BRUNOS_ROOM_ENTRANCE_CLOSED, BrunosRoomDoorsCallback_KeepEntranceOpen_Callback
	setmetatile 4, 14, 655, TRUE
	setmetatile 5, 14, 654, TRUE
	setmetatile 4, 15, 656, TRUE
	setmetatile 5, 15, 656, TRUE
	goto BrunosRoomDoorsCallback_KeepEntranceOpen_Callback

BrunosRoomDoorsCallback_KeepEntranceOpen_Callback::
	goto_if_unset FLAG_BRUNOS_ROOM_EXIT_OPEN, BrunosRoomDoorsCallback_KeepExitClosed_Callback
	setmetatile 4, 2, 658, FALSE
	setmetatile 5, 2, 658, FALSE
	setmetatile 4, 3, 647, FALSE
	setmetatile 5, 3, 647, FALSE
	goto BrunosRoomDoorsCallback_KeepExitClosed_Callback

BrunosRoomDoorsCallback_KeepExitClosed_Callback::
	end

BrunosRoom_BrunoScript_Battle::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_ELITE_4_BRUNO, BrunosRoom_BrunoScript_AfterBattle
	message BrunosRoom_BrunoScript_BrunoBeforeText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_BRUNO, BrunosRoom_BrunoScript_BrunoBeatenText
	setflag FLAG_BEAT_ELITE_4_BRUNO
	message BrunosRoom_BrunoScript_BrunoDefeatText
	waitmessage
	waitbuttonpress
	closemessage
	playse SE_DOOR
	setmetatile 4, 2, 658, FALSE
	setmetatile 5, 2, 658, FALSE
	setmetatile 4, 3, 647, FALSE
	setmetatile 5, 3, 647, FALSE
	special DrawWholeMapView
	closemessage
	setflag FLAG_BRUNOS_ROOM_EXIT_OPEN
	waitse
	releaseall
	end

BrunosRoom_BrunoScript_AfterBattle::
	message BrunosRoom_BrunoScript_BrunoDefeatText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
