Route13_MapScripts::
	.byte 0


Route13TrainerTips::
	msgbox Route13TrainerTips_Text_0, MSGBOX_SIGN
	return


Route13Sign::
	msgbox Route13Sign_Text_0, MSGBOX_SIGN
	return


Route13DirectionsSign::
	msgbox Route13DirectionsSign_Text_0, MSGBOX_SIGN
	return


Route13_TrainerBirdKeeperPerry::
	trainerbattle_single TRAINER_BIRD_KEEPER_PERRY, Route13_BirdKeeperPerrySeenText, Route13_BirdKeeperPerryBeatenText
	goto Route13_TrainerBirdKeeperPerry_Script

Route13_BirdKeeperPerrySeenText:
	.string "Agility is the key\n"
	.string "attribute of bird\l"
	.string "POKéMON.$"

Route13_BirdKeeperPerryBeatenText:
	.string "You beat me with\n"
	.string "your speed…$"

Route13_TrainerBirdKeeperPerry_Script::
	message Route13_BirdKeeperPerryAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route13_BirdKeeperPerryAfterBattleText:
	.string "Your POKéMON are\n"
	.string "remarkably well-\l"
	.string "trained.$"

Route13_TrainerBirdKeeperBret::
	trainerbattle_single TRAINER_BIRD_KEEPER_BRET, Route13_BirdKeeperBretSeenText, Route13_BirdKeeperBretBeatenText
	goto Route13_TrainerBirdKeeperBret_Script

Route13_BirdKeeperBretSeenText:
	.string "Check out my POKé-\n"
	.string "MON. Just look at\p"
	.string "their coloring and\n"
	.string "their plumage.$"

Route13_BirdKeeperBretBeatenText:
	.string "Shoot!\n"
	.string "Not good enough!$"

Route13_TrainerBirdKeeperBret_Script::
	message Route13_BirdKeeperBretAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route13_BirdKeeperBretAfterBattleText:
	.string "If you groom them,\n"
	.string "POKéMON get happy.$"

Route13_TrainerPokefanmJoshua::
	trainerbattle_single TRAINER_POKEFAN_M_JOSHUA, Route13_PokefanmJoshuaSeenText, Route13_PokefanmJoshuaBeatenText
	goto Route13_TrainerPokefanmJoshua_Script

Route13_PokefanmJoshuaSeenText:
	.string "Nihihi! Would you\n"
	.string "like to battle my\l"
	.string "PIKACHU gang?$"

Route13_PokefanmJoshuaBeatenText:
	.string "PI-PIKACHU!$"

Route13_TrainerPokefanmJoshua_Script::
	message Route13_PokefanmJoshuaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route13_PokefanmJoshuaAfterBattleText:
	.string "You look like you\n"
	.string "have many POKéMON,\p"
	.string "but PIKACHU is\n"
	.string "still the best.$"

Route13_TrainerHikerKenny::
	trainerbattle_single TRAINER_HIKER_KENNY, Route13_HikerKennySeenText, Route13_HikerKennyBeatenText
	goto Route13_TrainerHikerKenny_Script

Route13_HikerKennySeenText:
	.string "I should go to\n"
	.string "ROCK TUNNEL to get\l"
	.string "myself an ONIX.$"

Route13_HikerKennyBeatenText:
	.string "I lost…$"

Route13_TrainerHikerKenny_Script::
	message Route13_HikerKennyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route13_HikerKennyAfterBattleText:
	.string "Geological fea-\n"
	.string "tures don't appear\l"
	.string "to change.\p"
	.string "But they actually\n"
	.string "change, little by\l"
	.string "little.$"

Route13_TrainerPokefanmAlex::
	trainerbattle_single TRAINER_POKEFAN_M_ALEX, Route13_PokefanmAlexSeenText, Route13_PokefanmAlexBeatenText
	goto Route13_TrainerPokefanmAlex_Script

Route13_PokefanmAlexSeenText:
	.string "Bow down before my\n"
	.string "regal POKéMON!$"

Route13_PokefanmAlexBeatenText:
	.string "How… How dare you\n"
	.string "mock royalty!$"

Route13_TrainerPokefanmAlex_Script::
	message Route13_PokefanmAlexAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route13_PokefanmAlexAfterBattleText:
	.string "Doesn't everyone\n"
	.string "wish to someday be\l"
	.string "a king?$"

Route13TrainerTips_Text_0:
	.string "TRAINER TIPS\p"
	.string "Look! Right there,\n"
	.string "at the left side\l"
	.string "of the post.$"

Route13Sign_Text_0:
	.string "ROUTE 13\p"
	.string "NORTH TO SILENCE\n"
	.string "BRIDGE$"

Route13DirectionsSign_Text_0:
	.string "NORTH TO LAVENDER\n"
	.string "TOWN\p"
	.string "WEST TO FUCHSIA\n"
	.string "CITY$"
