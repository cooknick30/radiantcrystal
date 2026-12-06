CeruleanMart_MapScripts::
	.byte 0


CeruleanMart_CooltrainerM::
	msgbox CeruleanMart_Text_CeruleanMart_CooltrainerMText, MSGBOX_NPC
	return


CeruleanMart_CooltrainerF::
	msgbox CeruleanMart_Text_CeruleanMart_CooltrainerFText, MSGBOX_NPC
	return


	.align 2
CeruleanMart_MartCerulean:
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_X_DEFEND
	.2byte ITEM_X_ATTACK
	.2byte ITEM_DIRE_HIT
	.2byte ITEM_SURF_MAIL
	.2byte ITEM_NONE

CeruleanMart_Clerk::
	lock
	message gText_HowMayIHelpYou
	waitmessage
	pokemart CeruleanMart_MartCerulean
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end
