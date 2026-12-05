Route21_MapScripts::
	.byte 0


Route21_TrainerSwimmerfNikki::
	trainerbattle_single TRAINER_SWIMMER_F_NIKKI, Route21_SwimmerfNikkiSeenText, Route21_SwimmerfNikkiBeatenText
	goto Route21_TrainerSwimmerfNikki_Script

Route21_SwimmerfNikkiSeenText:
	.string "If I win, you have\n"
	.string "to help me with my\l"
	.string "suntan lotion!$"

Route21_SwimmerfNikkiBeatenText:
	.string "I'm worried about\n"
	.string "sunburn…$"

Route21_TrainerSwimmerfNikki_Script::
	message Route21_SwimmerfNikkiAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route21_SwimmerfNikkiAfterBattleText:
	.string "I have to watch\n"
	.string "out for blemishes\l"
	.string "caused by the sun.$"

Route21_TrainerSwimmermSeth::
	trainerbattle_single TRAINER_SWIMMER_M_SETH, Route21_SwimmermSethSeenText, Route21_SwimmermSethBeatenText
	goto Route21_TrainerSwimmermSeth_Script

Route21_SwimmermSethSeenText:
	.string "Land ho! Gotta\n"
	.string "keep going!$"

Route21_SwimmermSethBeatenText:
	.string "Glug…$"

Route21_TrainerSwimmermSeth_Script::
	message Route21_SwimmermSethAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route21_SwimmermSethAfterBattleText:
	.string "This arrogant guy\n"
	.string "was at CINNABAR's\l"
	.string "volcano.$"

Route21_TrainerFisherArnold::
	trainerbattle_single TRAINER_FISHER_ARNOLD, Route21_FisherArnoldSeenText, Route21_FisherArnoldBeatenText
	goto Route21_TrainerFisherArnold_Script

Route21_FisherArnoldSeenText:
	.string "I'm bored by fish-\n"
	.string "ing. Let's battle!$"

Route21_FisherArnoldBeatenText:
	.string "Utter failure…$"

Route21_TrainerFisherArnold_Script::
	message Route21_FisherArnoldAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route21_FisherArnoldAfterBattleText:
	.string "I'll just go back\n"
	.string "to fishing…$"
