Route13_MapScripts::
	.byte 0


Route13TrainerTips::
	msgbox Route13_Text_Route13TrainerTipsText, MSGBOX_SIGN
	return


Route13Sign::
	msgbox Route13_Text_Route13SignText, MSGBOX_SIGN
	return


Route13DirectionsSign::
	msgbox Route13_Text_Route13DirectionsSignText, MSGBOX_SIGN
	return


Route13_TrainerBirdKeeperPerry::
	trainerbattle_single TRAINER_BIRD_KEEPER_PERRY, Route13_BirdKeeperPerrySeenText, Route13_BirdKeeperPerryBeatenText
	goto Route13_TrainerBirdKeeperPerry_Script



Route13_TrainerBirdKeeperPerry_Script::
	message Route13_BirdKeeperPerryAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route13_TrainerBirdKeeperBret::
	trainerbattle_single TRAINER_BIRD_KEEPER_BRET, Route13_BirdKeeperBretSeenText, Route13_BirdKeeperBretBeatenText
	goto Route13_TrainerBirdKeeperBret_Script



Route13_TrainerBirdKeeperBret_Script::
	message Route13_BirdKeeperBretAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route13_TrainerPokefanmJoshua::
	trainerbattle_single TRAINER_POKEFAN_M_JOSHUA, Route13_PokefanmJoshuaSeenText, Route13_PokefanmJoshuaBeatenText
	goto Route13_TrainerPokefanmJoshua_Script



Route13_TrainerPokefanmJoshua_Script::
	message Route13_PokefanmJoshuaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route13_TrainerHikerKenny::
	trainerbattle_single TRAINER_HIKER_KENNY, Route13_HikerKennySeenText, Route13_HikerKennyBeatenText
	goto Route13_TrainerHikerKenny_Script



Route13_TrainerHikerKenny_Script::
	message Route13_HikerKennyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route13_TrainerPokefanmAlex::
	trainerbattle_single TRAINER_POKEFAN_M_ALEX, Route13_PokefanmAlexSeenText, Route13_PokefanmAlexBeatenText
	goto Route13_TrainerPokefanmAlex_Script



Route13_TrainerPokefanmAlex_Script::
	message Route13_PokefanmAlexAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
