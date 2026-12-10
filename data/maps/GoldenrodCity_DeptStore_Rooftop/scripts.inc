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
	@ the sale stall: FireRed's counter, three squares wide, the clerk behind
	@ its middle (frlg_deptstore.py STALL, tileset frlg_goldenrod_roof)
	setmetatile 2, 4, 0x378, TRUE
	setmetatile 3, 4, 0x379, FALSE
	setmetatile 4, 4, 0x37A, TRUE
	setmetatile 2, 5, 0x37B, TRUE
	setmetatile 3, 5, 0x37C, TRUE
	setmetatile 4, 5, 0x37D, TRUE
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
	@ his binoculars are on the back railing here (Crystal: on the right)
	turnobject 5, DIR_WEST
	message GoldenrodDeptStoreRoofSuperNerdQuitBotheringMeText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 5, DIR_NORTH
	releaseall
	end
