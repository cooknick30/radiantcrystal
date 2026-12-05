GoldenrodCity_DeptStore_1F_MapScripts::
	.byte 0


GoldenrodDeptStore1FReceptionistScript::
	msgbox GoldenrodDeptStore1FReceptionistScript_Text_0, MSGBOX_NPC
	return


GoldenrodDeptStore1FPokefanFScript::
	msgbox GoldenrodDeptStore1FPokefanFScript_Text_0, MSGBOX_NPC
	return


GoldenrodDeptStore1FBugCatcherScript::
	msgbox GoldenrodDeptStore1FBugCatcherScript_Text_0, MSGBOX_NPC
	return


GoldenrodDeptStore1FGentlemanScript::
	msgbox GoldenrodDeptStore1FGentlemanScript_Text_0, MSGBOX_NPC
	return


GoldenrodDeptStore1FDirectory::
	msgbox GoldenrodDeptStore1FDirectory_Text_0, MSGBOX_SIGN
	return


GoldenrodDeptStore1FElevatorButton::
	lockall
	goto Crystal_Std_ElevatorButtonScript

GoldenrodDeptStore1FReceptionistScript_Text_0:
	.string "Welcome to GOLDEN-\n"
	.string "ROD DEPT.STORE.$"

GoldenrodDeptStore1FPokefanFScript_Text_0:
	.string "I'm raring to shop\n"
	.string "again today!$"

GoldenrodDeptStore1FBugCatcherScript_Text_0:
	.string "Mom's good at\n"
	.string "bargain hunting.\p"
	.string "She always buys\n"
	.string "stuff at lower\l"
	.string "prices.$"

GoldenrodDeptStore1FGentlemanScript_Text_0:
	.string "The DEPT.STORE\n"
	.string "has a decent se-\l"
	.string "lection.\p"
	.string "But some items\n"
	.string "are only available\p"
	.string "as GAME CORNER\n"
	.string "prizes.$"

GoldenrodDeptStore1FDirectory_Text_0:
	.string "1F SERVICE COUNTER\p"
	.string "2F TRAINER'S\n"
	.string "   MARKET\p"
	.string "3F BATTLE\n"
	.string "   COLLECTION\p"
	.string "4F MEDICINE BOX\p"
	.string "5F TM CORNER\p"
	.string "6F TRANQUIL SQUARE\p"
	.string "ROOFTOP LOOKOUT$"
