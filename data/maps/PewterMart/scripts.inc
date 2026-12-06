PewterMart_MapScripts::
	.byte 0


PewterMartYoungsterScript::
	msgbox PewterMart_Text_PewterMartYoungsterText, MSGBOX_NPC
	return


PewterMartSuperNerdScript::
	msgbox PewterMart_Text_PewterMartSuperNerdText, MSGBOX_NPC
	return


	.align 2
PewterMart_MartPewter:
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_NONE

PewterMartClerkScript::
	lock
	message gText_HowMayIHelpYou
	waitmessage
	pokemart PewterMart_MartPewter
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end
