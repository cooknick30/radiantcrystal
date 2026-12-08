WillsRoom_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, WillsRoomDoorsCallback_Callback
	map_script MAP_SCRIPT_ON_FRAME_TABLE, WillsRoom_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

WillsRoom_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_WILLS_ROOM, SCENE_WILLSROOM_LOCK_DOOR, WillsRoomLockDoorScene
	.2byte 0


WillsRoomLockDoorScene::
	lockall
	goto WillsRoomDoorLocksBehindYouScript

WillsRoomDoorLocksBehindYouScript::
	applymovement OBJ_EVENT_ID_PLAYER, WillsRoom_EnterMovement
	waitmovement 0
	playse SE_M_STRENGTH
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 20
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	setmetatile 5, 11, METATILE_FrlgLeague_Entry_TopLeft_Closed, TRUE
	setmetatile 6, 11, METATILE_FrlgLeague_Entry_TopMid_Closed, TRUE
	setmetatile 7, 11, METATILE_FrlgLeague_Entry_TopRight_Closed, TRUE
	setmetatile 5, 12, METATILE_FrlgLeague_Entry_BottomLeft_Closed, TRUE
	setmetatile 6, 12, METATILE_FrlgLeague_Entry_BottomMid_Closed, TRUE
	setmetatile 7, 12, METATILE_FrlgLeague_Entry_BottomRight_Closed, TRUE
	special DrawWholeMapView
	closemessage
	setvar VAR_SCENE_WILLS_ROOM, SCENE_WILLSROOM_NOOP
	setflag FLAG_WILLS_ROOM_ENTRANCE_CLOSED
	waitse
	releaseall
	end

WillsRoom_EnterMovement:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

WillsRoomDoorsCallback_Callback::
	goto_if_unset FLAG_WILLS_ROOM_ENTRANCE_CLOSED, WillsRoomDoorsCallback_KeepEntranceOpen_Callback
	setmetatile 5, 11, METATILE_FrlgLeague_Entry_TopLeft_Closed, TRUE
	setmetatile 6, 11, METATILE_FrlgLeague_Entry_TopMid_Closed, TRUE
	setmetatile 7, 11, METATILE_FrlgLeague_Entry_TopRight_Closed, TRUE
	setmetatile 5, 12, METATILE_FrlgLeague_Entry_BottomLeft_Closed, TRUE
	setmetatile 6, 12, METATILE_FrlgLeague_Entry_BottomMid_Closed, TRUE
	setmetatile 7, 12, METATILE_FrlgLeague_Entry_BottomRight_Closed, TRUE
	goto WillsRoomDoorsCallback_KeepEntranceOpen_Callback

WillsRoomDoorsCallback_KeepEntranceOpen_Callback::
	goto_if_unset FLAG_WILLS_ROOM_EXIT_OPEN, WillsRoomDoorsCallback_KeepExitClosed_Callback
	setmetatile 6, 1, METATILE_FrlgLeague_Door_Top_Open, TRUE
	setmetatile 6, 2, METATILE_FrlgLeague_Door_Mid_Open, FALSE
	goto WillsRoomDoorsCallback_KeepExitClosed_Callback

WillsRoomDoorsCallback_KeepExitClosed_Callback::
	end

WillsRoom_WillScript_Battle::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_ELITE_4_WILL, WillsRoom_WillScript_AfterBattle
	message WillsRoom_WillScript_WillBeforeText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_WILL, WillsRoom_WillScript_WillBeatenText
	setflag FLAG_BEAT_ELITE_4_WILL
	message WillsRoom_WillScript_WillDefeatText
	waitmessage
	waitbuttonpress
	closemessage
	playse SE_DOOR
	setmetatile 6, 1, METATILE_FrlgLeague_Door_Top_Open, TRUE
	setmetatile 6, 2, METATILE_FrlgLeague_Door_Mid_Open, FALSE
	special DrawWholeMapView
	closemessage
	setflag FLAG_WILLS_ROOM_EXIT_OPEN
	waitse
	releaseall
	end

WillsRoom_WillScript_AfterBattle::
	message WillsRoom_WillScript_WillDefeatText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
