AzaleaTown_Mart_MapScripts::
	.byte 0


AzaleaMartCooltrainerMScript::
	msgbox AzaleaMartCooltrainerMScript_Text_0, MSGBOX_NPC
	return


AzaleaMartBugCatcherScript::
	msgbox AzaleaMartBugCatcherScript_Text_0, MSGBOX_NPC
	return


	.align 2
AzaleaMart_MartAzalea:
	.2byte ITEM_CHARCOAL
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_REPEL
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_FLOWER_MAIL
	.2byte ITEM_NONE

AzaleaMartClerkScript::
	lock
	message gText_HowMayIHelpYou
	waitmessage
	pokemart AzaleaMart_MartAzalea
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

AzaleaMartCooltrainerMScript_Text_0:
	.string "There's no GREAT\n"
	.string "BALL here. POKé\p"
	.string "BALLS will have\n"
	.string "to do.\p"
	.string "I wish KURT would\n"
	.string "make me some of\l"
	.string "his custom BALLS.$"

AzaleaMartBugCatcherScript_Text_0:
	.string "A GREAT BALL is\n"
	.string "better for catch-\l"
	.string "ing POKéMON than a\l"
	.string "POKé BALL.\p"
	.string "But KURT's might\n"
	.string "be better some-\l"
	.string "times.$"
