Route10South_MapScripts::
	.byte 0


Route10Sign::
	msgbox Route10South_Text_Route10SignText, MSGBOX_SIGN
	return


Route10South_TrainerHikerJim::
	trainerbattle_single TRAINER_HIKER_JIM, Route10South_HikerJimSeenText, Route10South_HikerJimBeatenText
	goto Route10South_TrainerHikerJim_Script



Route10South_TrainerHikerJim_Script::
	message Route10South_HikerJimAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route10South_TrainerPokefanmRobert::
	trainerbattle_single TRAINER_POKEFAN_M_ROBERT, Route10South_PokefanmRobertSeenText, Route10South_PokefanmRobertBeatenText
	goto Route10South_TrainerPokefanmRobert_Script



Route10South_TrainerPokefanmRobert_Script::
	message Route10South_PokefanmRobertAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
