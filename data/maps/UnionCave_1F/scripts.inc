UnionCave_1F_MapScripts::
	.byte 0


UnionCave1FGreatBall::
	finditem ITEM_GREAT_BALL
	return


UnionCave1FXAttack::
	finditem ITEM_X_ATTACK
	return


UnionCave1FPotion::
	finditem ITEM_POTION
	return


UnionCave1FAwakening::
	finditem ITEM_AWAKENING
	return


UnionCave1F_TrainerHikerDaniel::
	trainerbattle_single TRAINER_DANIEL, UnionCave1F_HikerDanielSeenText, UnionCave1F_HikerDanielBeatenText
	goto UnionCave1F_TrainerHikerDaniel_Script



UnionCave1F_TrainerHikerDaniel_Script::
	message UnionCave1F_HikerDanielAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


UnionCave1F_TrainerPokemaniacLarry::
	trainerbattle_single TRAINER_LARRY, UnionCave1F_PokemaniacLarrySeenText, UnionCave1F_PokemaniacLarryBeatenText
	goto UnionCave1F_TrainerPokemaniacLarry_Script



UnionCave1F_TrainerPokemaniacLarry_Script::
	message UnionCave1F_PokemaniacLarryAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


UnionCave1F_TrainerHikerRussell::
	trainerbattle_single TRAINER_RUSSELL, UnionCave1F_HikerRussellSeenText, UnionCave1F_HikerRussellBeatenText
	goto UnionCave1F_TrainerHikerRussell_Script



UnionCave1F_TrainerHikerRussell_Script::
	message UnionCave1F_HikerRussellAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


UnionCave1F_TrainerFirebreatherRay::
	trainerbattle_single TRAINER_RAY, UnionCave1F_FirebreatherRaySeenText, UnionCave1F_FirebreatherRayBeatenText
	goto UnionCave1F_TrainerFirebreatherRay_Script



UnionCave1F_TrainerFirebreatherRay_Script::
	message UnionCave1F_FirebreatherRayAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


UnionCave1F_TrainerFirebreatherBill::
	trainerbattle_single TRAINER_BILL, UnionCave1F_FirebreatherBillSeenText, UnionCave1F_FirebreatherBillBeatenText
	goto UnionCave1F_TrainerFirebreatherBill_Script



UnionCave1F_TrainerFirebreatherBill_Script::
	message UnionCave1F_FirebreatherBillAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
