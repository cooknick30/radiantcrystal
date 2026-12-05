FuchsiaMart_MapScripts::
	.byte 0


FuchsiaMartFisherScript::
	msgbox FuchsiaMartFisherScript_Text_0, MSGBOX_NPC
	return


FuchsiaMartCooltrainerFScript::
	msgbox FuchsiaMartCooltrainerFScript_Text_0, MSGBOX_NPC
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

FuchsiaMartFisherScript_Text_0:
	.string "I was hoping to\n"
	.string "buy some SAFARI\p"
	.string "ZONE souvenirs,\n"
	.string "but it's closed…$"

FuchsiaMartCooltrainerFScript_Text_0:
	.string "The SAFARI ZONE\n"
	.string "WARDEN's grand-\l"
	.string "daughter lives in\l"
	.string "town.$"
