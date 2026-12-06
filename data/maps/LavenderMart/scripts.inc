LavenderMart_MapScripts::
	.byte 0


LavenderMartPokefanMScript::
	msgbox LavenderMart_Text_LavenderMartPokefanMText, MSGBOX_NPC
	return


LavenderMartRockerScript::
	msgbox LavenderMart_Text_LavenderMartRockerText, MSGBOX_NPC
	return


	.align 2
LavenderMart_MartLavender:
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_NONE

LavenderMartClerkScript::
	lock
	message gText_HowMayIHelpYou
	waitmessage
	pokemart LavenderMart_MartLavender
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end
