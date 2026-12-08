GoldenrodCity_DeptStore_Rooftop_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, GoldenrodDeptStoreRoofCheckSaleChangeBlockCallback_Callback
	map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodDeptStoreRoofCheckSaleChangeClerkCallback_Callback
	.byte 0


GoldenrodDeptStoreRoofPokefanFScript::
	msgbox GoldenrodDeptStoreRoof_Text_GoldenrodDeptStoreRoofPokefanFText, MSGBOX_NPC
	return


GoldenrodDeptStoreRoofTwinScript::
	msgbox GoldenrodDeptStoreRoof_Text_GoldenrodDeptStoreRoofTwinText, MSGBOX_NPC
	return


GoldenrodDeptStoreRoofPokefanMScript::
	msgbox GoldenrodDeptStoreRoof_Text_GoldenrodDeptStoreRoofPokefanMText, MSGBOX_NPC
	return


GoldenrodDeptStoreRoofTeacherScript::
	msgbox GoldenrodDeptStoreRoof_Text_GoldenrodDeptStoreRoofTeacherText, MSGBOX_NPC
	return


GoldenrodDeptStoreRoofBugCatcherScript::
	msgbox GoldenrodDeptStoreRoof_Text_GoldenrodDeptStoreRoofBugCatcherText, MSGBOX_NPC
	return


Binoculars1::
	msgbox GoldenrodDeptStoreRoof_Text_Binoculars1Text, MSGBOX_SIGN
	return


Binoculars2::
	msgbox GoldenrodDeptStoreRoof_Text_Binoculars2Text, MSGBOX_SIGN
	return


Binoculars3::
	msgbox GoldenrodDeptStoreRoof_Text_Binoculars3Text, MSGBOX_SIGN
	return


PokeDollVendingMachine::
	msgbox GoldenrodDeptStoreRoof_Text_PokeDollVendingMachineText, MSGBOX_SIGN
	return


GoldenrodDeptStoreRoofCheckSaleChangeBlockCallback_Callback::
	goto_if_set FLAG_ENGINE_GOLDENROD_DEPT_STORE_SALE_IS_ON, GoldenrodDeptStoreRoofCheckSaleChangeBlockCallback_SaleIsOn_Callback
	end

GoldenrodDeptStoreRoofCheckSaleChangeBlockCallback_SaleIsOn_Callback::
	setmetatile 0, 2, 720, TRUE
	setmetatile 1, 2, 721, TRUE
	setmetatile 0, 3, 722, TRUE
	setmetatile 1, 3, 723, TRUE
	setmetatile 0, 4, 660, FALSE
	setmetatile 1, 4, 661, TRUE
	setmetatile 0, 5, 662, TRUE
	setmetatile 1, 5, 663, TRUE
	end

GoldenrodDeptStoreRoofCheckSaleChangeClerkCallback_Callback::
	goto_if_set FLAG_ENGINE_GOLDENROD_DEPT_STORE_SALE_IS_ON, GoldenrodDeptStoreRoofCheckSaleChangeClerkCallback_ChangeClerk_Callback
	setflag FLAG_GOLDENROD_SALE_OFF
	clearflag FLAG_GOLDENROD_SALE_ON
	end

GoldenrodDeptStoreRoofCheckSaleChangeClerkCallback_ChangeClerk_Callback::
	clearflag FLAG_GOLDENROD_SALE_OFF
	setflag FLAG_GOLDENROD_SALE_ON
	end

GoldenrodDeptStoreRoofClerkScript::
	lock
	special GoldenrodRooftopSale
	waitstate
	closemessage
	releaseall
	end

GoldenrodDeptStoreRoofFisherScript::
	lock
	faceplayer
	message GoldenrodDeptStoreRoofFisherText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 3, DIR_NORTH
	releaseall
	end


GoldenrodDeptStoreRoofSuperNerdScript::
	lock
	message GoldenrodDeptStoreRoofSuperNerdOhWowText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 5, DIR_NORTH
	message GoldenrodDeptStoreRoofSuperNerdQuitBotheringMeText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 5, DIR_EAST
	releaseall
	end
