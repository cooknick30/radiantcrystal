Route1_MapScripts::
	.byte 0


Route1Sign::
	msgbox Route1Sign_Text_0, MSGBOX_SIGN
	return


Route1_TrainerSchoolboyDanny::
	trainerbattle_single TRAINER_SCHOOLBOY_DANNY, Route1_SchoolboyDannySeenText, Route1_SchoolboyDannyBeatenText
	goto Route1_TrainerSchoolboyDanny_Script

Route1_SchoolboyDannySeenText:
	.string "If trainers meet,\n"
	.string "the first thing to\l"
	.string "do is battle.$"

Route1_SchoolboyDannyBeatenText:
	.string "Awww… I've got a\n"
	.string "losing record…$"

Route1_TrainerSchoolboyDanny_Script::
	message Route1_SchoolboyDannyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route1_SchoolboyDannyAfterBattleText:
	.string "For trainers, it's\n"
	.string "a given that we'll\p"
	.string "battle whenever we\n"
	.string "meet.$"

Route1_TrainerCooltrainerfQuinn::
	trainerbattle_single TRAINER_COOLTRAINER_F_QUINN, Route1_CooltrainerfQuinnSeenText, Route1_CooltrainerfQuinnBeatenText
	goto Route1_TrainerCooltrainerfQuinn_Script

Route1_CooltrainerfQuinnSeenText:
	.string "You there!\n"
	.string "Want to battle?$"

Route1_CooltrainerfQuinnBeatenText:
	.string "Down and out…$"

Route1_TrainerCooltrainerfQuinn_Script::
	message Route1_CooltrainerfQuinnAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route1_CooltrainerfQuinnAfterBattleText:
	.string "You're strong.\p"
	.string "You obviously must\n"
	.string "have trained hard.$"

Route1Sign_Text_0:
	.string "ROUTE 1\p"
	.string "PALLET TOWN -\n"
	.string "VIRIDIAN CITY$"
