Route26_MapScripts::
	.byte 0


Route26FruitTree::
	setvar VAR_0x8004, 14
	goto Crystal_EventScript_FruitTree
	return


Route26MaxElixer::
	finditem ITEM_MAX_ELIXIR
	return


Route26Sign::
	msgbox Route26_Text_Route26SignText, MSGBOX_SIGN
	return


Route26_TrainerCooltrainermJake::
	trainerbattle_single TRAINER_COOLTRAINER_M_JAKE, Route26_CooltrainermJakeSeenText, Route26_CooltrainermJakeBeatenText
	goto Route26_TrainerCooltrainermJake_Script



Route26_TrainerCooltrainermJake_Script::
	message Route26_CooltrainermJakeAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route26_TrainerCooltrainermGaven3::
	trainerbattle_single TRAINER_COOLTRAINER_M_GAVEN_3, Route26_CooltrainermGaven3SeenText, Route26_CooltrainermGaven3BeatenText
	goto Route26_TrainerCooltrainermGaven3_Script



Route26_TrainerCooltrainermGaven3_Script::
	setvar VAR_0x8008, 2
	call CrystalPhoneRematchNpcScript
	releaseall
	end

Route26_TrainerCooltrainerfJoyce::
	trainerbattle_single TRAINER_COOLTRAINER_F_JOYCE, Route26_CooltrainerfJoyceSeenText, Route26_CooltrainerfJoyceBeatenText
	goto Route26_TrainerCooltrainerfJoyce_Script



Route26_TrainerCooltrainerfJoyce_Script::
	message Route26_CooltrainerfJoyceAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route26_TrainerCooltrainerfBeth1::
	trainerbattle_single TRAINER_COOLTRAINER_F_BETH_1, Route26_CooltrainerfBeth1SeenText, Route26_CooltrainerfBeth1BeatenText
	goto Route26_TrainerCooltrainerfBeth1_Script



Route26_TrainerCooltrainerfBeth1_Script::
	setvar VAR_0x8008, 3
	call CrystalPhoneRematchNpcScript
	releaseall
	end

Route26_TrainerPsychicRichard::
	trainerbattle_single TRAINER_PSYCHIC_RICHARD, Route26_PsychicRichardSeenText, Route26_PsychicRichardBeatenText
	goto Route26_TrainerPsychicRichard_Script



Route26_TrainerPsychicRichard_Script::
	message Route26_PsychicRichardAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route26_TrainerFisherScott::
	trainerbattle_single TRAINER_FISHER_SCOTT, Route26_FisherScottSeenText, Route26_FisherScottBeatenText
	goto Route26_TrainerFisherScott_Script



Route26_TrainerFisherScott_Script::
	message Route26_FisherScottAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
