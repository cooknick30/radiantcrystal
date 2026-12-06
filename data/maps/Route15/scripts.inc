Route15_MapScripts::
	.byte 0


Route15PPUp::
	finditem ITEM_PP_UP
	return


Route15Sign::
	msgbox Route15_Text_Route15SignText, MSGBOX_SIGN
	return


Route15_TrainerSchoolboyKipp::
	trainerbattle_single TRAINER_SCHOOLBOY_KIPP, Route15_SchoolboyKippSeenText, Route15_SchoolboyKippBeatenText
	goto Route15_TrainerSchoolboyKipp_Script



Route15_TrainerSchoolboyKipp_Script::
	message Route15_SchoolboyKippAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route15_TrainerSchoolboyTommy::
	trainerbattle_single TRAINER_SCHOOLBOY_TOMMY, Route15_SchoolboyTommySeenText, Route15_SchoolboyTommyBeatenText
	goto Route15_TrainerSchoolboyTommy_Script



Route15_TrainerSchoolboyTommy_Script::
	message Route15_SchoolboyTommyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route15_TrainerSchoolboyJohnny::
	trainerbattle_single TRAINER_SCHOOLBOY_JOHNNY, Route15_SchoolboyJohnnySeenText, Route15_SchoolboyJohnnyBeatenText
	goto Route15_TrainerSchoolboyJohnny_Script



Route15_TrainerSchoolboyJohnny_Script::
	message Route15_SchoolboyJohnnyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route15_TrainerSchoolboyBilly::
	trainerbattle_single TRAINER_SCHOOLBOY_BILLY, Route15_SchoolboyBillySeenText, Route15_SchoolboyBillyBeatenText
	goto Route15_TrainerSchoolboyBilly_Script



Route15_TrainerSchoolboyBilly_Script::
	message Route15_SchoolboyBillyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route15_TrainerTeacherColette::
	trainerbattle_single TRAINER_TEACHER_COLETTE, Route15_TeacherColetteSeenText, Route15_TeacherColetteBeatenText
	goto Route15_TrainerTeacherColette_Script



Route15_TrainerTeacherColette_Script::
	message Route15_TeacherColetteAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route15_TrainerTeacherHillary::
	trainerbattle_single TRAINER_TEACHER_HILLARY, Route15_TeacherHillarySeenText, Route15_TeacherHillaryBeatenText
	goto Route15_TrainerTeacherHillary_Script



Route15_TrainerTeacherHillary_Script::
	message Route15_TeacherHillaryAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
