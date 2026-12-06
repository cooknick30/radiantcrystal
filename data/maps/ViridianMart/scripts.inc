ViridianMart_MapScripts::
	.byte 0


ViridianMartLassScript::
	msgbox ViridianMart_Text_ViridianMartLassText, MSGBOX_NPC
	return


ViridianMartCooltrainerMScript::
	msgbox ViridianMart_Text_ViridianMartCooltrainerMText, MSGBOX_NPC
	return


	.align 2
ViridianMart_MartViridian:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_FLOWER_MAIL
	.2byte ITEM_NONE

ViridianMartClerkScript::
	lock
	message gText_HowMayIHelpYou
	waitmessage
	pokemart ViridianMart_MartViridian
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end
