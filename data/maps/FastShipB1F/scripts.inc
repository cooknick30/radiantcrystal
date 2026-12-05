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

FastShipB1FOnDutySailorText:
	.string "Hey, kid. Could I\n"
	.string "get you to look\l"
	.string "for my buddy?\p"
	.string "He's goofing off\n"
	.string "somewhere, that\l"
	.string "lazy bum!\p"
	.string "I want to go find\n"
	.string "him, but I'm on\l"
	.string "duty right now.$"

FastShipB1FOnDutySailorDirectionsText:
	.string "The dining room is\n"
	.string "up ahead.\p"
	.string "The stairs at the\n"
	.string "end lead to the\l"
	.string "CAPTAIN's cabin.$"

FastShipB1FOnDutySailorThanksText:
	.string "Thanks, kid!\n"
	.string "I chewed him out\p"
	.string "good so he'll quit\n"
	.string "slacking off!$"

FastShipB1FSailorScript_NotFoundGirl::
	waitbuttonpress
	message FastShipB1FOnDutySailorSawLittleGirlText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipB1FOnDutySailorRefusedText:
	.string "Oh, gee…\p"
	.string "The CAPTAIN will\n"
	.string "be furious…$"

FastShipB1FOnDutySailorSawLittleGirlText:
	.string "A little girl?\p"
	.string "I may have seen\n"
	.string "her go by here.$"

FastShipB1F_TrainerSailorJeff::
	trainerbattle_single TRAINER_SAILOR_JEFF, FastShipB1F_SailorJeffSeenText, FastShipB1F_SailorJeffBeatenText
	goto FastShipB1F_TrainerSailorJeff_Script

FastShipB1F_SailorJeffSeenText:
	.string "Nothing beats a\n"
	.string "battle when I'm\l"
	.string "on my break.$"

FastShipB1F_SailorJeffBeatenText:
	.string "Win or lose, my\n"
	.string "break's over!$"

FastShipB1F_TrainerSailorJeff_Script::
	message FastShipB1F_SailorJeffAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipB1F_SailorJeffAfterBattleText:
	.string "I guess I can't\n"
	.string "win if I don't get\l"
	.string "serious.$"

FastShipB1F_TrainerPicnickerDebra::
	trainerbattle_single TRAINER_PICNICKER_DEBRA, FastShipB1F_PicnickerDebraSeenText, FastShipB1F_PicnickerDebraBeatenText
	goto FastShipB1F_TrainerPicnickerDebra_Script

FastShipB1F_PicnickerDebraSeenText:
	.string "I'm so bored.\n"
	.string "Want to battle?$"

FastShipB1F_PicnickerDebraBeatenText:
	.string "Yow! You're too\n"
	.string "strong!$"

FastShipB1F_TrainerPicnickerDebra_Script::
	message FastShipB1F_PicnickerDebraAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipB1F_PicnickerDebraAfterBattleText:
	.string "SAFFRON, CELADON…\n"
	.string "I hear there are\p"
	.string "many big cities\n"
	.string "in KANTO.$"

FastShipB1F_TrainerJugglerFritz::
	trainerbattle_single TRAINER_JUGGLER_FRITZ, FastShipB1F_JugglerFritzSeenText, FastShipB1F_JugglerFritzBeatenText
	goto FastShipB1F_TrainerJugglerFritz_Script

FastShipB1F_JugglerFritzSeenText:
	.string "Urrf…\n"
	.string "I'm seasick!$"

FastShipB1F_JugglerFritzBeatenText:
	.string "I can't move any-\n"
	.string "more…$"

FastShipB1F_TrainerJugglerFritz_Script::
	message FastShipB1F_JugglerFritzAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipB1F_JugglerFritzAfterBattleText:
	.string "No more ships for\n"
	.string "me. Next time,\p"
	.string "I'm taking the\n"
	.string "MAGNET TRAIN.$"

FastShipB1F_TrainerSailorGarrett::
	trainerbattle_single TRAINER_SAILOR_GARRETT, FastShipB1F_SailorGarrettSeenText, FastShipB1F_SailorGarrettBeatenText
	goto FastShipB1F_TrainerSailorGarrett_Script

FastShipB1F_SailorGarrettSeenText:
	.string "This is where we\n"
	.string "sailors work!$"

FastShipB1F_SailorGarrettBeatenText:
	.string "I lost on my home\n"
	.string "field…$"

FastShipB1F_TrainerSailorGarrett_Script::
	message FastShipB1F_SailorGarrettAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipB1F_SailorGarrettAfterBattleText:
	.string "We get different\n"
	.string "passengers from\p"
	.string "VERMILION CITY to\n"
	.string "OLIVINE CITY.$"

FastShipB1F_TrainerFisherJonah::
	trainerbattle_single TRAINER_FISHER_JONAH, FastShipB1F_FisherJonahSeenText, FastShipB1F_FisherJonahBeatenText
	goto FastShipB1F_TrainerFisherJonah_Script

