RadioTower_4F_MapScripts::
	.byte 0


RadioTower4FFisherScript::
	msgbox RadioTower4F_Text_RadioTower4FFisherText, MSGBOX_NPC
	return


RadioTower4FProductionSign::
	msgbox RadioTower4F_Text_RadioTower4FProductionSignText, MSGBOX_SIGN
	return


RadioTower4FStudio2Sign::
	msgbox RadioTower4F_Text_RadioTower4FStudio2SignText, MSGBOX_SIGN
	return


RadioTower4FDJMaryScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_PINK_BOW_FROM_MARY, RadioTower4FDJMaryScript_GotPinkBow
	goto_if_set FLAG_CLEARED_RADIO_TOWER, RadioTower4FDJMaryScript_ClearedRockets
	message RadioTower4FDJMaryText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower4FDJMaryScript_GotPinkBow::
	message RadioTower4FDJMaryText_After
	waitmessage
	waitbuttonpress
	goto RadioTower4FDJMaryScript_NoRoom

RadioTower4FDJMaryScript_ClearedRockets::
	message RadioTower4FDJMaryText_ClearedRockets
	waitmessage
	waitbuttonpress
	giveitem ITEM_PINK_BOW, 1
	compare VAR_RESULT, FALSE
	goto_if_eq RadioTower4FDJMaryScript_NoRoom
	message RadioTower4FDJMaryText_GivePinkBow
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_GOT_PINK_BOW_FROM_MARY
	releaseall
	end



RadioTower4FDJMaryScript_NoRoom::
	closemessage
	releaseall
	end



RadioTower4F_RadioTowerMeowth::
	lock
	message RadioTower4F_RadioTowerMeowthText
	waitmessage
	playmoncry SPECIES_MEOWTH, 0
	waitbuttonpress
	closemessage
	releaseall
	end


RadioTower4F_TrainerGruntM10::
	trainerbattle_single TRAINER_GRUNT_M_10, RadioTower4F_GruntM10SeenText, RadioTower4F_GruntM10BeatenText
	goto RadioTower4F_TrainerGruntM10_Script



RadioTower4F_TrainerGruntM10_Script::
	message RadioTower4F_GruntM10AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


RadioTower4F_TrainerExecutivem2::
	trainerbattle_single TRAINER_EXECUTIVE_M_2, RadioTower4F_Executivem2SeenText, RadioTower4F_Executivem2BeatenText
	goto RadioTower4F_TrainerExecutivem2_Script



RadioTower4F_TrainerExecutivem2_Script::
	message RadioTower4F_Executivem2AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


RadioTower4F_TrainerGruntF4::
	trainerbattle_single TRAINER_GRUNT_F_4, RadioTower4F_GruntF4SeenText, RadioTower4F_GruntF4BeatenText
	goto RadioTower4F_TrainerGruntF4_Script



RadioTower4F_TrainerGruntF4_Script::
	message RadioTower4F_GruntF4AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


RadioTower4F_TrainerScientistRich::
	trainerbattle_single TRAINER_SCIENTIST_RICH, RadioTower4F_ScientistRichSeenText, RadioTower4F_ScientistRichBeatenText
	goto RadioTower4F_TrainerScientistRich_Script



RadioTower4F_TrainerScientistRich_Script::
	message RadioTower4F_ScientistRichAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
