FastShipB1F_MapScripts::
	.byte 0


FastShipB1FSailorScript::
	lock
	faceplayer
	goto_if_set FLAG_FAST_SHIP_FIRST_TIME, FastShipB1FSailorScript_FirstTime
	goto_if_set FLAG_FAST_SHIP_LAZY_SAILOR, FastShipB1FSailorScript_LazySailor
	goto_if_set FLAG_FAST_SHIP_INFORMED_ABOUT_LAZY_SAILOR, FastShipB1FSailorScript_AlreadyInformed
	message FastShipB1FOnDutySailorText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_FAST_SHIP_INFORMED_ABOUT_LAZY_SAILOR
	clearflag FLAG_FAST_SHIP_CABINS_NNW_NNE_NE_SAILOR
	releaseall
	end

FastShipB1FSailorScript_FirstTime::
	message FastShipB1FOnDutySailorDirectionsText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipB1FSailorScript_LazySailor::
	message FastShipB1FOnDutySailorThanksText
	waitmessage
	goto_if_unset FLAG_FAST_SHIP_FOUND_GIRL, FastShipB1FSailorScript_NotFoundGirl
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipB1FSailorScript_AlreadyInformed::
	message FastShipB1FOnDutySailorRefusedText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end




FastShipB1FSailorScript_NotFoundGirl::
	waitbuttonpress
	message FastShipB1FOnDutySailorSawLittleGirlText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



FastShipB1F_TrainerSailorJeff::
	trainerbattle_single TRAINER_SAILOR_JEFF, FastShipB1F_SailorJeffSeenText, FastShipB1F_SailorJeffBeatenText
	goto FastShipB1F_TrainerSailorJeff_Script



FastShipB1F_TrainerSailorJeff_Script::
	message FastShipB1F_SailorJeffAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


FastShipB1F_TrainerPicnickerDebra::
	trainerbattle_single TRAINER_PICNICKER_DEBRA, FastShipB1F_PicnickerDebraSeenText, FastShipB1F_PicnickerDebraBeatenText
	goto FastShipB1F_TrainerPicnickerDebra_Script



FastShipB1F_TrainerPicnickerDebra_Script::
	message FastShipB1F_PicnickerDebraAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


FastShipB1F_TrainerJugglerFritz::
	trainerbattle_single TRAINER_JUGGLER_FRITZ, FastShipB1F_JugglerFritzSeenText, FastShipB1F_JugglerFritzBeatenText
	goto FastShipB1F_TrainerJugglerFritz_Script



FastShipB1F_TrainerJugglerFritz_Script::
	message FastShipB1F_JugglerFritzAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


FastShipB1F_TrainerSailorGarrett::
	trainerbattle_single TRAINER_SAILOR_GARRETT, FastShipB1F_SailorGarrettSeenText, FastShipB1F_SailorGarrettBeatenText
	goto FastShipB1F_TrainerSailorGarrett_Script



FastShipB1F_TrainerSailorGarrett_Script::
	message FastShipB1F_SailorGarrettAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


FastShipB1F_TrainerFisherJonah::
	trainerbattle_single TRAINER_FISHER_JONAH, FastShipB1F_FisherJonahSeenText, FastShipB1F_FisherJonahBeatenText
	goto FastShipB1F_TrainerFisherJonah_Script



FastShipB1F_TrainerFisherJonah_Script::
	message FastShipB1F_FisherJonahAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


FastShipB1F_TrainerBlackbeltWai::
	trainerbattle_single TRAINER_BLACKBELT_WAI, FastShipB1F_BlackbeltWaiSeenText, FastShipB1F_BlackbeltWaiBeatenText
	goto FastShipB1F_TrainerBlackbeltWai_Script



FastShipB1F_TrainerBlackbeltWai_Script::
	message FastShipB1F_BlackbeltWaiAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


FastShipB1F_TrainerSailorKenneth::
	trainerbattle_single TRAINER_SAILOR_KENNETH, FastShipB1F_SailorKennethSeenText, FastShipB1F_SailorKennethBeatenText
	goto FastShipB1F_TrainerSailorKenneth_Script



FastShipB1F_TrainerSailorKenneth_Script::
	message FastShipB1F_SailorKennethAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


FastShipB1F_TrainerTeacherShirley::
	trainerbattle_single TRAINER_TEACHER_SHIRLEY, FastShipB1F_TeacherShirleySeenText, FastShipB1F_TeacherShirleyBeatenText
	goto FastShipB1F_TrainerTeacherShirley_Script



FastShipB1F_TrainerTeacherShirley_Script::
	message FastShipB1F_TeacherShirleyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


FastShipB1F_TrainerSchoolboyNate::
	trainerbattle_single TRAINER_SCHOOLBOY_NATE, FastShipB1F_SchoolboyNateSeenText, FastShipB1F_SchoolboyNateBeatenText
	goto FastShipB1F_TrainerSchoolboyNate_Script



FastShipB1F_TrainerSchoolboyNate_Script::
	message FastShipB1F_SchoolboyNateAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


FastShipB1F_TrainerSchoolboyRicky::
	trainerbattle_single TRAINER_SCHOOLBOY_RICKY, FastShipB1F_SchoolboyRickySeenText, FastShipB1F_SchoolboyRickyBeatenText
	goto FastShipB1F_TrainerSchoolboyRicky_Script



FastShipB1F_TrainerSchoolboyRicky_Script::
	message FastShipB1F_SchoolboyRickyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


FastShipB1FSailorBlocksLeft::
	lockall
	goto_if_set FLAG_FAST_SHIP_B1F_SAILOR_RIGHT, FastShipB1FAlreadyBlocked
	applymovement 2, FastShipB1FSailorBlocksLeftMovement
	waitmovement 0
	setobjectxyperm 1, 30, 6
	clearflag FLAG_FAST_SHIP_B1F_SAILOR_LEFT
	addobject 1
	delay 10
	removeobject 2
	releaseall
	end

FastShipB1FAlreadyBlocked::
	releaseall
	end

FastShipB1FSailorBlocksLeftMovement:
	lock_facing_direction
	walk_fast_left
	unlock_facing_direction
	face_down
	step_end

FastShipB1FSailorBlocksRight::
	lockall
	goto_if_set FLAG_FAST_SHIP_B1F_SAILOR_LEFT, FastShipB1FAlreadyBlocked
	applymovement 1, FastShipB1FSailorBlocksRightMovement
	waitmovement 0
	setobjectxyperm 2, 31, 6
	clearflag FLAG_FAST_SHIP_B1F_SAILOR_RIGHT
	addobject 2
	delay 10
	removeobject 1
	releaseall
	end

FastShipB1FSailorBlocksRightMovement:
	lock_facing_direction
	walk_fast_right
	unlock_facing_direction
	face_down
	step_end

FastShipB1FTrashcan::
	lockall
	goto Crystal_Std_TrashCanScript
