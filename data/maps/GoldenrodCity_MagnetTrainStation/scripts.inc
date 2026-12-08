GoldenrodCity_MagnetTrainStation_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodMagnetTrainStation_OnTransition
	.byte 0


GoldenrodMagnetTrainStationGentlemanScript::
	msgbox GoldenrodMagnetTrainStation_Text_GoldenrodMagnetTrainStationGentlemanText, MSGBOX_NPC
	return


@ The train's one door is the square above the passage. A passenger coming in
@ finds the officer waiting beside it: the other station's officer has set
@ this station's scene before the train left.
GoldenrodMagnetTrainStation_OnTransition::
	compare VAR_SCENE_GOLDENROD_MAGNET_TRAIN_STATION, SCENE_GOLDENRODMAGNETTRAINSTATION_ARRIVING
	goto_if_ne GoldenrodMagnetTrainStation_OnTransition_End
	setobjectxyperm 1, 9, 4
	setobjectmovementtype 1, MOVEMENT_TYPE_FACE_LEFT
GoldenrodMagnetTrainStation_OnTransition_End::
	end

GoldenrodMagnetTrainStationOfficerScript::
	lock
	faceplayer
	goto_if_set FLAG_RESTORED_POWER_TO_KANTO, GoldenrodMagnetTrainStationOfficerScript_MagnetTrainToSaffron
	message GoldenrodMagnetTrainStationOfficerTheTrainHasntComeInText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodMagnetTrainStationOfficerScript_MagnetTrainToSaffron::
	message GoldenrodMagnetTrainStationOfficerAreYouComingAboardText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodMagnetTrainStationOfficerScript_DecidedNotToRide
	checkitem ITEM_PASS, 1
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodMagnetTrainStationOfficerScript_PassNotInBag
	message GoldenrodMagnetTrainStationOfficerRightThisWayText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 1, GoldenrodMagnetTrainStationOfficerApproachTrainDoorMovement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, GoldenrodMagnetTrainStationPlayerApproachAndEnterTrainMovement
	waitmovement 0
	setvar VAR_SCENE_SAFFRON_MAGNET_TRAIN_STATION, SCENE_SAFFRONMAGNETTRAINSTATION_ARRIVING
	setvar VAR_RESULT, 0
	call Crystal_EventScript_MagnetTrain
	call Crystal_EventScript_WarpCheck
	end
	applymovement OBJ_EVENT_ID_PLAYER, GoldenrodMagnetTrainStationOfficerScript_MovementBoardTheTrain
	waitmovement 0
	delay 120
	releaseall
	end



GoldenrodMagnetTrainStationOfficerScript_DecidedNotToRide::
	message GoldenrodMagnetTrainStationOfficerHopeToSeeYouAgainText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodMagnetTrainStationOfficerScript_PassNotInBag::
	message GoldenrodMagnetTrainStationOfficerYouDontHaveARailPassText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


GoldenrodMagnetTrainStationOfficerApproachTrainDoorMovement:
	walk_up
	walk_up
	walk_right
	face_left
	step_end

GoldenrodMagnetTrainStationPlayerApproachAndEnterTrainMovement:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

GoldenrodMagnetTrainStationOfficerScript_MovementBoardTheTrain:
	face_down
	step_end



GoldenrodMagnetTrainStation_Script_ArriveFromSaffron::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, GoldenrodMagnetTrainStationPlayerLeaveTrainAndEnterStationMovement
	waitmovement 0
	applymovement 1, GoldenrodMagnetTrainStationOfficerReturnToBoardingGateMovement
	waitmovement 0
	setvar VAR_SCENE_GOLDENROD_MAGNET_TRAIN_STATION, SCENE_GOLDENRODMAGNETTRAINSTATION_ARRIVE_FROM_SAFFRON
	setobjectxyperm 1, 8, 6
	setobjectmovementtype 1, MOVEMENT_TYPE_FACE_DOWN
	message GoldenrodMagnetTrainStationOfficerArrivedInGoldenrodText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodMagnetTrainStationPlayerLeaveTrainAndEnterStationMovement:
	walk_down
	walk_down
	walk_down
	face_up
	step_end

GoldenrodMagnetTrainStationOfficerReturnToBoardingGateMovement:
	walk_left
	walk_down
	walk_down
	step_end
