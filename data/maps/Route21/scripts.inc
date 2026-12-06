Route21_MapScripts::
	.byte 0


Route21_TrainerSwimmerfNikki::
	trainerbattle_single TRAINER_SWIMMER_F_NIKKI, Route21_SwimmerfNikkiSeenText, Route21_SwimmerfNikkiBeatenText
	goto Route21_TrainerSwimmerfNikki_Script



Route21_TrainerSwimmerfNikki_Script::
	message Route21_SwimmerfNikkiAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route21_TrainerSwimmermSeth::
	trainerbattle_single TRAINER_SWIMMER_M_SETH, Route21_SwimmermSethSeenText, Route21_SwimmermSethBeatenText
	goto Route21_TrainerSwimmermSeth_Script



Route21_TrainerSwimmermSeth_Script::
	message Route21_SwimmermSethAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route21_TrainerFisherArnold::
	trainerbattle_single TRAINER_FISHER_ARNOLD, Route21_FisherArnoldSeenText, Route21_FisherArnoldBeatenText
	goto Route21_TrainerFisherArnold_Script



Route21_TrainerFisherArnold_Script::
	message Route21_FisherArnoldAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
