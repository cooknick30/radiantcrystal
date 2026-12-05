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
	setmetatile 4, 14, 655, TRUE
	setmetatile 5, 14, 654, TRUE
	setmetatile 4, 15, 656, TRUE
	setmetatile 5, 15, 656, TRUE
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
	setmetatile 4, 14, 655, TRUE
	setmetatile 5, 14, 654, TRUE
	setmetatile 4, 15, 656, TRUE
	setmetatile 5, 15, 656, TRUE
	goto KarensRoomDoorsCallback_KeepEntranceOpen_Callback

KarensRoomDoorsCallback_KeepEntranceOpen_Callback::
	goto_if_unset FLAG_KARENS_ROOM_EXIT_OPEN, KarensRoomDoorsCallback_KeepExitClosed_Callback
	setmetatile 4, 2, 658, FALSE
	setmetatile 5, 2, 658, FALSE
	setmetatile 4, 3, 647, FALSE
	setmetatile 5, 3, 647, FALSE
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
	setmetatile 4, 2, 658, FALSE
	setmetatile 5, 2, 658, FALSE
	setmetatile 4, 3, 647, FALSE
	setmetatile 5, 3, 647, FALSE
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

KarensRoom_KarenScript_KarenBeforeText:
	.string "I am KAREN of the\n"
	.string "ELITE FOUR.\p"
	.string "You're {PLAYER}?\n"
	.string "How amusing.\p"
	.string "I love dark-type\n"
	.string "POKéMON.\p"
	.string "I find their wild,\n"
	.string "tough image to be\p"
	.string "so appealing. And\n"
	.string "they're so strong.\p"
	.string "Think you can take\n"
	.string "them? Just try to\l"
	.string "entertain me.\p"
	.string "Let's go.$"

KarensRoom_KarenScript_KarenBeatenText:
	.string "Well, aren't you\n"
	.string "good. I like that\l"
	.string "in a trainer.$"

KarensRoom_KarenScript_KarenDefeatText:
	.string "Strong POKéMON.\p"
	.string "Weak POKéMON.\p"
	.string "That is only the\n"
	.string "selfish perception\l"
	.string "of people.\p"
	.string "Truly skilled\n"
	.string "trainers should\p"
	.string "try to win with\n"
	.string "their favorites.\p"
	.string "I like your style.\n"
	.string "You understand\l"
	.string "what's important.\p"
	.string "Go on--the CHAM-\n"
	.string "PION is waiting.$"
