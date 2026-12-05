CeruleanMart_MapScripts::
	.byte 0


CeruleanMart_CooltrainerM::
	msgbox CeruleanMart_CooltrainerM_Text_0, MSGBOX_NPC
	return


CeruleanMart_CooltrainerF::
	msgbox CeruleanMart_CooltrainerF_Text_0, MSGBOX_NPC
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

CeruleanMart_CooltrainerM_Text_0:
	.string "You'll run into\n"
	.string "many trainers on\p"
	.string "the way to CERU-\n"
	.string "LEAN's CAPE.\p"
	.string "They want to see\n"
	.string "how they stack\p"
	.string "up against other\n"
	.string "trainers.$"

CeruleanMart_CooltrainerF_Text_0:
	.string "MISTY is about the\n"
	.string "only person in\p"
	.string "town who can beat\n"
	.string "the trainers at\l"
	.string "CERULEAN's CAPE.$"
