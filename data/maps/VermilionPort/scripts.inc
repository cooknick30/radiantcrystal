VermilionPort_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VermilionPortFlypointCallback_Callback
	map_script MAP_SCRIPT_ON_FRAME_TABLE, VermilionPort_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

VermilionPort_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_VERMILION_PORT, SCENE_VERMILIONPORT_LEAVE_SHIP, VermilionPortLeaveShipScene
	.2byte 0


VermilionPortLeaveShipScene::
	lockall
	goto VermilionPortLeaveShipScript

VermilionPortLeaveShipScript::
	applymovement OBJ_EVENT_ID_PLAYER, VermilionPortLeaveFastShipMovement
	waitmovement 0
	clearflag FLAG_VERMILION_PORT_SAILOR_AT_GANGWAY
	addobject 1
	setvar VAR_SCENE_VERMILION_PORT, SCENE_VERMILIONPORT_ASK_ENTER_SHIP
	setflag FLAG_FAST_SHIP_CABINS_SE_SSE_CAPTAINS_CABIN_TWIN_1
	setflag FLAG_FAST_SHIP_CABINS_SE_SSE_GENTLEMAN
	setflag FLAG_FAST_SHIP_PASSENGERS_FIRST_TRIP
	clearflag FLAG_OLIVINE_PORT_PASSAGE_POKEFAN_M
	setflag FLAG_FAST_SHIP_FIRST_TIME
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1
	setrespawn HEAL_LOCATION_VERMILION_CITY
	releaseall
	end

VermilionPortLeaveFastShipMovement:
	walk_up
	step_end

VermilionPortFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_VERMILION
	end

VermilionPortSailorAtGangwayScript::
	lock
	faceplayer
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, VermilionPortAlreadyRodeScript
	message VermilionPortDepartingText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 1, DIR_SOUTH
	delay 20
	playse SE_EXIT
	removeobject 1
	waitse
	applymovement OBJ_EVENT_ID_PLAYER, VermilionPortEnterFastShipMovement
	waitmovement 0
	playse SE_EXIT
	fadescreen FADE_TO_WHITE
	waitse
	setflag FLAG_FAST_SHIP_PASSENGERS_EASTBOUND
	clearflag FLAG_FAST_SHIP_PASSENGERS_WESTBOUND
	cleartrainerflag TRAINER_POKEMANIAC_ETHAN
	cleartrainerflag TRAINER_BURGLAR_COREY
	cleartrainerflag TRAINER_BUG_CATCHER_KEN
	cleartrainerflag TRAINER_GUITARIST_CLYDE
	cleartrainerflag TRAINER_POKEFAN_M_JEREMY
	cleartrainerflag TRAINER_POKEFAN_F_GEORGIA
	cleartrainerflag TRAINER_SAILOR_KENNETH
	cleartrainerflag TRAINER_TEACHER_SHIRLEY
	cleartrainerflag TRAINER_SCHOOLBOY_NATE
	cleartrainerflag TRAINER_SCHOOLBOY_RICKY
	setflag FLAG_FAST_SHIP_DESTINATION_OLIVINE
	clearflag FLAG_VERMILION_PORT_SAILOR_AT_GANGWAY
	addobject 1
	setvar VAR_SCENE_FAST_SHIP_1F, SCENE_FASTSHIP1F_ENTER_SHIP
	warp MAP_FAST_SHIP_1F, 255, 25, 1
	waitstate
	releaseall
	end

VermilionPortAlreadyRodeScript::
	message VermilionPortCantBoardText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


VermilionPortEnterFastShipMovement:
	walk_down
	step_end


VermilionPortSailorScript::
	lock
	faceplayer
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, VermilionPortAlreadyRodeScript
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 1
	goto_if_eq VermilionPortSailorScript_NextShipWednesday
	compare VAR_RESULT, 2
	goto_if_eq VermilionPortSailorScript_NextShipWednesday
	compare VAR_RESULT, 4
	goto_if_eq VermilionPortSailorScript_NextShipSunday
	compare VAR_RESULT, 5
	goto_if_eq VermilionPortSailorScript_NextShipSunday
	compare VAR_RESULT, 6
	goto_if_eq VermilionPortSailorScript_NextShipSunday
	message VermilionPortAskBoardingText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq VermilionPortNotRidingScript
	message VermilionPortAskTicketText
	waitmessage
	waitbuttonpress
	checkitem ITEM_S_S_TICKET, 1
	compare VAR_RESULT, FALSE
	goto_if_eq VermilionPortSailorScript_NoTicket
	message VermilionPortSSTicketText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2
	applymovement OBJ_EVENT_ID_PLAYER, VermilionPortApproachFastShipRightMovement
	waitmovement 0
	goto VermilionPortSailorAtGangwayScript

VermilionPortSailorScript_NextShipWednesday::
	message VermilionPortSailWednesdayText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

VermilionPortSailorScript_NextShipSunday::
	message VermilionPortSailSundayText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


VermilionPortNotRidingScript::
	message VermilionPortComeAgainText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


VermilionPortSailorScript_NoTicket::
	message VermilionPortNoTicketText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


VermilionPortApproachFastShipRightMovement:
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end





VermilionPortSuperNerdScript::
	lock
	faceplayer
	message VermilionPortSuperNerdText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


VermilionPortWalkUpToShipScript::
	lockall
	turnobject 2, DIR_EAST
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, VermilionPortWalkUpToShipScript_skip
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2, VermilionPortWalkUpToShipScript_skip
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 1
	goto_if_eq VermilionPortWalkUpToShipScript_NextShipWednesday
	compare VAR_RESULT, 2
	goto_if_eq VermilionPortWalkUpToShipScript_NextShipWednesday
	compare VAR_RESULT, 4
	goto_if_eq VermilionPortWalkUpToShipScript_NextShipSunday
	compare VAR_RESULT, 5
	goto_if_eq VermilionPortWalkUpToShipScript_NextShipSunday
	compare VAR_RESULT, 6
	goto_if_eq VermilionPortWalkUpToShipScript_NextShipSunday
	message VermilionPortAskBoardingText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq VermilionPortNotRidingMoveAwayScript
	message VermilionPortAskTicketText
	waitmessage
	waitbuttonpress
	checkitem ITEM_S_S_TICKET, 1
	compare VAR_RESULT, FALSE
	goto_if_eq VermilionPortWalkUpToShipScript_NoTicket
	message VermilionPortSSTicketText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2
	applymovement OBJ_EVENT_ID_PLAYER, VermilionPortApproachFastShipMovement
	waitmovement 0
	goto VermilionPortSailorAtGangwayScript

VermilionPortWalkUpToShipScript_skip::
	releaseall
	end

VermilionPortWalkUpToShipScript_NextShipWednesday::
	message VermilionPortSailWednesdayText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, VermilionPortCannotEnterFastShipMovement
	waitmovement 0
	releaseall
	end

VermilionPortWalkUpToShipScript_NextShipSunday::
	message VermilionPortSailSundayText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, VermilionPortCannotEnterFastShipMovement
	waitmovement 0
	releaseall
	end

VermilionPortNotRidingMoveAwayScript::
	message VermilionPortComeAgainText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, VermilionPortCannotEnterFastShipMovement
	waitmovement 0
	releaseall
	end

VermilionPortWalkUpToShipScript_NoTicket::
	message VermilionPortNoTicketText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, VermilionPortCannotEnterFastShipMovement
	waitmovement 0
	releaseall
	end

VermilionPortApproachFastShipMovement:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

VermilionPortCannotEnterFastShipMovement:
	walk_right
	face_left
	step_end
