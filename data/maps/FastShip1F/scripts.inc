FastShip1F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FastShip1F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

FastShip1F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_FAST_SHIP_1F, SCENE_FASTSHIP1F_ENTER_SHIP, FastShip1FEnterShipScene
	.2byte 0


FastShip1FSailor3Script::
	msgbox FastShip1FSailor3Script_Text_0, MSGBOX_NPC
	return


FastShip1FEnterShipScene::
	lockall
	goto FastShip1FEnterShipScript

FastShip1FEnterShipScript::
	applymovement 1, FastShip1F_SailorStepAsideMovement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, FastShip1F_PlayerEntersShipMovement
	waitmovement 0
	applymovement 1, FastShip1F_SailorBlocksDoorMovement
	waitmovement 0
	delay 60
	playse SE_SELECT
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 7
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	@ TODO: blackoutmod FAST_SHIP_CABINS_SW_SSW_NW
	clearflag FLAG_FAST_SHIP_HAS_ARRIVED
	goto_if_set FLAG_FAST_SHIP_FIRST_TIME, FastShip1FEnterShipScript_SkipGrandpa
	setvar VAR_SCENE_FAST_SHIP_1F, SCENE_FASTSHIP1F_MEET_GRANDPA
	releaseall
	end

FastShip1F_SailorStepAsideMovement:
	walk_slow_left
	face_right
	step_end

FastShip1F_PlayerEntersShipMovement:
	walk_down
	walk_down
	face_down
	step_end

FastShip1F_SailorBlocksDoorMovement:
	walk_slow_right
	face_down
	step_end

FastShip1FEnterShipScript_SkipGrandpa::
	setvar VAR_SCENE_FAST_SHIP_1F, SCENE_FASTSHIP1F_NOOP
	releaseall
	end

FastShip1FSailor1Script::
	lock
	faceplayer
	goto_if_set FLAG_FAST_SHIP_HAS_ARRIVED, FastShip1FSailor1Script_Arrived
	goto_if_set FLAG_FAST_SHIP_DESTINATION_OLIVINE, FastShip1FSailor1Script_Olivine
	message FastShip1FSailor1Text_ToVermilion
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShip1FSailor1Script_Arrived::
	goto_if_set FLAG_FAST_SHIP_DESTINATION_OLIVINE, FastShip1FSailor1Script__Olivine
	message FastShip1FSailor1Text_InVermilion
	waitmessage
	waitbuttonpress
	closemessage
	call FastShip1FSailor1Script_LetThePlayerOut_Call
	playse SE_EXIT
	fadescreen FADE_TO_WHITE
	waitse
	setflag FLAG_VERMILION_PORT_SAILOR_AT_GANGWAY
	setvar VAR_SCENE_VERMILION_PORT, SCENE_VERMILIONPORT_LEAVE_SHIP
	@ TODO: warp VERMILION_PORT, 7, 17 (map not converted yet)
	releaseall
	end

FastShip1FSailor1Script_Olivine::
	message FastShip1FSailor1Text_ToOlivine
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShip1FSailor1Text_ToVermilion:
	.string "FAST SHIP S.S.AQUA\n"
	.string "is en route to\l"
	.string "VERMILION CITY.\p"
	.string "We will make an\n"
	.string "announcement when\l"
	.string "we arrive.$"

FastShip1FSailor1Script__Olivine::
	message FastShip1FSailor1Text_InOlivine
	waitmessage
	waitbuttonpress
	closemessage
	call FastShip1FSailor1Script_LetThePlayerOut_Call
	playse SE_EXIT
	fadescreen FADE_TO_WHITE
	waitse
	setflag FLAG_OLIVINE_PORT_SAILOR_AT_GANGWAY
	setvar VAR_SCENE_OLIVINE_PORT, SCENE_OLIVINEPORT_LEAVE_SHIP
	warp MAP_OLIVINE_PORT, 255, 7, 23
	waitstate
	releaseall
	end

FastShip1FSailor1Text_InVermilion:
	.string "FAST SHIP S.S.AQUA\n"
	.string "has arrived in\l"
	.string "VERMILION CITY.$"

