LavenderMart_MapScripts::
	.byte 0


LavenderMartPokefanMScript::
	msgbox LavenderMartPokefanMScript_Text_0, MSGBOX_NPC
	return


LavenderMartRockerScript::
	msgbox LavenderMartRockerScript_Text_0, MSGBOX_NPC
	return


	.align 2
LavenderMart_MartLavender:
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_NONE

LavenderMartClerkScript::
	lock
	message gText_HowMayIHelpYou
	waitmessage
	pokemart LavenderMart_MartLavender
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

LavenderMartPokefanMScript_Text_0:
	.string "REPEL is a neces-\n"
	.string "sity if you are\p"
	.string "going to explore a\n"
	.string "cave.\p"
	.string "Even though I like\n"
	.string "exploring, I still\p"
	.string "haven't made it to\n"
	.string "all the caves.$"

LavenderMartRockerScript_Text_0:
	.string "I heard about a\n"
	.string "craftsman who\p"
	.string "makes custom BALLS\n"
	.string "in the JOHTO town\p"
	.string "of AZALEA. I wish\n"
	.string "I had some.$"
