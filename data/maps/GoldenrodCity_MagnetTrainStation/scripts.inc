GoldenrodCity_MagnetTrainStation_MapScripts::
	.byte 0


GoldenrodMagnetTrainStationGentlemanScript::
	msgbox GoldenrodMagnetTrainStation_Text_GoldenrodMagnetTrainStationGentlemanText, MSGBOX_NPC
	return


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
	setvar VAR_RESULT, 0
	@ TODO: special MagnetTrain
	call Crystal_EventScript_WarpCheck
	@ TODO: newloadmap MAPSETUP_TRAIN
	applymovement OBJ_EVENT_ID_PLAYER, GoldenrodMagnetTrainStationOfficerScript_MovementBoardTheTrain
	waitmovement 0
	@ TODO: wait 20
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
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	step_end

GoldenrodMagnetTrainStationOfficerScript_MovementBoardTheTrain:
	face_down
	step_end



GoldenrodMagnetTrainStation_Script_ArriveFromSaffron::
	lockall
	applymovement 1, GoldenrodMagnetTrainStationOfficerApproachTrainDoorMovement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, GoldenrodMagnetTrainStationPlayerLeaveTrainAndEnterStationMovement
	waitmovement 0
	applymovement 1, GoldenrodMagnetTrainStationOfficerReturnToBoardingGateMovement
	waitmovement 0
	message GoldenrodMagnetTrainStationOfficerArrivedInGoldenrodText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodMagnetTrainStationPlayerLeaveTrainAndEnterStationMovement:
	walk_left
	walk_left
	walk_down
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