FastShip1FSailor1Script_LetThePlayerOut_Call::
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 3
	goto_if_eq FastShip1FSailor1Script_YouAreFacingRight_Call
	applymovement 1, FastShip1F_SailorStepAsideMovement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, FastShip1F_PlayerLeavesShipMovement
	waitmovement 0
	return

FastShip1FSailor1Text_ToOlivine:
	.string "FAST SHIP S.S.AQUA\n"
	.string "is en route to\l"
	.string "OLIVINE CITY.\p"
	.string "We will make an\n"
	.string "announcement when\l"
	.string "we arrive.$"

FastShip1FSailor1Text_InOlivine:
	.string "FAST SHIP S.S.AQUA\n"
	.string "has arrived in\l"
	.string "OLIVINE CITY.$"

FastShip1FSailor1Script_YouAreFacingRight_Call::
	applymovement 1, FastShip1F_SailorStepAsideDownMovement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, FastShip1F_PlayerLeavesShipRightMovement
	waitmovement 0
	return

FastShip1F_PlayerLeavesShipMovement:
	walk_up
	walk_up
	step_end

FastShip1F_SailorStepAsideDownMovement:
	walk_slow_down
	face_up
	step_end

FastShip1F_PlayerLeavesShipRightMovement:
	walk_right
	walk_up
	step_end

FastShip1FSailor2Script::
	lock
	faceplayer
	goto_if_set FLAG_FAST_SHIP_FIRST_TIME, FastShip1FSailor2Script_Vermilion
	message FastShip1FSailor2Text_FirstTime
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShip1FSailor2Script_Vermilion::
	message FastShip1FSailor2Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShip1FSailor2Text_FirstTime:
	.string "Here's your cabin.\p"
	.string "If your POKéMON\n"
	.string "are hurt, take a\l"
	.string "nap in the bed.\p"
	.string "That will heal\n"
	.string "them.$"

FastShip1FSailor2Text:
	.string "Here's your cabin.\p"
	.string "You can heal your\n"
	.string "POKéMON by taking\l"
	.string "a nap in the bed.\p"
	.string "The ship will\n"
	.string "arrive while\l"
	.string "you're sleeping.$"

FastShip1F_ObjectEvent::
	lock
	faceplayer
	message FastShip1F_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShip1F_ObjectEventText:
	.string "Object event$"

FastShip1F_WorriedGrandpaSceneLeft::
	lockall
	clearflag FLAG_FAST_SHIP_1F_GENTLEMAN
	addobject 4
	applymovement 4, FastShip1F_GrandpaRunsInMovement
	waitmovement 0
	playse SE_SELECT
	applymovement OBJ_EVENT_ID_PLAYER, FastShip1F_PlayerHitByGrandpaMovement
	waitmovement 0
	applymovement 4, FastShip1F_GrandpaApproachesPlayerMovement
	waitmovement 0
	message FastShip1FGrandpaText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	applymovement 4, FastShip1F_GrandpaRunsOutMovement
	waitmovement 0
	removeobject 4
	setvar VAR_SCENE_FAST_SHIP_1F, SCENE_FASTSHIP1F_NOOP
	releaseall
	end

FastShip1F_GrandpaRunsInMovement:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

FastShip1F_PlayerHitByGrandpaMovement:
	walk_fast_right
	face_left
	step_end

FastShip1F_GrandpaApproachesPlayerMovement:
	walk_right
	step_end

FastShip1FGrandpaText:
	.string "Whoa! Excuse me.\n"
	.string "I was in a hurry!\p"
	.string "My granddaughter\n"
	.string "is missing!\p"
	.string "She's just a wee\n"
	.string "girl. If you see\p"
	.string "her, please let me\n"
	.string "know!$"

FastShip1F_GrandpaRunsOutMovement:
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

FastShip1F_WorriedGrandpaSceneRight::
	lockall
	setobjectxyperm 4, 20, 6
	goto FastShip1F_WorriedGrandpaSceneLeft

FastShip1FSailor3Script_Text_0:
	.string "The passengers are\n"
	.string "all trainers.\p"
	.string "They're all itch-\n"
	.string "ing to battle in\l"
	.string "their cabins.$"
