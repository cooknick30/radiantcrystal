FuchsiaMart_MapScripts::
	.byte 0


FuchsiaMartFisherScript::
	msgbox FuchsiaMart_Text_FuchsiaMartFisherText, MSGBOX_NPC
	return


FuchsiaMartCooltrainerFScript::
	msgbox FuchsiaMart_Text_FuchsiaMartCooltrainerFText, MSGBOX_NPC
	return


	.align 2
FuchsiaMart_MartFuchsia:
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_FLOWER_MAIL
	.2byte ITEM_NONE

FuchsiaMartClerkScript::
	lock
	message gText_HowMayIHelpYou
	waitmessage
	pokemart FuchsiaMart_MartFuchsia
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end
