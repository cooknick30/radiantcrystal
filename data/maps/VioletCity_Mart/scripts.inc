VioletCity_Mart_MapScripts::
	.byte 0


VioletMartGrannyScript::
	msgbox VioletMart_Text_VioletMartGrannyText, MSGBOX_NPC
	return


VioletMartCooltrainerMScript::
	msgbox VioletMart_Text_VioletMartCooltrainerMText, MSGBOX_NPC
	return


	.align 2
VioletMart_MartViolet:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_X_DEFEND
	.2byte ITEM_X_ATTACK
	.2byte ITEM_X_SPEED
	.2byte ITEM_FLOWER_MAIL
	.2byte ITEM_NONE

VioletMartClerkScript::
	lock
	message gText_HowMayIHelpYou
	waitmessage
	pokemart VioletMart_MartViolet
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end
