GoldenrodCity_DeptStore_2F_MapScripts::
	.byte 0


GoldenrodDeptStore2FYoungsterScript::
	msgbox GoldenrodDeptStore2F_Text_GoldenrodDeptStore2FYoungsterText, MSGBOX_NPC
	return


GoldenrodDeptStore2FCooltrainerFScript::
	msgbox GoldenrodDeptStore2F_Text_GoldenrodDeptStore2FCooltrainerFText, MSGBOX_NPC
	return


GoldenrodDeptStore2FGentlemanScript::
	msgbox GoldenrodDeptStore2F_Text_GoldenrodDeptStore2FGentlemanText, MSGBOX_NPC
	return


GoldenrodDeptStore2FDirectory::
	msgbox GoldenrodDeptStore2F_Text_GoldenrodDeptStore2FDirectoryText, MSGBOX_SIGN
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
