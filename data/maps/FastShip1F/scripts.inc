FastShip1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FastShip1F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FastShip1F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

FastShip1F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_FAST_SHIP_1F, SCENE_FASTSHIP1F_ENTER_SHIP, FastShip1FEnterShipScene
	.2byte 0


FastShip1FSailor3Script::
	msgbox FastShip1F_Text_FastShip1FSailor3Text, MSGBOX_NPC
	return


FastShip1FEnterShipScene::
	lockall
	goto FastShip1FEnterShipScript

@ The room is FireRed's S.S. Anne (porting/crystal_art/frlg_ship.py). The player
@ comes in by the door at (27,1) and the engine walks him one square out of
@ it, to where the sailor stands: on boarding the sailor waits beside the
@ door, lets the player in and then steps in front of it.
FastShip1F_OnTransition::
	compare VAR_SCENE_FAST_SHIP_1F, SCENE_FASTSHIP1F_ENTER_SHIP
	goto_if_ne FastShip1F_OnTransition_End
	setobjectxyperm 1, 26, 2
	setobjectmovementtype 1, MOVEMENT_TYPE_FACE_RIGHT
FastShip1F_OnTransition_End::
	end

FastShip1FEnterShipScript::
	applymovement OBJ_EVENT_ID_PLAYER, FastShip1F_PlayerEntersShipMovement
	waitmovement 0
	applymovement 1, FastShip1F_SailorBlocksDoorMovement
	waitmovement 0
	setobjectxyperm 1, 27, 2
	setobjectmovementtype 1, MOVEMENT_TYPE_FACE_DOWN
	delay 60
	playse SE_SELECT
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 7
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	setrespawn HEAL_LOCATION_FAST_SHIP_CABINS_SW_SSW_NW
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
	warp MAP_VERMILION_PORT, 255, 7, 17
	waitstate
	releaseall
	end

FastShip1FSailor1Script_Olivine::
	message FastShip1FSailor1Text_ToOlivine
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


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


FastShip1FSailor1Script_LetThePlayerOut_Call::
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 3
	goto_if_eq FastShip1FSailor1Script_YouAreFacingRight_Call
	compare VAR_RESULT, 2
	goto_if_eq FastShip1FSailor1Script_YouAreFacingLeft_Call
	applymovement 1, FastShip1F_SailorStepAsideMovement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, FastShip1F_PlayerLeavesShipMovement
	waitmovement 0
	return



FastShip1FSailor1Script_YouAreFacingRight_Call::
	applymovement 1, FastShip1F_SailorStepAsideDownMovement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, FastShip1F_PlayerLeavesShipRightMovement
	waitmovement 0
	return

FastShip1FSailor1Script_YouAreFacingLeft_Call::
	applymovement 1, FastShip1F_SailorStepAsideDownMovement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, FastShip1F_PlayerLeavesShipLeftMovement
	waitmovement 0
	return

FastShip1F_PlayerLeavesShipLeftMovement:
	walk_left
	walk_up
	step_end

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



FastShip1F_ObjectEvent::
	lock
	faceplayer
	message FastShip1F_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


FastShip1F_WorriedGrandpaSceneLeft::
	lockall
	setvar VAR_0x8008, 0
FastShip1F_WorriedGrandpaScene::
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
	compare VAR_0x8008, 0
	call_if_eq FastShip1F_GrandpaRunsOut
	compare VAR_0x8008, 1
	call_if_eq FastShip1F_GrandpaRunsOutMiddle
	compare VAR_0x8008, 2
	call_if_eq FastShip1F_GrandpaRunsOutRight
	waitmovement 0
	removeobject 4
	setvar VAR_SCENE_FAST_SHIP_1F, SCENE_FASTSHIP1F_NOOP
	releaseall
	end

FastShip1F_GrandpaRunsOut::
	applymovement 4, FastShip1F_GrandpaRunsOutMovement
	return

FastShip1F_GrandpaRunsOutMiddle::
	applymovement 4, FastShip1F_GrandpaRunsOutMiddleMovement
	return

FastShip1F_GrandpaRunsOutRight::
	applymovement 4, FastShip1F_GrandpaRunsOutRightMovement
	return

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


@ Down a row, along the corridor to the right wing's outer side (11, 10 or 9
@ squares on from the passage's left, middle or right square), and down it.
FastShip1F_GrandpaRunsOutMovement:
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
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

FastShip1F_GrandpaRunsOutMiddleMovement:
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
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

FastShip1F_GrandpaRunsOutRightMovement:
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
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

FastShip1F_WorriedGrandpaSceneMiddle::
	lockall
	setobjectxyperm 4, 22, 8
	setvar VAR_0x8008, 1
	goto FastShip1F_WorriedGrandpaScene

FastShip1F_WorriedGrandpaSceneRight::
	lockall
	setobjectxyperm 4, 23, 8
	setvar VAR_0x8008, 2
	goto FastShip1F_WorriedGrandpaScene
