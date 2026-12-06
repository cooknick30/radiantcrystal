KogasRoom_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, KogasRoomDoorsCallback_Callback
	map_script MAP_SCRIPT_ON_FRAME_TABLE, KogasRoom_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

KogasRoom_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_KOGAS_ROOM, SCENE_KOGASROOM_LOCK_DOOR, KogasRoomLockDoorScene
	.2byte 0


KogasRoomLockDoorScene::
	lockall
	goto KogasRoomDoorLocksBehindYouScript

KogasRoomDoorLocksBehindYouScript::
	applymovement OBJ_EVENT_ID_PLAYER, KogasRoom_EnterMovement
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
	setvar VAR_SCENE_KOGAS_ROOM, SCENE_KOGASROOM_NOOP
	setflag FLAG_KOGAS_ROOM_ENTRANCE_CLOSED
	waitse
	releaseall
	end

KogasRoom_EnterMovement:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

KogasRoomDoorsCallback_Callback::
	goto_if_unset FLAG_KOGAS_ROOM_ENTRANCE_CLOSED, KogasRoomDoorsCallback_KeepEntranceOpen_Callback
	setmetatile 4, 14, 655, TRUE
	setmetatile 5, 14, 654, TRUE
	setmetatile 4, 15, 656, TRUE
	setmetatile 5, 15, 656, TRUE
	goto KogasRoomDoorsCallback_KeepEntranceOpen_Callback

KogasRoomDoorsCallback_KeepEntranceOpen_Callback::
	goto_if_unset FLAG_KOGAS_ROOM_EXIT_OPEN, KogasRoomDoorsCallback_KeepExitClosed_Callback
	setmetatile 4, 2, 658, FALSE
	setmetatile 5, 2, 658, FALSE
	setmetatile 4, 3, 647, FALSE
	setmetatile 5, 3, 647, FALSE
	goto KogasRoomDoorsCallback_KeepExitClosed_Callback

KogasRoomDoorsCallback_KeepExitClosed_Callback::
	end

KogasRoom_KogaScript_Battle::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_ELITE_4_KOGA, KogasRoom_KogaScript_AfterBattle
	message KogasRoom_KogaScript_KogaBeforeText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_KOGA, KogasRoom_KogaScript_KogaBeatenText
	setflag FLAG_BEAT_ELITE_4_KOGA
	message KogasRoom_KogaScript_KogaDefeatText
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
	setflag FLAG_KOGAS_ROOM_EXIT_OPEN
	waitse
	releaseall
	end

KogasRoom_KogaScript_AfterBattle::
	message KogasRoom_KogaScript_KogaDefeatText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
