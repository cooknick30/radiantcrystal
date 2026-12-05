GoldenrodCity_DeptStore_6F_MapScripts::
	.byte 0


GoldenrodDeptStore6FLassScript::
	msgbox GoldenrodDeptStore6FLassScript_Text_0, MSGBOX_NPC
	return


GoldenrodDeptStore6FSuperNerdScript::
	msgbox GoldenrodDeptStore6FSuperNerdScript_Text_0, MSGBOX_NPC
	return


GoldenrodDeptStore6FDirectory::
	msgbox GoldenrodDeptStore6FDirectory_Text_0, MSGBOX_SIGN
	return


GoldenrodDeptStore6FElevatorButton::
	lockall
	goto Crystal_Std_ElevatorButtonScript

GoldenrodDeptStore6F_GoldenrodVendingMachine::
	lockall
	message GoldenrodDeptStore6F_GoldenrodVendingText
	waitmessage
	goto GoldenrodDeptStore6F_GoldenrodVendingMachine_Start

GoldenrodDeptStore6F_GoldenrodVendingText:
	.string "A vending machine!\n"
	.string "Here's the menu.$"

GoldenrodDeptStore6F_GoldenrodVendingMachine_Start::
	showmoneybox 0, 0, 0
	@ TODO: loadmenu .MenuHeader
	@ TODO: verticalmenu
	@ TODO: closewindow
	compare VAR_RESULT, 1
	goto_if_eq GoldenrodDeptStore6F_GoldenrodVendingMachine_FreshWater
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodDeptStore6F_GoldenrodVendingMachine_SodaPop
	compare VAR_RESULT, 3
	goto_if_eq GoldenrodDeptStore6F_GoldenrodVendingMachine_Lemonade
	closemessage
	hidemoneybox
	releaseall
	end

GoldenrodDeptStore6F_GoldenrodVendingMachine_FreshWater::
	checkmoney 200, 0
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodDeptStore6F_GoldenrodVendingMachine_NotEnoughMoney
	additem ITEM_FRESH_WATER, 1
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodDeptStore6F_GoldenrodVendingMachine_NotEnoughSpace
	removemoney 200, 0
	bufferitemname 0, ITEM_FRESH_WATER
	goto GoldenrodDeptStore6F_GoldenrodVendingMachine_VendItem

GoldenrodDeptStore6F_GoldenrodVendingMachine_SodaPop::
	checkmoney 300, 0
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodDeptStore6F_GoldenrodVendingMachine_NotEnoughMoney
	additem ITEM_SODA_POP, 1
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodDeptStore6F_GoldenrodVendingMachine_NotEnoughSpace
	removemoney 300, 0
	bufferitemname 0, ITEM_SODA_POP
	goto GoldenrodDeptStore6F_GoldenrodVendingMachine_VendItem

GoldenrodDeptStore6F_GoldenrodVendingMachine_Lemonade::
	checkmoney 350, 0
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodDeptStore6F_GoldenrodVendingMachine_NotEnoughMoney
	additem ITEM_LEMONADE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodDeptStore6F_GoldenrodVendingMachine_NotEnoughSpace
	removemoney 350, 0
	bufferitemname 0, ITEM_LEMONADE
	goto GoldenrodDeptStore6F_GoldenrodVendingMachine_VendItem

GoldenrodDeptStore6F_GoldenrodVendingMachine_NotEnoughMoney::
	message GoldenrodDeptStore6F_GoldenrodVendingNoMoneyText
	waitmessage
	waitbuttonpress
	goto GoldenrodDeptStore6F_GoldenrodVendingMachine_Start

GoldenrodDeptStore6F_GoldenrodVendingMachine_NotEnoughSpace::
	message GoldenrodDeptStore6F_GoldenrodVendingNoSpaceText
	waitmessage
	waitbuttonpress
	goto GoldenrodDeptStore6F_GoldenrodVendingMachine_Start

GoldenrodDeptStore6F_GoldenrodVendingMachine_VendItem::
	delay 20
	playse SE_DOOR
	message GoldenrodDeptStore6F_GoldenrodClangText
	waitmessage
	waitbuttonpress
	goto GoldenrodDeptStore6F_GoldenrodVendingMachine_Start

GoldenrodDeptStore6F_GoldenrodVendingNoMoneyText:
	.string "Oops, not enough\n"
	.string "money.$"

GoldenrodDeptStore6F_GoldenrodVendingNoSpaceText:
	.string "There's no more\n"
	.string "room for stuff.$"

GoldenrodDeptStore6F_GoldenrodClangText:
	.string "Clang! A can of\n"
	.string "{STR_VAR_1}\l"
	.string "popped out!$"

GoldenrodDeptStore6FLassScript_Text_0:
	.string "Do you listen to\n"
	.string "LUCKY CHANNEL?\p"
	.string "If you want to\n"
	.string "win, trade POKéMON\p"
	.string "with as many peo-\n"
	.string "ple as possible to\p"
	.string "get different ID\n"
	.string "numbers.$"

GoldenrodDeptStore6FSuperNerdScript_Text_0:
	.string "If you're tired,\n"
	.string "try the vending\l"
	.string "machine's drinks.\p"
	.string "Your POKéMON will\n"
	.string "love them too.$"

GoldenrodDeptStore6FDirectory_Text_0:
	.string "Take a Break from\n"
	.string "Shopping!\p"
	.string "6F TRANQUIL SQUARE$"
