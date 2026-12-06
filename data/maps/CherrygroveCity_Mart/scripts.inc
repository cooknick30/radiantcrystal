CherrygroveCity_Mart_MapScripts::
	.byte 0


CherrygroveMartYoungsterScript::
	msgbox CherrygroveMart_Text_CherrygroveMartYoungsterText, MSGBOX_NPC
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
