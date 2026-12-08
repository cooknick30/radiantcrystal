TrainerHouseB1F_MapScripts::
	.byte 0


TrainerHouseB1F_ObjectEvent::
	lock
	faceplayer
	message TrainerHouseB1F_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


TrainerHouseB1F_TrainerName_CAL2:
	.string "CAL$"

TrainerHouseB1F_TrainerHouseReceptionistScript::
	lockall
	@ from either square beside the stairs' foot: back onto it, facing the receptionist
	getplayerxy VAR_0x8004, VAR_0x8005
	compare VAR_0x8004, 2
	call_if_eq TrainerHouseB1F_BackToStairsFromLeft
	compare VAR_0x8005, 3
	call_if_eq TrainerHouseB1F_BackToStairsFromBelow
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	goto_if_set FLAG_ENGINE_FOUGHT_IN_TRAINER_HALL_TODAY, TrainerHouseB1F_TrainerHouseReceptionistScript_FoughtTooManyTimes
	message TrainerHouseB1FIntroText
	waitmessage
	waitbuttonpress
	@ TODO: special TrainerHouse
	goto_if_unset FLAG_ENGINE_FOUGHT_IN_TRAINER_HALL_TODAY, TrainerHouseB1F_TrainerHouseReceptionistScript_GetCal3Name
	bufferstring 0, TrainerHouseB1F_TrainerName_CAL2
	goto TrainerHouseB1F_TrainerHouseReceptionistScript_GotName

TrainerHouseB1F_TrainerHouseReceptionistScript_FoughtTooManyTimes::
	message TrainerHouseB1FSecondChallengeDeniedText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, TrainerHouseB1F_Movement_TrainerHouseTurnBack
	waitmovement 0
	releaseall
	end


TrainerHouseB1F_TrainerName_CAL3:
	.string "CAL$"

TrainerHouseB1F_TrainerHouseReceptionistScript_GetCal3Name::
	bufferstring 0, TrainerHouseB1F_TrainerName_CAL3
	goto TrainerHouseB1F_TrainerHouseReceptionistScript_GotName

TrainerHouseB1F_TrainerHouseReceptionistScript_GotName::
	message TrainerHouseB1FYourOpponentIsText
	waitmessage
	waitbuttonpress
	message TrainerHouseB1FAskWantToBattleText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq TrainerHouseB1F_TrainerHouseReceptionistScript_Declined
	setflag FLAG_ENGINE_FOUGHT_IN_TRAINER_HALL_TODAY
	message TrainerHouseB1FGoRightInText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, TrainerHouseB1F_Movement_EnterTrainerHouseBattleRoom
	waitmovement 0
	message TrainerHouseB1FCalBeforeText
	waitmessage
	waitbuttonpress
	closemessage
	@ TODO: special TrainerHouse
	compare VAR_RESULT, FALSE
	goto_if_eq TrainerHouseB1F_TrainerHouseReceptionistScript_NoSpecialBattle
	setvar VAR_LAST_TALKED, 2
	trainerbattle_no_intro TRAINER_CAL_CAL_2, TrainerHouseB1FCalBeatenText
	compare VAR_RESULT, FALSE
	goto_if_eq TrainerHouseB1F_TrainerHouseReceptionistScript_End
	goto TrainerHouseB1F_TrainerHouseReceptionistScript_NoSpecialBattle


TrainerHouseB1F_Movement_TrainerHouseTurnBack:
	face_down
	step_end

TrainerHouseB1F_BackToStairsFromLeft::
	applymovement OBJ_EVENT_ID_PLAYER, TrainerHouseB1F_Movement_StepRight
	waitmovement 0
	return

TrainerHouseB1F_BackToStairsFromBelow::
	applymovement OBJ_EVENT_ID_PLAYER, TrainerHouseB1F_Movement_StepUp
	waitmovement 0
	return

TrainerHouseB1F_Movement_StepRight:
	walk_right
	step_end

TrainerHouseB1F_Movement_StepUp:
	walk_up
	step_end



TrainerHouseB1F_TrainerHouseReceptionistScript_Declined::
	message TrainerHouseB1FPleaseComeAgainText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, TrainerHouseB1F_Movement_TrainerHouseTurnBack
	waitmovement 0
	releaseall
	end


TrainerHouseB1F_Movement_EnterTrainerHouseBattleRoom:
	walk_down
	walk_down
	walk_down
	walk_right
	face_right
	step_end


TrainerHouseB1F_TrainerHouseReceptionistScript_NoSpecialBattle::
	setvar VAR_LAST_TALKED, 2
	trainerbattle_no_intro TRAINER_CAL_CAL_3, TrainerHouseB1FCalBeatenText
	goto TrainerHouseB1F_TrainerHouseReceptionistScript_End


TrainerHouseB1F_TrainerHouseReceptionistScript_End::
	applymovement OBJ_EVENT_ID_PLAYER, TrainerHouseB1F_Movement_ExitTrainerHouseBattleRoom
	waitmovement 0
	releaseall
	end


TrainerHouseB1F_Movement_ExitTrainerHouseBattleRoom:
	walk_left
	walk_up
	walk_up
	walk_up
	step_end
