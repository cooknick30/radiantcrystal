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

LancesRoom_LanceBattleIntroText:
	.string "LANCE: I've been\n"
	.string "waiting for you.\p"
	.string "{PLAYER}!\p"
	.string "I knew that you,\n"
	.string "with your skills,\p"
	.string "would eventually\n"
	.string "reach me here.\p"
	.string "There's no need\n"
	.string "for words now.\p"
	.string "We will battle to\n"
	.string "determine who is\p"
	.string "the stronger of\n"
	.string "the two of us.\p"
	.string "As the most power-\n"
	.string "ful trainer and as\p"
	.string "the POKéMON LEAGUE\n"
	.string "CHAMPION…\p"
	.string "I, LANCE the drag-\n"
	.string "on master, accept\l"
	.string "your challenge!$"

LancesRoom_LanceBattleWinText:
	.string "…It's over.\p"
	.string "But it's an odd\n"
	.string "feeling.\p"
	.string "I'm not angry that\n"
	.string "I lost. In fact, I\l"
	.string "feel happy.\p"
	.string "Happy that I\n"
	.string "witnessed the rise\p"
	.string "of a great new\n"
	.string "CHAMPION!$"

LancesRoom_LanceBattleAfterText:
	.string "…Whew.\p"
	.string "You have become\n"
	.string "truly powerful,\l"
	.string "{PLAYER}.\p"
	.string "Your POKéMON have\n"
	.string "responded to your\p"
	.string "strong and up-\n"
	.string "standing nature.\p"
	.string "As a trainer, you\n"
	.string "will continue to\p"
	.string "grow strong with\n"
	.string "your POKéMON.$"

LancesRoomMovementData_MaryRushesIn:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	face_down
	step_end

LancesRoomMaryOhNoOakText:
	.string "MARY: Oh, no!\n"
	.string "It's all over!\p"
	.string "PROF.OAK, if you\n"
	.string "weren't so slow…$"

LancesRoomMovementData_OakWalksIn:
	walk_up
	walk_up
	step_end

LancesRoomMovementData_MaryYieldsToOak:
	walk_left
	face_right
	step_end

LancesRoomOakCongratulationsText:
	.string "PROF.OAK: Ah,\n"
	.string "{PLAYER}!\p"
	.string "It's been a long\n"
	.string "while.\p"
	.string "You certainly look\n"
	.string "more impressive.\p"
	.string "Your conquest of\n"
	.string "the LEAGUE is just\l"
	.string "fantastic!\p"
	.string "Your dedication,\n"
	.string "trust and love for\p"
	.string "your POKéMON made\n"
	.string "this happen.\p"
	.string "Your POKéMON were\n"
	.string "outstanding too.\p"
	.string "Because they be-\n"
	.string "lieved in you as a\p"
	.string "trainer, they per-\n"
	.string "severed.\p"
	.string "Congratulations,\n"
	.string "{PLAYER}!$"

LancesRoomMovementData_MaryInterviewChampion:
	walk_fast_up
	face_right
	step_end

LancesRoomMaryInterviewText:
	.string "MARY: Let's inter-\n"
	.string "view the brand new\l"
	.string "CHAMPION!$"

LancesRoomMovementData_LancePositionsSelfToGuidePlayerAway:
	walk_up
	walk_left
	face_down
	step_end

LancesRoomNoisyText:
	.string "LANCE: This is\n"
	.string "getting to be a\l"
	.string "bit too noisy…\p"
	.string "{PLAYER}, could you\n"
	.string "come with me?$"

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

LancesRoomMaryNoInterviewText:
	.string "MARY: Oh, wait!\n"
	.string "We haven't done\l"
	.string "the interview!$"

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

LancesRoom_ObjectEventText:
	.string "Object event$"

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
