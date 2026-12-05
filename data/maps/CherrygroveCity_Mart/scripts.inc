CherrygroveCity_Mart_MapScripts::
	.byte 0


CherrygroveMartYoungsterScript::
	msgbox CherrygroveMartYoungsterScript_Text_0, MSGBOX_NPC
	return


	.align 2
CherrygroveMart_MartCherrygrove:
	.2byte ITEM_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_NONE

CherrygroveMartClerkScript::
	lock
	goto_if_set FLAG_GAVE_MYSTERY_EGG_TO_ELM, CherrygroveMartClerkScript_PokeBallsInStock
	message gText_HowMayIHelpYou
	waitmessage
	pokemart CherrygroveMart_MartCherrygrove
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

	.align 2
CherrygroveMart_MartCherrygroveDex:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_NONE

CherrygroveMartClerkScript_PokeBallsInStock::
	message gText_HowMayIHelpYou
	waitmessage
	pokemart CherrygroveMart_MartCherrygroveDex
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

CherrygroveMartCooltrainerMScript::
	lock
	faceplayer
	goto_if_set FLAG_GAVE_MYSTERY_EGG_TO_ELM, CherrygroveMartCooltrainerMScript_PokeBallsInStock
	message CherrygroveMartCooltrainerMText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CherrygroveMartCooltrainerMScript_PokeBallsInStock::
	message CherrygroveMartCooltrainerMText_PokeBallsInStock
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CherrygroveMartCooltrainerMText:
	.string "They're fresh out\n"
	.string "of POKé BALLS!\p"
	.string "When will they get\n"
	.string "more of them?$"

CherrygroveMartCooltrainerMText_PokeBallsInStock:
	.string "POKé BALLS are in\n"
	.string "stock! Now I can\l"
	.string "catch POKéMON!$"

CherrygroveMartYoungsterScript_Text_0:
	.string "When I was walking\n"
	.string "in the grass, a\p"
	.string "bug POKéMON poi-\n"
	.string "soned my POKéMON!\p"
	.string "I just kept going,\n"
	.string "but then my\l"
	.string "POKéMON fainted.\p"
	.string "You should keep an\n"
	.string "ANTIDOTE with you.$"
