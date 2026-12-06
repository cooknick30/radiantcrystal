Route44_MapScripts::
	.byte 0


Route44FruitTree::
	setvar VAR_0x8004, 16
	goto Crystal_EventScript_FruitTree
	return


Route44MaxRevive::
	finditem ITEM_MAX_REVIVE
	return


Route44UltraBall::
	finditem ITEM_ULTRA_BALL
	return


Route44MaxRepel::
	finditem ITEM_MAX_REPEL
	return


Route44Sign1::
	msgbox Route44_Text_Route44Sign1Text, MSGBOX_SIGN
	return


Route44Sign2::
	msgbox Route44_Text_Route44Sign2Text, MSGBOX_SIGN
	return


Route44_TrainerFisherWilton1::
	trainerbattle_single TRAINER_FISHER_WILTON_1, Route44_FisherWilton1SeenText, Route44_FisherWilton1BeatenText
	goto Route44_TrainerFisherWilton1_Script



Route44_TrainerFisherWilton1_Script::
	setvar VAR_0x8008, 14
	call CrystalPhoneRematchNpcScript
	releaseall
	end

Route44_TrainerFisherEdgar::
	trainerbattle_single TRAINER_FISHER_EDGAR, Route44_FisherEdgarSeenText, Route44_FisherEdgarBeatenText
	goto Route44_TrainerFisherEdgar_Script



Route44_TrainerFisherEdgar_Script::
	message Route44_FisherEdgarAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route44_TrainerPsychicPhil::
	trainerbattle_single TRAINER_PSYCHIC_PHIL, Route44_PsychicPhilSeenText, Route44_PsychicPhilBeatenText
	goto Route44_TrainerPsychicPhil_Script



Route44_TrainerPsychicPhil_Script::
	message Route44_PsychicPhilAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route44_TrainerPokemaniacZach::
	trainerbattle_single TRAINER_POKEMANIAC_ZACH, Route44_PokemaniacZachSeenText, Route44_PokemaniacZachBeatenText
	goto Route44_TrainerPokemaniacZach_Script



Route44_TrainerPokemaniacZach_Script::
	message Route44_PokemaniacZachAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route44_TrainerBirdKeeperVance1::
	trainerbattle_single TRAINER_BIRD_KEEPER_VANCE_1, Route44_BirdKeeperVance1SeenText, Route44_BirdKeeperVance1BeatenText
	goto Route44_TrainerBirdKeeperVance1_Script



Route44_TrainerBirdKeeperVance1_Script::
	setvar VAR_0x8008, 13
	call CrystalPhoneRematchNpcScript
	releaseall
	end

Route44_TrainerCooltrainermAllen::
	trainerbattle_single TRAINER_COOLTRAINER_M_ALLEN, Route44_CooltrainermAllenSeenText, Route44_CooltrainermAllenBeatenText
	goto Route44_TrainerCooltrainermAllen_Script



Route44_TrainerCooltrainermAllen_Script::
	message Route44_CooltrainermAllenAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route44_TrainerCooltrainerfCybil::
	trainerbattle_single TRAINER_COOLTRAINER_F_CYBIL, Route44_CooltrainerfCybilSeenText, Route44_CooltrainerfCybilBeatenText
	goto Route44_TrainerCooltrainerfCybil_Script



Route44_TrainerCooltrainerfCybil_Script::
	message Route44_CooltrainerfCybilAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
