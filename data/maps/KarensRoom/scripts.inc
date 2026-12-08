KarensRoom_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, KarensRoomDoorsCallback_Callback
	map_script MAP_SCRIPT_ON_FRAME_TABLE, KarensRoom_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

KarensRoom_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_KARENS_ROOM, SCENE_KARENSROOM_LOCK_DOOR, KarensRoomLockDoorScene
	.2byte 0


KarensRoomLockDoorScene::
	lockall
	goto KarensRoomDoorLocksBehindYouScript

KarensRoomDoorLocksBehindYouScript::
	applymovement OBJ_EVENT_ID_PLAYER, KarensRoom_EnterMovement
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
	setvar VAR_SCENE_KARENS_ROOM, SCENE_KARENSROOM_NOOP
	setflag FLAG_KARENS_ROOM_ENTRANCE_CLOSED
	waitse
	releaseall
	end

KarensRoom_EnterMovement:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

KarensRoomDoorsCallback_Callback::
	goto_if_unset FLAG_KARENS_ROOM_ENTRANCE_CLOSED, KarensRoomDoorsCallback_KeepEntranceOpen_Callback
	setmetatile 5, 11, METATILE_FrlgLeague_Entry_TopLeft_Closed, TRUE
	setmetatile 6, 11, METATILE_FrlgLeague_Entry_TopMid_Closed, TRUE
	setmetatile 7, 11, METATILE_FrlgLeague_Entry_TopRight_Closed, TRUE
	setmetatile 5, 12, METATILE_FrlgLeague_Entry_BottomLeft_Closed, TRUE
	setmetatile 6, 12, METATILE_FrlgLeague_Entry_BottomMid_Closed, TRUE
	setmetatile 7, 12, METATILE_FrlgLeague_Entry_BottomRight_Closed, TRUE
	goto KarensRoomDoorsCallback_KeepEntranceOpen_Callback

KarensRoomDoorsCallback_KeepEntranceOpen_Callback::
	goto_if_unset FLAG_KARENS_ROOM_EXIT_OPEN, KarensRoomDoorsCallback_KeepExitClosed_Callback
	setmetatile 6, 1, METATILE_FrlgLeague_Door_Top_Open, TRUE
	setmetatile 6, 2, METATILE_FrlgLeague_Door_Mid_Open, FALSE
	goto KarensRoomDoorsCallback_KeepExitClosed_Callback

KarensRoomDoorsCallback_KeepExitClosed_Callback::
	end

KarensRoom_KarenScript_Battle::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_ELITE_4_KAREN, KarensRoom_KarenScript_AfterBattle
	message KarensRoom_KarenScript_KarenBeforeText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_KAREN, KarensRoom_KarenScript_KarenBeatenText
	setflag FLAG_BEAT_ELITE_4_KAREN
	message KarensRoom_KarenScript_KarenDefeatText
	waitmessage
	waitbuttonpress
	closemessage
	playse SE_DOOR
	setmetatile 6, 1, METATILE_FrlgLeague_Door_Top_Open, TRUE
	setmetatile 6, 2, METATILE_FrlgLeague_Door_Mid_Open, FALSE
	special DrawWholeMapView
	closemessage
	setflag FLAG_KARENS_ROOM_EXIT_OPEN
	waitse
	releaseall
	end

KarensRoom_KarenScript_AfterBattle::
	message KarensRoom_KarenScript_KarenDefeatText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
