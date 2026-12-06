Route44_MapScripts::
	.byte 0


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
	@ TODO: loadvar VAR_CALLERID, PHONE_FISHER_WILTON
	goto_if_set FLAG_ENGINE_WILTON_READY_FOR_REMATCH, Route44_TrainerFisherWilton1_WantsBattle
	goto_if_set FLAG_ENGINE_WILTON_HAS_ITEM, Route44_TrainerFisherWilton1_HasItem
	@ TODO: checkcellnum PHONE_FISHER_WILTON
	goto_if_set FLAG_ENGINE_WILTON_HAS_ITEM, Route44NumberAcceptedM
	goto_if_set FLAG_WILTON_ASKED_FOR_PHONE_NUMBER, Route44_TrainerFisherWilton1_AskedAlready
	message Route44_FisherWiltonHugePoliwagText
	waitmessage
	waitbuttonpress
	setflag FLAG_WILTON_ASKED_FOR_PHONE_NUMBER
	call Route44AskNumber1M_Call
	goto Route44_TrainerFisherWilton1_AskForNumber

Route44_TrainerFisherWilton1_WantsBattle::
	call Route44RematchM_Call
	@ TODO: readmem wWiltonFightCount
	compare VAR_RESULT, 2
	goto_if_eq Route44_TrainerFisherWilton1_Fight2
	compare VAR_RESULT, 1
	goto_if_eq Route44_TrainerFisherWilton1_Fight1
	compare VAR_RESULT, 0
	goto_if_eq Route44_TrainerFisherWilton1_LoadFight0
	goto Route44_TrainerFisherWilton1_Fight2

Route44_TrainerFisherWilton1_HasItem::
	call Route44GiftM_Call
	goto_if_set FLAG_WILTON_HAS_ULTRA_BALL, Route44_TrainerFisherWilton1_UltraBall
	goto_if_set FLAG_WILTON_HAS_GREAT_BALL, Route44_TrainerFisherWilton1_GreatBall
	goto_if_set FLAG_WILTON_HAS_POKE_BALL, Route44_TrainerFisherWilton1_PokeBall
	goto Route44_TrainerFisherWilton1_UltraBall

Route44NumberAcceptedM::
	goto Crystal_Std_NumberAcceptedMScript

Route44_TrainerFisherWilton1_AskedAlready::
	call Route44AskNumber2M_Call
	goto Route44_TrainerFisherWilton1_AskForNumber


Route44AskNumber1M_Call::
	goto Crystal_Std_AskNumber1MScript_Call

Route44_TrainerName_WILTON1:
	.string "WILTON$"

Route44_TrainerFisherWilton1_AskForNumber::
	@ TODO: askforphonenumber PHONE_FISHER_WILTON
	compare VAR_RESULT, 1
	goto_if_eq Route44PhoneFullM
	compare VAR_RESULT, 2
	goto_if_eq Route44NumberDeclinedM
	bufferstring 0, Route44_TrainerName_WILTON1
	call Route44RegisteredNumberM_Call
	goto Route44NumberAcceptedM

Route44RematchM_Call::
	goto Crystal_Std_RematchMScript_Call

Route44_TrainerFisherWilton1_Fight2::
	goto_if_set FLAG_RESTORED_POWER_TO_KANTO, Route44_TrainerFisherWilton1_LoadFight2
	goto Route44_TrainerFisherWilton1_Fight1

Route44_TrainerFisherWilton1_Fight1::
	goto_if_set FLAG_BEAT_ELITE_FOUR, Route44_TrainerFisherWilton1_LoadFight1
	goto Route44_TrainerFisherWilton1_LoadFight0

Route44_TrainerFisherWilton1_LoadFight0::
	trainerbattle_no_intro TRAINER_FISHER_WILTON_1, Crystal_Text_Empty
	@ TODO: loadmem wWiltonFightCount, 1
	clearflag FLAG_ENGINE_WILTON_READY_FOR_REMATCH
	releaseall
	end

Route44GiftM_Call::
	goto Crystal_Std_GiftMScript_Call

Route44_TrainerFisherWilton1_UltraBall::
	giveitem ITEM_ULTRA_BALL, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route44_TrainerFisherWilton1_Route44PackFullM
	goto Route44_TrainerFisherWilton1_ItemReceived

Route44_TrainerFisherWilton1_GreatBall::
	giveitem ITEM_GREAT_BALL, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route44_TrainerFisherWilton1_Route44PackFullM
	goto Route44_TrainerFisherWilton1_ItemReceived

Route44_TrainerFisherWilton1_PokeBall::
	giveitem ITEM_POKE_BALL, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route44_TrainerFisherWilton1_Route44PackFullM
	goto Route44_TrainerFisherWilton1_ItemReceived

Route44AskNumber2M_Call::
	goto Crystal_Std_AskNumber2MScript_Call

Route44PhoneFullM::
	goto Crystal_Std_PhoneFullMScript

Route44NumberDeclinedM::
	goto Crystal_Std_NumberDeclinedMScript

Route44RegisteredNumberM_Call::
	goto Crystal_Std_RegisteredNumberMScript_Call

Route44_TrainerFisherWilton1_LoadFight2::
	trainerbattle_no_intro TRAINER_FISHER_WILTON_3, Crystal_Text_Empty
	clearflag FLAG_ENGINE_WILTON_READY_FOR_REMATCH
	releaseall
	end

