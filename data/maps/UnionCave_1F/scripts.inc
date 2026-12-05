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

UnionCave1F_HikerDanielSeenText:
	.string "Whoa! What a\n"
	.string "surprise!\p"
	.string "I didn't expect to\n"
	.string "see anyone here!$"

UnionCave1F_HikerDanielBeatenText:
	.string "Whoa! I'm beaten\n"
	.string "big time!$"

UnionCave1F_TrainerHikerDaniel_Script::
	message UnionCave1F_HikerDanielAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

UnionCave1F_HikerDanielAfterBattleText:
	.string "I was conned into\n"
	.string "buying a SLOWPOKE-\l"
	.string "TAIL.\p"
	.string "I feel sorry for\n"
	.string "the poor POKéMON.$"

UnionCave1F_TrainerPokemaniacLarry::
	trainerbattle_single TRAINER_LARRY, UnionCave1F_PokemaniacLarrySeenText, UnionCave1F_PokemaniacLarryBeatenText
	goto UnionCave1F_TrainerPokemaniacLarry_Script

UnionCave1F_PokemaniacLarrySeenText:
	.string "I roam far and\n"
	.string "wide in search of\l"
	.string "POKéMON.\p"
	.string "Are you looking\n"
	.string "for POKéMON too?\p"
	.string "Then you're my\n"
	.string "collecting rival!$"

UnionCave1F_PokemaniacLarryBeatenText:
	.string "Ugh. My poor POKé-\n"
	.string "MON…$"

UnionCave1F_TrainerPokemaniacLarry_Script::
	message UnionCave1F_PokemaniacLarryAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

UnionCave1F_PokemaniacLarryAfterBattleText:
	.string "Every Friday, you\n"
	.string "can hear POKéMON\p"
	.string "roars from deep\n"
	.string "inside the cave.$"

UnionCave1F_TrainerHikerRussell::
	trainerbattle_single TRAINER_RUSSELL, UnionCave1F_HikerRussellSeenText, UnionCave1F_HikerRussellBeatenText
	goto UnionCave1F_TrainerHikerRussell_Script

UnionCave1F_HikerRussellSeenText:
	.string "You're headed to\n"
	.string "AZALEA, are you?\p"
	.string "Let my POKéMON see\n"
	.string "if you are good\l"
	.string "enough to battle.$"

UnionCave1F_HikerRussellBeatenText:
	.string "Oh, oh, oh!$"

UnionCave1F_TrainerHikerRussell_Script::
	message UnionCave1F_HikerRussellAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

UnionCave1F_HikerRussellAfterBattleText:
	.string "All right, then!\n"
	.string "I've decided.\p"
	.string "I'm not leaving\n"
	.string "until my POKéMON\l"
	.string "get tougher!$"

UnionCave1F_TrainerFirebreatherRay::
	trainerbattle_single TRAINER_RAY, UnionCave1F_FirebreatherRaySeenText, UnionCave1F_FirebreatherRayBeatenText
	goto UnionCave1F_TrainerFirebreatherRay_Script

UnionCave1F_FirebreatherRaySeenText:
	.string "If it's light, a\n"
	.string "cave isn't scary.\p"
	.string "If you're strong,\n"
	.string "POKéMON aren't\l"
	.string "scary.$"

UnionCave1F_FirebreatherRayBeatenText:
	.string "FLASH!$"

UnionCave1F_TrainerFirebreatherRay_Script::
	message UnionCave1F_FirebreatherRayAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

UnionCave1F_FirebreatherRayAfterBattleText:
	.string "It's my POKéMON's\n"
	.string "fire that lights\l"
	.string "up this cave.$"

UnionCave1F_TrainerFirebreatherBill::
	trainerbattle_single TRAINER_BILL, UnionCave1F_FirebreatherBillSeenText, UnionCave1F_FirebreatherBillBeatenText
	goto UnionCave1F_TrainerFirebreatherBill_Script

UnionCave1F_FirebreatherBillSeenText:
	.string "ZUBAT's SUPERSONIC\n"
	.string "keeps confusing\l"
	.string "my POKéMON.\p"
	.string "I'm seriously\n"
	.string "upset about that!$"

UnionCave1F_FirebreatherBillBeatenText:
	.string "I flamed out!$"

UnionCave1F_TrainerFirebreatherBill_Script::
	message UnionCave1F_FirebreatherBillAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

UnionCave1F_FirebreatherBillAfterBattleText:
	.string "On weekends, you\n"
	.string "can hear strange\p"
	.string "roars from deep in\n"
	.string "the cave.$"
