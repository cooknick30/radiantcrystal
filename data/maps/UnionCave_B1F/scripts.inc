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

UnionCaveB1F_HikerPhillipSeenText:
	.string "It's been a while\n"
	.string "since I last saw\l"
	.string "another person.\p"
	.string "Don't be shy.\n"
	.string "Let's battle!$"

UnionCaveB1F_HikerPhillipBeatenText:
	.string "Uurggh…$"

UnionCaveB1F_TrainerHikerPhillip_Script::
	message UnionCaveB1F_HikerPhillipAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

UnionCaveB1F_HikerPhillipAfterBattleText:
	.string "I've been lost for\n"
	.string "a long time…\p"
	.string "I don't mind it\n"
	.string "here, but I am\l"
	.string "soooo hungry!$"

UnionCaveB1F_TrainerHikerLeonard::
	trainerbattle_single TRAINER_LEONARD, UnionCaveB1F_HikerLeonardSeenText, UnionCaveB1F_HikerLeonardBeatenText
	goto UnionCaveB1F_TrainerHikerLeonard_Script

UnionCaveB1F_HikerLeonardSeenText:
	.string "What do you know!\n"
	.string "A visitor!$"

UnionCaveB1F_HikerLeonardBeatenText:
	.string "Wahahah! You're a\n"
	.string "feisty one!$"

UnionCaveB1F_TrainerHikerLeonard_Script::
	message UnionCaveB1F_HikerLeonardAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

UnionCaveB1F_HikerLeonardAfterBattleText:
	.string "I live down here.\p"
	.string "You can, too, if\n"
	.string "you'd like.\p"
	.string "There's plenty of\n"
	.string "room, you see.$"

UnionCaveB1F_TrainerPokemaniacAndrew::
	trainerbattle_single TRAINER_ANDREW, UnionCaveB1F_PokemaniacAndrewSeenText, UnionCaveB1F_PokemaniacAndrewBeatenText
	goto UnionCaveB1F_TrainerPokemaniacAndrew_Script

UnionCaveB1F_PokemaniacAndrewSeenText:
	.string "Who's there?\p"
	.string "Leave me and my\n"
	.string "POKéMON alone!$"

UnionCaveB1F_PokemaniacAndrewBeatenText:
	.string "Go…\n"
	.string "Go away!$"

UnionCaveB1F_TrainerPokemaniacAndrew_Script::
	message UnionCaveB1F_PokemaniacAndrewAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

UnionCaveB1F_PokemaniacAndrewAfterBattleText:
	.string "Just me and my\n"
	.string "POKéMON. I'm de-\l"
	.string "lirious with joy.$"

UnionCaveB1F_TrainerPokemaniacCalvin::
	trainerbattle_single TRAINER_CALVIN, UnionCaveB1F_PokemaniacCalvinSeenText, UnionCaveB1F_PokemaniacCalvinBeatenText
	goto UnionCaveB1F_TrainerPokemaniacCalvin_Script

UnionCaveB1F_PokemaniacCalvinSeenText:
	.string "I came all the way\n"
	.string "here to conduct my\l"
	.string "POKéMON research.\p"
	.string "Let me demonstrate\n"
	.string "my findings in a\l"
	.string "real battle!$"

UnionCaveB1F_PokemaniacCalvinBeatenText:
	.string "You demonstrated\n"
	.string "on me!$"

UnionCaveB1F_TrainerPokemaniacCalvin_Script::
	message UnionCaveB1F_PokemaniacCalvinAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

UnionCaveB1F_PokemaniacCalvinAfterBattleText:
	.string "I should compile\n"
	.string "and announce my\l"
	.string "study findings.\p"
	.string "I might even be-\n"
	.string "come famous like\l"
	.string "PROF.ELM.$"

UnionCaveB1FBoulder::
	lock
	goto Crystal_Std_StrengthBoulderScript