Route44_TrainerFisherWilton1_LoadFight1::
	trainerbattle_no_intro TRAINER_FISHER_WILTON_2, Crystal_Text_Empty
	@ TODO: loadmem wWiltonFightCount, 2
	clearflag FLAG_ENGINE_WILTON_READY_FOR_REMATCH
	releaseall
	end

Route44_TrainerFisherWilton1_Route44PackFullM::
	goto Route44PackFullM

Route44_TrainerFisherWilton1_ItemReceived::
	clearflag FLAG_ENGINE_WILTON_HAS_ITEM
	goto Route44NumberAcceptedM

Route44PackFullM::
	goto Crystal_Std_PackFullMScript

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
	@ TODO: loadvar VAR_CALLERID, PHONE_BIRDKEEPER_VANCE
	goto_if_set FLAG_ENGINE_VANCE_READY_FOR_REMATCH, Route44_TrainerBirdKeeperVance1_WantsBattle
	@ TODO: checkcellnum PHONE_BIRDKEEPER_VANCE
	goto_if_set FLAG_ENGINE_VANCE_READY_FOR_REMATCH, Route44NumberAcceptedM
	goto_if_set FLAG_VANCE_ASKED_FOR_PHONE_NUMBER, Route44_TrainerBirdKeeperVance1_AskedAlready
	message Route44_BirdKeeperVanceLegendaryBirdsText
	waitmessage
	waitbuttonpress
	setflag FLAG_VANCE_ASKED_FOR_PHONE_NUMBER
	call Route44AskNumber1M_Call
	goto Route44_TrainerBirdKeeperVance1_AskForNumber

Route44_TrainerBirdKeeperVance1_WantsBattle::
	call Route44RematchM_Call
	@ TODO: readmem wVanceFightCount
	compare VAR_RESULT, 2
	goto_if_eq Route44_TrainerBirdKeeperVance1_Fight2
	compare VAR_RESULT, 1
	goto_if_eq Route44_TrainerBirdKeeperVance1_Fight1
	compare VAR_RESULT, 0
	goto_if_eq Route44_TrainerBirdKeeperVance1_LoadFight0
	goto Route44_TrainerBirdKeeperVance1_Fight2

Route44_TrainerBirdKeeperVance1_AskedAlready::
	call Route44AskNumber2M_Call
	goto Route44_TrainerBirdKeeperVance1_AskForNumber


Route44_TrainerName_VANCE1:
	.string "VANCE$"

Route44_TrainerBirdKeeperVance1_AskForNumber::
	@ TODO: askforphonenumber PHONE_BIRDKEEPER_VANCE
	compare VAR_RESULT, 1
	goto_if_eq Route44PhoneFullM
	compare VAR_RESULT, 2
	goto_if_eq Route44NumberDeclinedM
	bufferstring 0, Route44_TrainerName_VANCE1
	call Route44RegisteredNumberM_Call
	goto Route44NumberAcceptedM

Route44_TrainerBirdKeeperVance1_Fight2::
	goto_if_set FLAG_RESTORED_POWER_TO_KANTO, Route44_TrainerBirdKeeperVance1_LoadFight2
	goto Route44_TrainerBirdKeeperVance1_Fight1

Route44_TrainerBirdKeeperVance1_Fight1::
	goto_if_set FLAG_BEAT_ELITE_FOUR, Route44_TrainerBirdKeeperVance1_LoadFight1
	goto Route44_TrainerBirdKeeperVance1_LoadFight0

Route44_TrainerBirdKeeperVance1_LoadFight0::
	trainerbattle_no_intro TRAINER_BIRD_KEEPER_VANCE_1, Crystal_Text_Empty
	@ TODO: loadmem wVanceFightCount, 1
	clearflag FLAG_ENGINE_VANCE_READY_FOR_REMATCH
	releaseall
	end

Route44_TrainerBirdKeeperVance1_LoadFight2::
	trainerbattle_no_intro TRAINER_BIRD_KEEPER_VANCE_3, Crystal_Text_Empty
	clearflag FLAG_ENGINE_VANCE_READY_FOR_REMATCH
	goto_if_set FLAG_VANCE_CARBOS, Route44_TrainerBirdKeeperVance1_Carbos
	goto_if_set FLAG_GOT_CARBOS_FROM_VANCE, Route44_TrainerBirdKeeperVance1_ReceivedCarbosBefore
	call Route44RematchGiftM_Call
	giveitem ITEM_CARBOS, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route44_VancePackFull
	setflag FLAG_GOT_CARBOS_FROM_VANCE
	goto Route44NumberAcceptedM

Route44_TrainerBirdKeeperVance1_LoadFight1::
	trainerbattle_no_intro TRAINER_BIRD_KEEPER_VANCE_2, Crystal_Text_Empty
	@ TODO: loadmem wVanceFightCount, 2
	clearflag FLAG_ENGINE_VANCE_READY_FOR_REMATCH
	releaseall
	end

Route44_TrainerBirdKeeperVance1_Carbos::
	message Route44_BirdKeeperVance2BeatenText
	waitmessage
	waitbuttonpress
	giveitem ITEM_CARBOS, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route44_VancePackFull
	clearflag FLAG_VANCE_CARBOS
	setflag FLAG_GOT_CARBOS_FROM_VANCE
	goto Route44NumberAcceptedM

Route44_TrainerBirdKeeperVance1_ReceivedCarbosBefore::
	releaseall
	end

Route44RematchGiftM_Call::
	goto Crystal_Std_RematchGiftMScript_Call

Route44_VancePackFull::
	setflag FLAG_VANCE_CARBOS
	goto Crystal_Std_PackFullMScript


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
