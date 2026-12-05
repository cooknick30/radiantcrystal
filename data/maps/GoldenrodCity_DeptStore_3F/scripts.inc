GoldenrodCity_DeptStore_3F_MapScripts::
	.byte 0


GoldenrodDeptStore3FSuperNerdScript::
	msgbox GoldenrodDeptStore3FSuperNerdScript_Text_0, MSGBOX_NPC
	return


GoldenrodDeptStore3FRockerScript::
	msgbox GoldenrodDeptStore3FRockerScript_Text_0, MSGBOX_NPC
	return


GoldenrodDeptStore3FDirectory::
	msgbox GoldenrodDeptStore3FDirectory_Text_0, MSGBOX_SIGN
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

GoldenrodDeptStore3FSuperNerdScript_Text_0:
	.string "I, I, I'm really\n"
	.string "impatient!\p"
	.string "I use X SPEED in\n"
	.string "battle to speed up\l"
	.string "my POKéMON.$"

GoldenrodDeptStore3FRockerScript_Text_0:
	.string "Hey! When you bat-\n"
	.string "tle, do you use X\l"
	.string "SPECIAL?\p"
	.string "It's awesome. It\n"
	.string "really jacks up\l"
	.string "SPECIAL ATTACK!$"

GoldenrodDeptStore3FDirectory_Text_0:
	.string "For Victory\n"
	.string "Seekers\p"
	.string "3F BATTLE\n"
	.string "   COLLECTION$"
