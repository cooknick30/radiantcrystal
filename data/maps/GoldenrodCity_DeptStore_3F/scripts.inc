GoldenrodCity_DeptStore_3F_MapScripts::
	.byte 0


GoldenrodDeptStore3FSuperNerdScript::
	msgbox GoldenrodDeptStore3F_Text_GoldenrodDeptStore3FSuperNerdText, MSGBOX_NPC
	return


GoldenrodDeptStore3FRockerScript::
	msgbox GoldenrodDeptStore3F_Text_GoldenrodDeptStore3FRockerText, MSGBOX_NPC
	return


GoldenrodDeptStore3FDirectory::
	msgbox GoldenrodDeptStore3F_Text_GoldenrodDeptStore3FDirectoryText, MSGBOX_SIGN
	return


	.align 2
GoldenrodDeptStore3F_MartGoldenrod3F:
	.2byte ITEM_X_SPEED
	.2byte ITEM_X_SPECIAL
	.2byte ITEM_X_DEFEND
	.2byte ITEM_X_ATTACK
	.2byte ITEM_DIRE_HIT
	.2byte ITEM_GUARD_SPEC
	.2byte ITEM_X_ACCURACY
	.2byte ITEM_NONE

GoldenrodDeptStore3FClerkScript::
	lock
	faceplayer
	message gText_HowMayIHelpYou
	waitmessage
	pokemart GoldenrodDeptStore3F_MartGoldenrod3F
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

GoldenrodDeptStore3FElevatorButton::
	lockall
	goto Crystal_Std_ElevatorButtonScript
