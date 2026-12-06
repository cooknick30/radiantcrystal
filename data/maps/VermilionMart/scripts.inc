VermilionMart_MapScripts::
	.byte 0


VermilionMartSuperNerdScript::
	msgbox VermilionMart_Text_VermilionMartSuperNerdText, MSGBOX_NPC
	return


VermilionMartBeautyScript::
	msgbox VermilionMart_Text_VermilionMartBeautyText, MSGBOX_NPC
	return


	.align 2
VermilionMart_MartVermilion:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_LITEBLUEMAIL
	.2byte ITEM_NONE

VermilionMartClerkScript::
	lock
	message gText_HowMayIHelpYou
	waitmessage
	pokemart VermilionMart_MartVermilion
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end
