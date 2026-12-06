CeladonDeptStore6F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, CeladonDeptStore6FHideRooftopStairsCallback_Callback
	.byte 0


CeladonDeptStore6FSuperNerdScript::
	msgbox CeladonDeptStore6F_Text_CeladonDeptStore6FSuperNerdText, MSGBOX_NPC
	return


CeladonDeptStore6FYoungsterScript::
	msgbox CeladonDeptStore6F_Text_CeladonDeptStore6FYoungsterText, MSGBOX_NPC
	return


CeladonDeptStore6FDirectory::
	msgbox CeladonDeptStore6F_Text_CeladonDeptStore6FDirectoryText, MSGBOX_SIGN
	return


CeladonDeptStore6FHideRooftopStairsCallback_Callback::
	setmetatile 12, 0, 642, TRUE
	setmetatile 13, 0, 642, TRUE
	setmetatile 12, 1, 643, FALSE
	setmetatile 13, 1, 643, FALSE
	end

CeladonDeptStore6F_CeladonDeptStore1FElevatorButton::
	lockall
	goto Crystal_Std_ElevatorButtonScript

CeladonDeptStore6FVendingMachine::
	lockall
	message CeladonDeptStore6F_CeladonVendingText
	waitmessage
	goto CeladonDeptStore6FVendingMachine_Start


CeladonDeptStore6FVendingMachine_Start::
	showmoneybox 0, 0, 0
	multichoicedefault 0, 2, MULTI_CRYSTAL_CELADONDEPTSTORE6FVENDINGMACHINE_MENUHEADER, 0, FALSE
	addvar VAR_RESULT, 1
	compare VAR_RESULT, 1
	goto_if_eq CeladonDeptStore6FVendingMachine_FreshWater
	compare VAR_RESULT, 2
	goto_if_eq CeladonDeptStore6FVendingMachine_SodaPop
	compare VAR_RESULT, 3
	goto_if_eq CeladonDeptStore6FVendingMachine_Lemonade
	closemessage
	hidemoneybox
	releaseall
	end

CeladonDeptStore6FVendingMachine_FreshWater::
	checkmoney 200, 0
	compare VAR_RESULT, FALSE
	goto_if_eq CeladonDeptStore6FVendingMachine_NotEnoughMoney
	additem ITEM_FRESH_WATER, 1
	compare VAR_RESULT, FALSE
	goto_if_eq CeladonDeptStore6FVendingMachine_NotEnoughSpace
	removemoney 200, 0
	bufferitemname 0, ITEM_FRESH_WATER
	goto CeladonDeptStore6FVendingMachine_VendItem

CeladonDeptStore6FVendingMachine_SodaPop::
	checkmoney 300, 0
	compare VAR_RESULT, FALSE
	goto_if_eq CeladonDeptStore6FVendingMachine_NotEnoughMoney
	additem ITEM_SODA_POP, 1
	compare VAR_RESULT, FALSE
	goto_if_eq CeladonDeptStore6FVendingMachine_NotEnoughSpace
	removemoney 300, 0
	bufferitemname 0, ITEM_SODA_POP
	goto CeladonDeptStore6FVendingMachine_VendItem

CeladonDeptStore6FVendingMachine_Lemonade::
	checkmoney 350, 0
	compare VAR_RESULT, FALSE
	goto_if_eq CeladonDeptStore6FVendingMachine_NotEnoughMoney
	additem ITEM_LEMONADE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq CeladonDeptStore6FVendingMachine_NotEnoughSpace
	removemoney 350, 0
	bufferitemname 0, ITEM_LEMONADE
	goto CeladonDeptStore6FVendingMachine_VendItem

CeladonDeptStore6FVendingMachine_NotEnoughMoney::
	message CeladonDeptStore6F_CeladonVendingNoMoneyText
	waitmessage
	waitbuttonpress
	goto CeladonDeptStore6FVendingMachine_Start

CeladonDeptStore6FVendingMachine_NotEnoughSpace::
	message CeladonDeptStore6F_CeladonVendingNoSpaceText
	waitmessage
	waitbuttonpress
	goto CeladonDeptStore6FVendingMachine_Start

CeladonDeptStore6FVendingMachine_VendItem::
	delay 20
	playse SE_DOOR
	message CeladonDeptStore6F_CeladonClangText
	waitmessage
	waitbuttonpress
	goto CeladonDeptStore6FVendingMachine_Start
