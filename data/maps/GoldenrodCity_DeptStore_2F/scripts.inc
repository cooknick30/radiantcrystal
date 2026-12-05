GoldenrodCity_DeptStore_2F_MapScripts::
	.byte 0


GoldenrodDeptStore2FYoungsterScript::
	msgbox GoldenrodDeptStore2FYoungsterScript_Text_0, MSGBOX_NPC
	return


GoldenrodDeptStore2FCooltrainerFScript::
	msgbox GoldenrodDeptStore2FCooltrainerFScript_Text_0, MSGBOX_NPC
	return


GoldenrodDeptStore2FGentlemanScript::
	msgbox GoldenrodDeptStore2FGentlemanScript_Text_0, MSGBOX_NPC
	return


GoldenrodDeptStore2FDirectory::
	msgbox GoldenrodDeptStore2FDirectory_Text_0, MSGBOX_SIGN
	return


	.align 2
GoldenrodDeptStore2F_MartGoldenrod2F1:
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_NONE

GoldenrodDeptStore2FClerk1Script::
	lock
	faceplayer
	message gText_HowMayIHelpYou
	waitmessage
	pokemart GoldenrodDeptStore2F_MartGoldenrod2F1
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

	.align 2
GoldenrodDeptStore2F_MartGoldenrod2F2:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_REPEL
	.2byte ITEM_REVIVE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_POKE_DOLL
	.2byte ITEM_FLOWER_MAIL
	.2byte ITEM_NONE

GoldenrodDeptStore2FClerk2Script::
	lock
	faceplayer
	message gText_HowMayIHelpYou
	waitmessage
	pokemart GoldenrodDeptStore2F_MartGoldenrod2F2
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

GoldenrodDeptStore2FElevatorButton::
	lockall
	goto Crystal_Std_ElevatorButtonScript

GoldenrodDeptStore2FYoungsterScript_Text_0:
	.string "POKéGEAR can store\n"
	.string "up to ten phone\l"
	.string "numbers.\p"
	.string "It's hard to de-\n"
	.string "cide which numbers\l"
	.string "to keep.$"

GoldenrodDeptStore2FCooltrainerFScript_Text_0:
	.string "I got my ABRA at\n"
	.string "the GAME CORNER.\p"
	.string "Now it's my best\n"
	.string "partner.$"

GoldenrodDeptStore2FGentlemanScript_Text_0:
	.string "This DEPT.STORE\n"
	.string "makes me realize\p"
	.string "that GOLDENROD is\n"
	.string "a big city.\p"
	.string "The selection here\n"
	.string "is unmatched any-\l"
	.string "where else.$"

GoldenrodDeptStore2FDirectory_Text_0:
	.string "Your Travel\n"
	.string "Companion\p"
	.string "2F TRAINER'S\n"
	.string "   MARKET$"
