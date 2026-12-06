UnionCave_B2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, UnionCaveB2FLaprasCallback_Callback
	.byte 0


UnionCaveB2FElixer::
	finditem ITEM_ELIXIR
	return


UnionCaveB2FHyperPotion::
	finditem ITEM_HYPER_POTION
	return


UnionCaveB2FLaprasCallback_Callback::
	goto_if_set FLAG_ENGINE_UNION_CAVE_LAPRAS, UnionCaveB2FLaprasCallback_NoAppear_Callback
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 5
	goto_if_eq UnionCaveB2FLaprasCallback_Appear_Callback
	goto UnionCaveB2FLaprasCallback_NoAppear_Callback

UnionCaveB2FLaprasCallback_NoAppear_Callback::
	setflag FLAG_UNION_CAVE_B2F_LAPRAS
	end

UnionCaveB2FLaprasCallback_Appear_Callback::
	clearflag FLAG_UNION_CAVE_B2F_LAPRAS
	end

UnionCaveB2F_TrainerCooltrainermNick::
	trainerbattle_single TRAINER_COOLTRAINER_M_NICK, UnionCaveB2F_CooltrainermNickSeenText, UnionCaveB2F_CooltrainermNickBeatenText
	goto UnionCaveB2F_TrainerCooltrainermNick_Script



UnionCaveB2F_TrainerCooltrainermNick_Script::
	message UnionCaveB2F_CooltrainermNickAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


UnionCaveB2F_TrainerCooltrainerfGwen::
	trainerbattle_single TRAINER_COOLTRAINER_F_GWEN, UnionCaveB2F_CooltrainerfGwenSeenText, UnionCaveB2F_CooltrainerfGwenBeatenText
	goto UnionCaveB2F_TrainerCooltrainerfGwen_Script



UnionCaveB2F_TrainerCooltrainerfGwen_Script::
	message UnionCaveB2F_CooltrainerfGwenAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


UnionCaveB2F_TrainerCooltrainerfEmma::
	trainerbattle_single TRAINER_COOLTRAINER_F_EMMA, UnionCaveB2F_CooltrainerfEmmaSeenText, UnionCaveB2F_CooltrainerfEmmaBeatenText
	goto UnionCaveB2F_TrainerCooltrainerfEmma_Script



UnionCaveB2F_TrainerCooltrainerfEmma_Script::
	message UnionCaveB2F_CooltrainerfEmmaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


UnionCaveB2F_UnionCaveLapras::
	lock
	faceplayer
	playmoncry SPECIES_LAPRAS, 0
	setwildbattle SPECIES_LAPRAS, 20, ITEM_NONE
	dowildbattle
	special Crystal_GetBattleResult
	removeobject 6
	setflag FLAG_ENGINE_UNION_CAVE_LAPRAS
	releaseall
	end
