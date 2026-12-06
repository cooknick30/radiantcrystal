GoldenrodCity_DeptStore_6F_MapScripts::
	.byte 0


GoldenrodDeptStore6FLassScript::
	msgbox GoldenrodDeptStore6F_Text_GoldenrodDeptStore6FLassText, MSGBOX_NPC
	return


GoldenrodDeptStore6FSuperNerdScript::
	msgbox GoldenrodDeptStore6F_Text_GoldenrodDeptStore6FSuperNerdText, MSGBOX_NPC
	return


GoldenrodDeptStore6FDirectory::
	msgbox GoldenrodDeptStore6F_Text_GoldenrodDeptStore6FDirectoryText, MSGBOX_SIGN
	return


GoldenrodDeptStore6FElevatorButton::
	lockall
	goto Crystal_Std_ElevatorButtonScript

GoldenrodDeptStore6F_GoldenrodVendingMachine::
	lockall
	message GoldenrodDeptStore6F_GoldenrodVendingText
	waitmessage
	goto GoldenrodDeptStore6F_GoldenrodVendingMachine_Start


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
