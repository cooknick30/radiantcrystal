OlivineMart_MapScripts::
	.byte 0


OlivineMartCooltrainerFScript::
	msgbox OlivineMartCooltrainerFScript_Text_0, MSGBOX_NPC
	return


OlivineMartLassScript::
	msgbox OlivineMartLassScript_Text_0, MSGBOX_NPC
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

OlivineMartCooltrainerFScript_Text_0:
	.string "Do your POKéMON\n"
	.string "already know the\p"
	.string "move for carrying\n"
	.string "people on water?$"

OlivineMartLassScript_Text_0:
	.string "My BUTTERFREE came\n"
	.string "from my boyfriend\l"
	.string "overseas.\p"
	.string "It carried some\n"
	.string "MAIL from him.\p"
	.string "Want to know what\n"
	.string "it says?\p"
	.string "Let's see… Nope!\n"
	.string "It's a secret!$"
