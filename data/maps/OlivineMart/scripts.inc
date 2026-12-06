OlivineMart_MapScripts::
	.byte 0


OlivineMartCooltrainerFScript::
	msgbox OlivineMart_Text_OlivineMartCooltrainerFText, MSGBOX_NPC
	return


OlivineMartLassScript::
	msgbox OlivineMart_Text_OlivineMartLassText, MSGBOX_NPC
	return


	.align 2
OlivineMart_MartOlivine:
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_SURF_MAIL
	.2byte ITEM_NONE

OlivineMartClerkScript::
	lock
	message gText_HowMayIHelpYou
	waitmessage
	pokemart OlivineMart_MartOlivine
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end
