Route6_MapScripts::
	.byte 0


Route6PokefanMScript::
	msgbox Route6PokefanMScript_Text_0, MSGBOX_NPC
	return


Route6UndergroundPathSign::
	msgbox Route6UndergroundPathSign_Text_0, MSGBOX_SIGN
	return


Route6_TrainerPokefanmRex::
	trainerbattle_single TRAINER_POKEFAN_M_REX, Route6_PokefanmRexSeenText, Route6_PokefanmRexBeatenText
	goto Route6_TrainerPokefanmRex_Script

Route6_PokefanmRexSeenText:
	.string "My PHANPY is the\n"
	.string "cutest in the\l"
	.string "world.$"

Route6_PokefanmRexBeatenText:
	.string "My PHANPY!$"

Route6_TrainerPokefanmRex_Script::
	message Route6_PokefanmRexAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route6_PokefanmRexAfterBattleText:
	.string "Look how adorable\n"
	.string "my PHANPY acts!\p"
	.string "Isn't it cute\n"
	.string "enough to make\l"
	.string "your heart melt?$"

Route6_TrainerPokefanmAllan::
	trainerbattle_single TRAINER_POKEFAN_M_ALLAN, Route6_PokefanmAllanSeenText, Route6_PokefanmAllanBeatenText
	goto Route6_TrainerPokefanmAllan_Script

Route6_PokefanmAllanSeenText:
	.string "My TEDDIURSA is\n"
	.string "the cutest in the\l"
	.string "world.$"

Route6_PokefanmAllanBeatenText:
	.string "My TEDDIURSA!$"

Route6_TrainerPokefanmAllan_Script::
	message Route6_PokefanmAllanAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route6_PokefanmAllanAfterBattleText:
	.string "Look how adorable\n"
	.string "my TEDDIURSA acts!\p"
	.string "Isn't it cute\n"
	.string "enough to make\l"
	.string "your heart melt?$"

Route6PokefanMScript_Text_0:
	.string "The road is closed\n"
	.string "until the problem\p"
	.string "at the POWER PLANT\n"
	.string "is solved.$"

Route6UndergroundPathSign_Text_0:
	.string "UNDERGROUND PATH\p"
	.string "CERULEAN CITY -\n"
	.string "VERMILION CITY$"
