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
	setmetatile 4, 14, 655, TRUE
	setmetatile 5, 14, 654, TRUE
	setmetatile 4, 15, 656, TRUE
	setmetatile 5, 15, 656, TRUE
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
	setmetatile 4, 14, 655, TRUE
	setmetatile 5, 14, 654, TRUE
	setmetatile 4, 15, 656, TRUE
	setmetatile 5, 15, 656, TRUE
	goto WillsRoomDoorsCallback_KeepEntranceOpen_Callback

WillsRoomDoorsCallback_KeepEntranceOpen_Callback::
	goto_if_unset FLAG_WILLS_ROOM_EXIT_OPEN, WillsRoomDoorsCallback_KeepExitClosed_Callback
	setmetatile 4, 2, 658, FALSE
	setmetatile 5, 2, 658, FALSE
	setmetatile 4, 3, 647, FALSE
	setmetatile 5, 3, 647, FALSE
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
	setmetatile 4, 2, 658, FALSE
	setmetatile 5, 2, 658, FALSE
	setmetatile 4, 3, 647, FALSE
	setmetatile 5, 3, 647, FALSE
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

WillsRoom_WillScript_WillBeforeText:
	.string "Welcome to POKéMON\n"
	.string "LEAGUE, {PLAYER}.\p"
	.string "Allow me to intro-\n"
	.string "duce myself. I am\l"
	.string "WILL.\p"
	.string "I have trained all\n"
	.string "around the world,\p"
	.string "making my psychic\n"
	.string "POKéMON powerful.\p"
	.string "And, at last, I've\n"
	.string "been accepted into\l"
	.string "the ELITE FOUR.\p"
	.string "I can only keep\n"
	.string "getting better!\p"
	.string "Losing is not an\n"
	.string "option!$"

WillsRoom_WillScript_WillBeatenText:
	.string "I… I can't…\n"
	.string "believe it…$"

WillsRoom_WillScript_WillDefeatText:
	.string "Even though I was\n"
	.string "defeated, I won't\l"
	.string "change my course.\p"
	.string "I will continue\n"
	.string "battling until I\p"
	.string "stand above all\n"
	.string "trainers!\p"
	.string "Now, {PLAYER}, move\n"
	.string "on and experience\p"
	.string "the true ferocity\n"
	.string "of the ELITE FOUR.$"
