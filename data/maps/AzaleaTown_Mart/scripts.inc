AzaleaTown_Mart_MapScripts::
	.byte 0


AzaleaMartCooltrainerMScript::
	msgbox AzaleaMart_Text_AzaleaMartCooltrainerMText, MSGBOX_NPC
	return


AzaleaMartBugCatcherScript::
	msgbox AzaleaMart_Text_AzaleaMartBugCatcherText, MSGBOX_NPC
	return


	.align 2
AzaleaMart_MartAzalea:
	.2byte ITEM_CHARCOAL
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_REPEL
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_FLOWER_MAIL
	.2byte ITEM_NONE

AzaleaMartClerkScript::
	lock
	message gText_HowMayIHelpYou
	waitmessage
	pokemart AzaleaMart_MartAzalea
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end
