Route15_MapScripts::
	.byte 0


Route15PPUp::
	finditem ITEM_PP_UP
	return


Route15Sign::
	msgbox Route15Sign_Text_0, MSGBOX_SIGN
	return


Route15_TrainerSchoolboyKipp::
	trainerbattle_single TRAINER_SCHOOLBOY_KIPP, Route15_SchoolboyKippSeenText, Route15_SchoolboyKippBeatenText
	goto Route15_TrainerSchoolboyKipp_Script

Route15_SchoolboyKippSeenText:
	.string "Hang on. I have to\n"
	.string "phone my mom.$"

Route15_SchoolboyKippBeatenText:
	.string "Sorry, Mom!\n"
	.string "I was beaten!$"

Route15_TrainerSchoolboyKipp_Script::
	message Route15_SchoolboyKippAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route15_SchoolboyKippAfterBattleText:
	.string "My mom worries so\n"
	.string "much about me, I\p"
	.string "have to phone her\n"
	.string "all the time.$"

Route15_TrainerSchoolboyTommy::
	trainerbattle_single TRAINER_SCHOOLBOY_TOMMY, Route15_SchoolboyTommySeenText, Route15_SchoolboyTommyBeatenText
	goto Route15_TrainerSchoolboyTommy_Script

Route15_SchoolboyTommySeenText:
	.string "Let's battle.\n"
	.string "I won't lose!$"

Route15_SchoolboyTommyBeatenText:
	.string "I forgot to do my\n"
	.string "homework!$"

Route15_TrainerSchoolboyTommy_Script::
	message Route15_SchoolboyTommyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route15_SchoolboyTommyAfterBattleText:
	.string "Sayonara! I just\n"
	.string "learned that in my\l"
	.string "Japanese class.$"

Route15_TrainerSchoolboyJohnny::
	trainerbattle_single TRAINER_SCHOOLBOY_JOHNNY, Route15_SchoolboyJohnnySeenText, Route15_SchoolboyJohnnyBeatenText
	goto Route15_TrainerSchoolboyJohnny_Script

Route15_SchoolboyJohnnySeenText:
	.string "We're on a field\n"
	.string "trip to LAVENDER\p"
	.string "RADIO TOWER for\n"
	.string "social studies.$"

Route15_SchoolboyJohnnyBeatenText:
	.string "You're wickedly\n"
	.string "tough!$"

Route15_TrainerSchoolboyJohnny_Script::
	message Route15_SchoolboyJohnnyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route15_SchoolboyJohnnyAfterBattleText:
	.string "I'm tired of walk-\n"
	.string "ing. I need to\l"
	.string "take a break.$"

Route15_TrainerSchoolboyBilly::
	trainerbattle_single TRAINER_SCHOOLBOY_BILLY, Route15_SchoolboyBillySeenText, Route15_SchoolboyBillyBeatenText
	goto Route15_TrainerSchoolboyBilly_Script

Route15_SchoolboyBillySeenText:
	.string "My favorite class\n"
	.string "is gym!$"

Route15_SchoolboyBillyBeatenText:
	.string "Oh, no!\n"
	.string "How could I lose?$"

Route15_TrainerSchoolboyBilly_Script::
	message Route15_SchoolboyBillyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route15_SchoolboyBillyAfterBattleText:
	.string "If POKéMON were a\n"
	.string "subject at school,\l"
	.string "I'd be the best!$"

Route15_TrainerTeacherColette::
	trainerbattle_single TRAINER_TEACHER_COLETTE, Route15_TeacherColetteSeenText, Route15_TeacherColetteBeatenText
	goto Route15_TrainerTeacherColette_Script

Route15_TeacherColetteSeenText:
	.string "Have you forgotten\n"
	.string "anything?$"

Route15_TeacherColetteBeatenText:
	.string "Kyaaah!$"

Route15_TrainerTeacherColette_Script::
	message Route15_TeacherColetteAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route15_TeacherColetteAfterBattleText:
	.string "Before I became a\n"
	.string "teacher, I used to\p"
	.string "forget a lot of\n"
	.string "things.$"

Route15_TrainerTeacherHillary::
	trainerbattle_single TRAINER_TEACHER_HILLARY, Route15_TeacherHillarySeenText, Route15_TeacherHillaryBeatenText
	goto Route15_TrainerTeacherHillary_Script

Route15_TeacherHillarySeenText:
	.string "On sunny days, I\n"
	.string "think that the\p"
	.string "kids would rather\n"
	.string "be playing in the\p"
	.string "schoolyard than\n"
	.string "studying in class.$"

Route15_TeacherHillaryBeatenText:
	.string "I didn't want to\n"
	.string "lose…$"

Route15_TrainerTeacherHillary_Script::
	message Route15_TeacherHillaryAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route15_TeacherHillaryAfterBattleText:
	.string "Studying is impor-\n"
	.string "tant, but exercise\l"
	.string "is just as vital.$"

Route15Sign_Text_0:
	.string "ROUTE 15\p"
	.string "FUCHSIA CITY -\n"
	.string "LAVENDER TOWN$"
