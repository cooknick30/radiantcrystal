VioletCity_Mart_MapScripts::
	.byte 0


VioletMartGrannyScript::
	msgbox VioletMartGrannyScript_Text_0, MSGBOX_NPC
	return


VioletMartCooltrainerMScript::
	msgbox VioletMartCooltrainerMScript_Text_0, MSGBOX_NPC
	return


	.align 2
VioletMart_MartViolet:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_X_DEFEND
	.2byte ITEM_X_ATTACK
	.2byte ITEM_X_SPEED
	.2byte ITEM_FLOWER_MAIL
	.2byte ITEM_NONE

VioletMartClerkScript::
	lock
	message gText_HowMayIHelpYou
	waitmessage
	pokemart VioletMart_MartViolet
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

VioletMartGrannyScript_Text_0:
	.string "When you first\n"
	.string "catch a POKéMON,\l"
	.string "it may be weak.\p"
	.string "But it will even-\n"
	.string "tually grow to be\l"
	.string "strong.\p"
	.string "It's important to\n"
	.string "treat POKéMON with\l"
	.string "love.$"

VioletMartCooltrainerMScript_Text_0:
	.string "POKéMON can hold\n"
	.string "items like POTION\l"
	.string "and ANTIDOTE.\p"
	.string "But they don't\n"
	.string "appear to know how\p"
	.string "to use manmade\n"
	.string "items.$"
