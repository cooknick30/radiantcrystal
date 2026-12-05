Route10South_MapScripts::
	.byte 0


Route10Sign::
	msgbox Route10Sign_Text_0, MSGBOX_SIGN
	return


Route10South_TrainerHikerJim::
	trainerbattle_single TRAINER_HIKER_JIM, Route10South_HikerJimSeenText, Route10South_HikerJimBeatenText
	goto Route10South_TrainerHikerJim_Script

Route10South_HikerJimSeenText:
	.string "Hahahah!$"

Route10South_HikerJimBeatenText:
	.string "Hahaha-hachoo!$"

Route10South_TrainerHikerJim_Script::
	message Route10South_HikerJimAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route10South_HikerJimAfterBattleText:
	.string "Hay fever is\n"
	.string "making me sneeze!\l"
	.string "Ahahah-CHOO!$"

Route10South_TrainerPokefanmRobert::
	trainerbattle_single TRAINER_POKEFAN_M_ROBERT, Route10South_PokefanmRobertSeenText, Route10South_PokefanmRobertBeatenText
	goto Route10South_TrainerPokefanmRobert_Script

Route10South_PokefanmRobertSeenText:
	.string "You like POKéMON,\n"
	.string "don't you?\p"
	.string "Me too!$"

Route10South_PokefanmRobertBeatenText:
	.string "I'd have to say\n"
	.string "that's my loss.$"

Route10South_TrainerPokefanmRobert_Script::
	message Route10South_PokefanmRobertAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route10South_PokefanmRobertAfterBattleText:
	.string "Look what you did\n"
	.string "to my POKéMON…\p"
	.string "I won't forget\n"
	.string "this…$"

Route10Sign_Text_0:
	.string "ROUTE 10\p"
	.string "CERULEAN CITY -\n"
	.string "LAVENDER TOWN$"