FastShipB1F_FisherJonahSeenText:
	.string "Even though we're\n"
	.string "out on the sea, I\l"
	.string "can't fish!\p"
	.string "This is boring!\n"
	.string "Let's battle!$"

FastShipB1F_FisherJonahBeatenText:
	.string "I… I'm not bored\n"
	.string "anymore…$"

FastShipB1F_TrainerFisherJonah_Script::
	message FastShipB1F_FisherJonahAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipB1F_FisherJonahAfterBattleText:
	.string "I plan to fish off\n"
	.string "VERMILION's pier.$"

FastShipB1F_TrainerBlackbeltWai::
	trainerbattle_single TRAINER_BLACKBELT_WAI, FastShipB1F_BlackbeltWaiSeenText, FastShipB1F_BlackbeltWaiBeatenText
	goto FastShipB1F_TrainerBlackbeltWai_Script

FastShipB1F_BlackbeltWaiSeenText:
	.string "I'm building up my\n"
	.string "legs by bracing\p"
	.string "against the ship's\n"
	.string "rocking!$"

FastShipB1F_BlackbeltWaiBeatenText:
	.string "Rocked and rolled\n"
	.string "over!$"

FastShipB1F_TrainerBlackbeltWai_Script::
	message FastShipB1F_BlackbeltWaiAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipB1F_BlackbeltWaiAfterBattleText:
	.string "I couldn't find\n"
	.string "the KARATE KING in\l"
	.string "JOHTO.\p"
	.string "He's supposed to\n"
	.string "be training in a\l"
	.string "cave somewhere.$"

FastShipB1F_TrainerSailorKenneth::
	trainerbattle_single TRAINER_SAILOR_KENNETH, FastShipB1F_SailorKennethSeenText, FastShipB1F_SailorKennethBeatenText
	goto FastShipB1F_TrainerSailorKenneth_Script

FastShipB1F_SailorKennethSeenText:
	.string "I'm a sailor man!\p"
	.string "But I'm training\n"
	.string "POKéMON, so I can\l"
	.string "become the CHAMP!$"

FastShipB1F_SailorKennethBeatenText:
	.string "My lack of train-\n"
	.string "ing is obvious…$"

FastShipB1F_TrainerSailorKenneth_Script::
	message FastShipB1F_SailorKennethAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipB1F_SailorKennethAfterBattleText:
	.string "Eight BADGES!\n"
	.string "They must prove\p"
	.string "that you've beaten\n"
	.string "GYM LEADERS.\p"
	.string "No wonder you're\n"
	.string "so good!$"

FastShipB1F_TrainerTeacherShirley::
	trainerbattle_single TRAINER_TEACHER_SHIRLEY, FastShipB1F_TeacherShirleySeenText, FastShipB1F_TeacherShirleyBeatenText
	goto FastShipB1F_TrainerTeacherShirley_Script

FastShipB1F_TeacherShirleySeenText:
	.string "Don't lay a finger\n"
	.string "on my students!$"

FastShipB1F_TeacherShirleyBeatenText:
	.string "Aaack!$"

FastShipB1F_TrainerTeacherShirley_Script::
	message FastShipB1F_TeacherShirleyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipB1F_TeacherShirleyAfterBattleText:
	.string "We're on a field\n"
	.string "trip to the RUINS\l"
	.string "outside VIOLET.$"

FastShipB1F_TrainerSchoolboyNate::
	trainerbattle_single TRAINER_SCHOOLBOY_NATE, FastShipB1F_SchoolboyNateSeenText, FastShipB1F_SchoolboyNateBeatenText
	goto FastShipB1F_TrainerSchoolboyNate_Script

FastShipB1F_SchoolboyNateSeenText:
	.string "Do you know the\n"
	.string "RUINS OF ALPH?$"

FastShipB1F_SchoolboyNateBeatenText:
	.string "Yaargh!$"

FastShipB1F_TrainerSchoolboyNate_Script::
	message FastShipB1F_SchoolboyNateAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipB1F_SchoolboyNateAfterBattleText:
	.string "Radios pick up\n"
	.string "strange signals\l"
	.string "inside the RUINS.$"

FastShipB1F_TrainerSchoolboyRicky::
	trainerbattle_single TRAINER_SCHOOLBOY_RICKY, FastShipB1F_SchoolboyRickySeenText, FastShipB1F_SchoolboyRickyBeatenText
	goto FastShipB1F_TrainerSchoolboyRicky_Script

FastShipB1F_SchoolboyRickySeenText:
	.string "There are some odd\n"
	.string "stone panels in\l"
	.string "the RUINS OF ALPH.$"

FastShipB1F_SchoolboyRickyBeatenText:
	.string "I was done in!$"

FastShipB1F_TrainerSchoolboyRicky_Script::
	message FastShipB1F_SchoolboyRickyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipB1F_SchoolboyRickyAfterBattleText:
	.string "I read that there\n"
	.string "are four of those\l"
	.string "stone panels.$"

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
