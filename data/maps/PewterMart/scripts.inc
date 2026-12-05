PewterMart_MapScripts::
	.byte 0


PewterMartYoungsterScript::
	msgbox PewterMartYoungsterScript_Text_0, MSGBOX_NPC
	return


PewterMartSuperNerdScript::
	msgbox PewterMartSuperNerdScript_Text_0, MSGBOX_NPC
	return


	.align 2
PewterMart_MartPewter:
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_NONE

PewterMartClerkScript::
	lock
	message gText_HowMayIHelpYou
	waitmessage
	pokemart PewterMart_MartPewter
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

PewterMartYoungsterScript_Text_0:
	.string "Hi! Check out my\n"
	.string "GYARADOS!\p"
	.string "I raised it from a\n"
	.string "MAGIKARP. I can't\p"
	.string "believe how strong\n"
	.string "it has become.$"

PewterMartSuperNerdScript_Text_0:
	.string "There once was a\n"
	.string "weird old man who\l"
	.string "sold MAGIKARP.\p"
	.string "He was saying the\n"
	.string "MAGIKARP from the\p"
	.string "LAKE OF RAGE were\n"
	.string "excellent.$"
