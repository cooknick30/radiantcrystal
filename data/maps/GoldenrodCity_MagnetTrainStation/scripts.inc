GoldenrodCity_MagnetTrainStation_MapScripts::
	.byte 0


GoldenrodMagnetTrainStationGentlemanScript::
	msgbox GoldenrodMagnetTrainStationGentlemanScript_Text_0, MSGBOX_NPC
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
	@ TODO: checkitem PASS
	setvar VAR_RESULT, FALSE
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
	@ TODO: newloadmap MAPSETUP_TRAIN
	applymovement OBJ_EVENT_ID_PLAYER, GoldenrodMagnetTrainStationOfficerScript_MovementBoardTheTrain
	waitmovement 0
	@ TODO: wait 20
	releaseall
	end

GoldenrodMagnetTrainStationOfficerTheTrainHasntComeInText:
	.string "The train hasn't\n"
	.string "come in…\p"
	.string "I know! I'll carry\n"
	.string "the passengers on\l"
	.string "my back!\p"
	.string "That won't work.$"

GoldenrodMagnetTrainStationOfficerAreYouComingAboardText:
	.string "We'll soon depart\n"
	.string "for SAFFRON.\p"
	.string "Are you coming\n"
	.string "aboard?$"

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

GoldenrodMagnetTrainStationOfficerRightThisWayText:
	.string "May I see your\n"
	.string "rail PASS, please?\p"
	.string "OK. Right this\n"
	.string "way, please.$"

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

GoldenrodMagnetTrainStationOfficerHopeToSeeYouAgainText:
	.string "We hope to see you\n"
	.string "again!$"

GoldenrodMagnetTrainStationOfficerYouDontHaveARailPassText:
	.string "Sorry. You don't\n"
	.string "have a rail PASS.$"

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

GoldenrodMagnetTrainStationOfficerArrivedInGoldenrodText:
	.string "We have arrived in\n"
	.string "GOLDENROD.\p"
	.string "We hope to see you\n"
	.string "again.$"

GoldenrodMagnetTrainStationGentlemanScript_Text_0:
	.string "I'm the PRESIDENT.\p"
	.string "My dream was to\n"
	.string "build a train that\p"
	.string "is faster than any\n"
	.string "POKéMON.\p"
	.string "It really brings\n"
	.string "JOHTO much closer\l"
	.string "to KANTO.$"
