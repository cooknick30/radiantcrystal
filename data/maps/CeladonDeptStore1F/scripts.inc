CeladonDeptStore1F_MapScripts::
	.byte 0


CeladonDeptStore1FReceptionistScript::
	msgbox CeladonDeptStore1FReceptionistScript_Text_0, MSGBOX_NPC
	return


CeladonDeptStore1FGentlemanScript::
	msgbox CeladonDeptStore1FGentlemanScript_Text_0, MSGBOX_NPC
	return


CeladonDeptStore1FTeacherScript::
	msgbox CeladonDeptStore1FTeacherScript_Text_0, MSGBOX_NPC
	return


CeladonDeptStore1FDirectory::
	msgbox CeladonDeptStore1FDirectory_Text_0, MSGBOX_SIGN
	return


CeladonDeptStore1FElevatorButton::
	lockall
	goto Crystal_Std_ElevatorButtonScript

CeladonDeptStore1FReceptionistScript_Text_0:
	.string "Hello! Welcome to\n"
	.string "CELADON DEPT.\l"
	.string "STORE!\p"
	.string "The directory is\n"
	.string "on the wall.$"

CeladonDeptStore1FGentlemanScript_Text_0:
	.string "This DEPT.STORE is\n"
	.string "part of the same\p"
	.string "chain as the one\n"
	.string "in GOLDENROD CITY.\p"
	.string "They were both\n"
	.string "renovated at the\l"
	.string "same time.$"

CeladonDeptStore1FTeacherScript_Text_0:
	.string "This is my first\n"
	.string "time here.\p"
	.string "It's so big…\p"
	.string "I'm afraid I'll\n"
	.string "get lost.$"

CeladonDeptStore1FDirectory_Text_0:
	.string "1F: SERVICE\n"
	.string "    COUNTER\p"
	.string "2F: TRAINER'S\n"
	.string "    MARKET\p"
	.string "3F: TM SHOP\p"
	.string "4F: WISEMAN GIFTS\p"
	.string "5F: DRUG STORE\p"
	.string "6F: ROOFTOP\n"
	.string "    SQUARE$"
