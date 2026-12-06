EcruteakMart_MapScripts::
	.byte 0


EcruteakMartSuperNerdScript::
	msgbox EcruteakMart_Text_EcruteakMartSuperNerdText, MSGBOX_NPC
	return


EcruteakMartGrannyScript::
	msgbox EcruteakMart_Text_EcruteakMartGrannyText, MSGBOX_NPC
	return


	.align 2
EcruteakMart_MartEcruteak:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_NONE

EcruteakMartClerkScript::
	lock
	message gText_HowMayIHelpYou
	waitmessage
	pokemart EcruteakMart_MartEcruteak
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end
