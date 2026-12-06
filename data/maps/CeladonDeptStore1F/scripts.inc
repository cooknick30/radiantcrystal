CeladonDeptStore1F_MapScripts::
	.byte 0


CeladonDeptStore1FReceptionistScript::
	msgbox CeladonDeptStore1F_Text_CeladonDeptStore1FReceptionistText, MSGBOX_NPC
	return


CeladonDeptStore1FGentlemanScript::
	msgbox CeladonDeptStore1F_Text_CeladonDeptStore1FGentlemanText, MSGBOX_NPC
	return


CeladonDeptStore1FTeacherScript::
	msgbox CeladonDeptStore1F_Text_CeladonDeptStore1FTeacherText, MSGBOX_NPC
	return


CeladonDeptStore1FDirectory::
	msgbox CeladonDeptStore1F_Text_CeladonDeptStore1FDirectoryText, MSGBOX_SIGN
	return


CeladonDeptStore1FElevatorButton::
	lockall
	goto Crystal_Std_ElevatorButtonScript
