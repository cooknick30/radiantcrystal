SaffronMagnetTrainStation_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SaffronMagnetTrainStation_OnTransition
	.byte 0


SaffronMagnetTrainStationTeacherScript::
	msgbox SaffronMagnetTrainStation_Text_SaffronMagnetTrainStationTeacherText, MSGBOX_NPC
	return


SaffronMagnetTrainStationLassScript::
	msgbox SaffronMagnetTrainStation_Text_SaffronMagnetTrainStationLassText, MSGBOX_NPC
	return


@ The train's one door is the square above the passage. A passenger coming in
@ finds the officer waiting beside it: the other station's officer has set
@ this station's scene before the train left.
SaffronMagnetTrainStation_OnTransition::
	compare VAR_SCENE_SAFFRON_MAGNET_TRAIN_STATION, SCENE_SAFFRONMAGNETTRAINSTATION_ARRIVING
	goto_if_ne SaffronMagnetTrainStation_OnTransition_End
	setobjectxyperm 1, 9, 4
	setobjectmovementtype 1, MOVEMENT_TYPE_FACE_LEFT
SaffronMagnetTrainStation_OnTransition_End::
	end

SaffronMagnetTrainStationOfficerScript::
	lock
	faceplayer
	goto_if_set FLAG_RESTORED_POWER_TO_KANTO, SaffronMagnetTrainStationOfficerScript_MagnetTrainToGoldenrod
	message SaffronMagnetTrainStationOfficerTrainIsntOperatingText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronMagnetTrainStationOfficerScript_MagnetTrainToGoldenrod::
	message SaffronMagnetTrainStationOfficerAreYouComingOnBoardText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq SaffronMagnetTrainStationOfficerScript_DecidedNotToRide
	checkitem ITEM_PASS, 1
	compare VAR_RESULT, FALSE
	goto_if_eq SaffronMagnetTrainStationOfficerScript_PassNotInBag
	message SaffronMagnetTrainStationOfficerRightThisWayText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 1, SaffronMagnetTrainStationOfficerApproachTrainDoorMovement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, SaffronMagnetTrainStationPlayerApproachAndEnterTrainMovement
	waitmovement 0
	setvar VAR_SCENE_GOLDENROD_MAGNET_TRAIN_STATION, SCENE_GOLDENRODMAGNETTRAINSTATION_ARRIVING
	setvar VAR_RESULT, 1
	call Crystal_EventScript_MagnetTrain
	call Crystal_EventScript_WarpCheck
	end
	applymovement OBJ_EVENT_ID_PLAYER, SaffronMagnetTrainStationOfficerScript_MovementBoardTheTrain
	waitmovement 0
	delay 120
	releaseall
	end



SaffronMagnetTrainStationOfficerScript_DecidedNotToRide::
	message SaffronMagnetTrainStationOfficerHopeToSeeYouAgainText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronMagnetTrainStationOfficerScript_PassNotInBag::
	message SaffronMagnetTrainStationOfficerYouDontHaveAPassText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


SaffronMagnetTrainStationOfficerApproachTrainDoorMovement:
	walk_up
	walk_up
	walk_right
	face_left
	step_end

SaffronMagnetTrainStationPlayerApproachAndEnterTrainMovement:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

SaffronMagnetTrainStationOfficerScript_MovementBoardTheTrain:
	face_down
	step_end



SaffronMagnetTrainStationGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_MACHINE_PART, SaffronMagnetTrainStationGymGuideScript_ReturnedMachinePart
	message SaffronMagnetTrainStationGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronMagnetTrainStationGymGuideScript_ReturnedMachinePart::
	message SaffronMagnetTrainStationGymGuideText_ReturnedMachinePart
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



SaffronMagnetTrainStation_Script_ArriveFromGoldenrod::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, SaffronMagnetTrainStationPlayerLeaveTrainAndEnterStationMovement
	waitmovement 0
	applymovement 1, SaffronMagnetTrainStationOfficerReturnToBoardingGateMovement
	waitmovement 0
	setvar VAR_SCENE_SAFFRON_MAGNET_TRAIN_STATION, SCENE_SAFFRONMAGNETTRAINSTATION_ARRIVE_FROM_GOLDENROD
	setobjectxyperm 1, 8, 6
	setobjectmovementtype 1, MOVEMENT_TYPE_FACE_DOWN
	message SaffronMagnetTrainStationOfficerArrivedInSaffronText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronMagnetTrainStationPlayerLeaveTrainAndEnterStationMovement:
	walk_down
	walk_down
	walk_down
	face_up
	step_end

SaffronMagnetTrainStationOfficerReturnToBoardingGateMovement:
	walk_left
	walk_down
	walk_down
	step_end
