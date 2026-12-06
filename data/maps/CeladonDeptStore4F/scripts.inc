CeladonDeptStore4F_MapScripts::
	.byte 0


CeladonDeptStore4FSuperNerdScript::
	msgbox CeladonDeptStore4F_Text_CeladonDeptStore4FSuperNerdText, MSGBOX_NPC
	return


CeladonDeptStore4FYoungsterScript::
	msgbox CeladonDeptStore4F_Text_CeladonDeptStore4FYoungsterText, MSGBOX_NPC
	return


CeladonDeptStore4FDirectory::
	msgbox CeladonDeptStore4F_Text_CeladonDeptStore4FDirectoryText, MSGBOX_SIGN
	return


	.align 2
CeladonDeptStore4F_MartCeladon4F:
	.2byte ITEM_POKE_DOLL
	.2byte ITEM_LOVELY_MAIL
	.2byte ITEM_SURF_MAIL
	.2byte ITEM_NONE

CeladonDeptStore4FClerkScript::
	lock
	faceplayer
	message gText_HowMayIHelpYou
	waitmessage
	pokemart CeladonDeptStore4F_MartCeladon4F
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

CeladonDeptStore4FElevatorButton::
	lockall
	goto Crystal_Std_ElevatorButtonScript
