SaffronMart_MapScripts::
	.byte 0


SaffronMartCooltrainerMScript::
	msgbox SaffronMart_Text_SaffronMartCooltrainerMText, MSGBOX_NPC
	return


SaffronMartCooltrainerFScript::
	msgbox SaffronMart_Text_SaffronMartCooltrainerFText, MSGBOX_NPC
	return


	.align 2
SaffronMart_MartSaffron:
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_MAX_POTION
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_X_ATTACK
	.2byte ITEM_X_DEFEND
	.2byte ITEM_FLOWER_MAIL
	.2byte ITEM_NONE

SaffronMartClerkScript::
	lock
	message gText_HowMayIHelpYou
	waitmessage
	pokemart SaffronMart_MartSaffron
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end
