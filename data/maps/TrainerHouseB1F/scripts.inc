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

TrainerHouseB1F_ObjectEventText:
	.string "Object event$"

TrainerHouseB1F_TrainerName_CAL2:
	.string "CAL$"

TrainerHouseB1F_TrainerHouseReceptionistScript::
	lockall
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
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

TrainerHouseB1FIntroText:
	.string "Hi. Welcome to our\n"
	.string "TRAINING HALL.\p"
	.string "You may battle a\n"
	.string "trainer once per\l"
	.string "day.$"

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

TrainerHouseB1FSecondChallengeDeniedText:
	.string "I'm sorry.\n"
	.string "This would be your\p"
	.string "second time today.\n"
	.string "You're permitted\p"
	.string "to enter just once\n"
	.string "a day.$"

TrainerHouseB1F_Movement_TrainerHouseTurnBack:
	walk_right
	face_left
	step_end

TrainerHouseB1FYourOpponentIsText:
	.string "{STR_VAR_1} is your\n"
	.string "opponent today.$"

TrainerHouseB1FAskWantToBattleText:
	.string "Would you like to\n"
	.string "battle?$"

TrainerHouseB1F_TrainerHouseReceptionistScript_Declined::
	message TrainerHouseB1FPleaseComeAgainText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, TrainerHouseB1F_Movement_TrainerHouseTurnBack
	waitmovement 0
	releaseall
	end

TrainerHouseB1FGoRightInText:
	.string "Please go right\n"
	.string "through.\p"
	.string "You may begin\n"
	.string "right away.$"

TrainerHouseB1F_Movement_EnterTrainerHouseBattleRoom:
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	face_right
	step_end

TrainerHouseB1FCalBeforeText:
	.string "I traveled out\n"
	.string "here just so I\l"
	.string "could battle you.$"

TrainerHouseB1F_TrainerHouseReceptionistScript_NoSpecialBattle::
	setvar VAR_LAST_TALKED, 2
	trainerbattle_no_intro TRAINER_CAL_CAL_3, TrainerHouseB1FCalBeatenText
	goto TrainerHouseB1F_TrainerHouseReceptionistScript_End

TrainerHouseB1FCalBeatenText:
	.string "I lost…\n"
	.string "Darn…$"

TrainerHouseB1F_TrainerHouseReceptionistScript_End::
	applymovement OBJ_EVENT_ID_PLAYER, TrainerHouseB1F_Movement_ExitTrainerHouseBattleRoom
	waitmovement 0
	releaseall
	end

TrainerHouseB1FPleaseComeAgainText:
	.string "Sorry. Only those\n"
	.string "trainers who will\p"
	.string "be battling are\n"
	.string "allowed to go in.$"

TrainerHouseB1F_Movement_ExitTrainerHouseBattleRoom:
	walk_up
	walk_up
	walk_up
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	step_end
