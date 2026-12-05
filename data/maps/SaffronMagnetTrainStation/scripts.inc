SaffronMagnetTrainStation_MapScripts::
	.byte 0


SaffronMagnetTrainStationTeacherScript::
	msgbox SaffronMagnetTrainStationTeacherScript_Text_0, MSGBOX_NPC
	return


SaffronMagnetTrainStationLassScript::
	msgbox SaffronMagnetTrainStationLassScript_Text_0, MSGBOX_NPC
	return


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
	@ TODO: checkitem PASS
	setvar VAR_RESULT, FALSE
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
	setvar VAR_RESULT, 1
	@ TODO: special MagnetTrain
	@ TODO: newloadmap MAPSETUP_TRAIN
	applymovement OBJ_EVENT_ID_PLAYER, SaffronMagnetTrainStationOfficerScript_MovementBoardTheTrain
	waitmovement 0
	@ TODO: wait 20
	releaseall
	end

SaffronMagnetTrainStationOfficerTrainIsntOperatingText:
	.string "I'm sorry, but the\n"
	.string "MAGNET TRAIN isn't\l"
	.string "operating now.$"

SaffronMagnetTrainStationOfficerAreYouComingOnBoardText:
	.string "We'll soon depart\n"
	.string "for GOLDENROD.\p"
	.string "Are you coming on\n"
	.string "board?$"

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

SaffronMagnetTrainStationOfficerRightThisWayText:
	.string "May I see your\n"
	.string "rail PASS, please?\p"
	.string "OK. Right this\n"
	.string "way, please.$"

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
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	step_end

SaffronMagnetTrainStationOfficerScript_MovementBoardTheTrain:
	face_down
	step_end

SaffronMagnetTrainStationOfficerHopeToSeeYouAgainText:
	.string "We hope to see you\n"
	.string "again.$"

SaffronMagnetTrainStationOfficerYouDontHaveAPassText:
	.string "Sorry, but you\n"
	.string "don't have a PASS.$"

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

SaffronMagnetTrainStationGymGuideText:
	.string "The MAGNET TRAIN\n"
	.string "is a super-modern\p"
	.string "rail liner that\n"
	.string "uses electricity\p"
	.string "and magnets to\n"
	.string "attain incredible\l"
	.string "speed.\p"
	.string "However, if there\n"
	.string "isn't any elec-\l"
	.string "tricity…$"

SaffronMagnetTrainStationGymGuideText_ReturnedMachinePart:
	.string "Whew…\p"
	.string "How many times\n"
	.string "have I gone back\p"
	.string "and forth between\n"
	.string "KANTO and JOHTO?$"

SaffronMagnetTrainStation_Script_ArriveFromGoldenrod::
	lockall
	applymovement 1, SaffronMagnetTrainStationOfficerApproachTrainDoorMovement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, SaffronMagnetTrainStationPlayerLeaveTrainAndEnterStationMovement
	waitmovement 0
	applymovement 1, SaffronMagnetTrainStationOfficerReturnToBoardingGateMovement
	waitmovement 0
	message SaffronMagnetTrainStationOfficerArrivedInSaffronText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronMagnetTrainStationPlayerLeaveTrainAndEnterStationMovement:
	walk_left
	walk_left
	walk_down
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

SaffronMagnetTrainStationOfficerArrivedInSaffronText:
	.string "We have arrived in\n"
	.string "SAFFRON.\p"
	.string "We hope to see you\n"
	.string "again.$"

SaffronMagnetTrainStationTeacherScript_Text_0:
	.string "Before the MAGNET\n"
	.string "TRAIN STATION was\p"
	.string "built, there was a\n"
	.string "house there.\p"
	.string "A little girl\n"
	.string "named COPYCAT used\l"
	.string "to live there.$"

SaffronMagnetTrainStationLassScript_Text_0:
	.string "Hi. Do you have a\n"
	.string "rail PASS? I have\p"
	.string "one. All the peo-\n"
	.string "ple in SAFFRON who\p"
	.string "ride the MAGNET\n"
	.string "TRAIN have PASSES.$"
