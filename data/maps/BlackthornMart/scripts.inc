BlackthornMart_MapScripts::
	.byte 0


BlackthornMartCooltrainerMScript::
	msgbox BlackthornMartCooltrainerMScript_Text_0, MSGBOX_NPC
	return


BlackthornMartBlackBeltScript::
	msgbox BlackthornMartBlackBeltScript_Text_0, MSGBOX_NPC
	return


	.align 2
BlackthornMart_MartBlackthorn:
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_MAX_POTION
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_X_DEFEND
	.2byte ITEM_X_ATTACK
	.2byte ITEM_NONE

BlackthornMartClerkScript::
	lock
	message gText_HowMayIHelpYou
	waitmessage
	pokemart BlackthornMart_MartBlackthorn
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

BlackthornMartCooltrainerMScript_Text_0:
	.string "You can't buy MAX\n"
	.string "REVIVE, but it\p"
	.string "fully restores a\n"
	.string "fainted POKéMON.\p"
	.string "Beware--it won't\n"
	.string "restore PP, the\p"
	.string "POWER POINTS\n"
	.string "needed for moves.$"

BlackthornMartBlackBeltScript_Text_0:
	.string "MAX REPEL keeps\n"
	.string "weak POKéMON away\l"
	.string "from you.\p"
	.string "It's the longest\n"
	.string "lasting of the\l"
	.string "REPEL sprays.$"
