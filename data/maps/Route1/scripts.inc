Route1_MapScripts::
	.byte 0


Route1FruitTree::
	setvar VAR_0x8004, 26
	goto Crystal_EventScript_FruitTree
	return


Route1Sign::
	msgbox Route1_Text_Route1SignText, MSGBOX_SIGN
	return


Route1_TrainerSchoolboyDanny::
	trainerbattle_single TRAINER_SCHOOLBOY_DANNY, Route1_SchoolboyDannySeenText, Route1_SchoolboyDannyBeatenText
	goto Route1_TrainerSchoolboyDanny_Script



Route1_TrainerSchoolboyDanny_Script::
	message Route1_SchoolboyDannyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route1_TrainerCooltrainerfQuinn::
	trainerbattle_single TRAINER_COOLTRAINER_F_QUINN, Route1_CooltrainerfQuinnSeenText, Route1_CooltrainerfQuinnBeatenText
	goto Route1_TrainerCooltrainerfQuinn_Script



Route1_TrainerCooltrainerfQuinn_Script::
	message Route1_CooltrainerfQuinnAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
