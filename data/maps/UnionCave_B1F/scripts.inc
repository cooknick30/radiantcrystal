UnionCave_B1F_MapScripts::
	.byte 0


UnionCaveB1FTMSwift::
	finditem ITEM_TM39_SWIFT
	return


UnionCaveB1FXDefend::
	finditem ITEM_X_DEFEND
	return


UnionCaveB1F_TrainerHikerPhillip::
	trainerbattle_single TRAINER_PHILLIP, UnionCaveB1F_HikerPhillipSeenText, UnionCaveB1F_HikerPhillipBeatenText
	goto UnionCaveB1F_TrainerHikerPhillip_Script



UnionCaveB1F_TrainerHikerPhillip_Script::
	message UnionCaveB1F_HikerPhillipAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


UnionCaveB1F_TrainerHikerLeonard::
	trainerbattle_single TRAINER_LEONARD, UnionCaveB1F_HikerLeonardSeenText, UnionCaveB1F_HikerLeonardBeatenText
	goto UnionCaveB1F_TrainerHikerLeonard_Script



UnionCaveB1F_TrainerHikerLeonard_Script::
	message UnionCaveB1F_HikerLeonardAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


UnionCaveB1F_TrainerPokemaniacAndrew::
	trainerbattle_single TRAINER_ANDREW, UnionCaveB1F_PokemaniacAndrewSeenText, UnionCaveB1F_PokemaniacAndrewBeatenText
	goto UnionCaveB1F_TrainerPokemaniacAndrew_Script



UnionCaveB1F_TrainerPokemaniacAndrew_Script::
	message UnionCaveB1F_PokemaniacAndrewAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


UnionCaveB1F_TrainerPokemaniacCalvin::
	trainerbattle_single TRAINER_CALVIN, UnionCaveB1F_PokemaniacCalvinSeenText, UnionCaveB1F_PokemaniacCalvinBeatenText
	goto UnionCaveB1F_TrainerPokemaniacCalvin_Script



UnionCaveB1F_TrainerPokemaniacCalvin_Script::
	message UnionCaveB1F_PokemaniacCalvinAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


UnionCaveB1FBoulder::
	lock
	goto Crystal_Std_StrengthBoulderScript
