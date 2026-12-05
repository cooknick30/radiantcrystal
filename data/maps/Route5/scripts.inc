Route5_MapScripts::
	.byte 0


Route5PokefanMScript::
	msgbox Route5PokefanMScript_Text_0, MSGBOX_NPC
	return


Route5UndergroundPathSign::
	msgbox Route5UndergroundPathSign_Text_0, MSGBOX_SIGN
	return


HouseForSaleSign::
	msgbox HouseForSaleSign_Text_0, MSGBOX_SIGN
	return


Route5PokefanMScript_Text_0:
	.string "The road is closed\n"
	.string "until the problem\p"
	.string "at the POWER PLANT\n"
	.string "is solved.$"

Route5UndergroundPathSign_Text_0:
	.string "UNDERGROUND PATH\p"
	.string "CERULEAN CITY -\n"
	.string "VERMILION CITY$"

HouseForSaleSign_Text_0:
	.string "What's this?\p"
	.string "House for Sale…\n"
	.string "Nobody lives here.$"
