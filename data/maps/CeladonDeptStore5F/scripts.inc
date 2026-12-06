CeladonDeptStore5F_MapScripts::
	.byte 0


CeladonDeptStore5FGentlemanScript::
	msgbox CeladonDeptStore5F_Text_CeladonDeptStore5FGentlemanText, MSGBOX_NPC
	return


CeladonDeptStore5FSailorScript::
	msgbox CeladonDeptStore5F_Text_CeladonDeptStore5FSailorText, MSGBOX_NPC
	return


CeladonDeptStore5FTeacherScript::
	msgbox CeladonDeptStore5F_Text_CeladonDeptStore5FTeacherText, MSGBOX_NPC
	return


CeladonDeptStore5FDirectory::
	msgbox CeladonDeptStore5F_Text_CeladonDeptStore5FDirectoryText, MSGBOX_SIGN
	return


	.align 2
CeladonDeptStore5F_MartCeladon5F1:
	.2byte ITEM_HP_UP
	.2byte ITEM_PROTEIN
	.2byte ITEM_IRON
	.2byte ITEM_CARBOS
	.2byte ITEM_CALCIUM
	.2byte ITEM_NONE

CeladonDeptStore5FClerk1Script::
	lock
	faceplayer
	message gText_HowMayIHelpYou
	waitmessage
	pokemart CeladonDeptStore5F_MartCeladon5F1
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

	.align 2
CeladonDeptStore5F_MartCeladon5F2:
	.2byte ITEM_X_ACCURACY
	.2byte ITEM_GUARD_SPEC
	.2byte ITEM_DIRE_HIT
	.2byte ITEM_X_ATTACK
	.2byte ITEM_X_DEFEND
	.2byte ITEM_X_SPEED
	.2byte ITEM_X_SPECIAL
	.2byte ITEM_NONE

CeladonDeptStore5FClerk2Script::
	lock
	faceplayer
	message gText_HowMayIHelpYou
	waitmessage
	pokemart CeladonDeptStore5F_MartCeladon5F2
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

CeladonDeptStore5FElevatorButton::
	lockall
	goto Crystal_Std_ElevatorButtonScript
