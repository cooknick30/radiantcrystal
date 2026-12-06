GoldenrodCity_DeptStore_B1F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, GoldenrodDeptStoreB1F_GoldenRodDeptStoreB1FClearBoxesCallback_Callback
	map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodDeptStoreB1F_GoldenRodDeptStoreUnblockCallback_Callback
	.byte 0


GoldenrodDeptStoreB1FEther::
	finditem ITEM_ETHER
	return


GoldenrodDeptStoreB1FAmuletCoin::
	finditem ITEM_AMULET_COIN
	return


GoldenrodDeptStoreB1FBurnHeal::
	finditem ITEM_BURN_HEAL
	return


GoldenrodDeptStoreB1FUltraBall::
	finditem ITEM_ULTRA_BALL
	return


GoldenrodDeptStoreB1FBlackBelt1Script::
	msgbox GoldenrodDeptStoreB1F_Text_GoldenrodDeptStoreB1FBlackBelt1Text, MSGBOX_NPC
	return


GoldenrodDeptStoreB1FBlackBelt2Script::
	msgbox GoldenrodDeptStoreB1F_Text_GoldenrodDeptStoreB1FBlackBelt2Text, MSGBOX_NPC
	return


GoldenrodDeptStoreB1FBlackBelt3Script::
	msgbox GoldenrodDeptStoreB1F_Text_GoldenrodDeptStoreB1FBlackBelt3Text, MSGBOX_NPC
	return


GoldenrodDeptStoreB1F_GoldenRodDeptStoreB1FClearBoxesCallback_Callback::
	goto_if_set FLAG_RECEIVED_CARD_KEY, GoldenrodDeptStoreB1F_GoldenRodDeptStoreB1FClearBoxesCallback_GotCardKey_Callback
	goto GoldenrodDeptStoreB1F_GoldenRodDeptStoreB1FClearBoxesCallback_Continue_Callback

GoldenrodDeptStoreB1F_GoldenRodDeptStoreB1FClearBoxesCallback_GotCardKey_Callback::
	setmetatile 16, 4, 641, FALSE
	setmetatile 17, 4, 641, FALSE
	setmetatile 16, 5, 641, FALSE
	setmetatile 17, 5, 641, FALSE
	goto GoldenrodDeptStoreB1F_GoldenRodDeptStoreB1FClearBoxesCallback_Continue_Callback

GoldenrodDeptStoreB1F_GoldenRodDeptStoreB1FClearBoxesCallback_Continue_Callback::
	goto_if_set FLAG_GOLDENROD_DEPT_STORE_B1F_LAYOUT_2, GoldenrodDeptStoreB1F_GoldenRodDeptStoreB1FClearBoxesCallback_Layout2_Callback
	goto_if_set FLAG_GOLDENROD_DEPT_STORE_B1F_LAYOUT_3, GoldenrodDeptStoreB1F_GoldenRodDeptStoreB1FClearBoxesCallback_Layout3_Callback
	setmetatile 10, 8, 641, FALSE
	setmetatile 11, 8, 641, FALSE
	setmetatile 10, 9, 641, FALSE
	setmetatile 11, 9, 641, FALSE
	end

GoldenrodDeptStoreB1F_GoldenRodDeptStoreB1FClearBoxesCallback_Layout2_Callback::
	setmetatile 4, 10, 641, FALSE
	setmetatile 5, 10, 641, FALSE
	setmetatile 4, 11, 641, FALSE
	setmetatile 5, 11, 641, FALSE
	end

GoldenrodDeptStoreB1F_GoldenRodDeptStoreB1FClearBoxesCallback_Layout3_Callback::
	setmetatile 10, 12, 641, FALSE
	setmetatile 11, 12, 641, FALSE
	setmetatile 10, 13, 641, FALSE
	setmetatile 11, 13, 641, FALSE
	end

GoldenrodDeptStoreB1F_GoldenRodDeptStoreUnblockCallback_Callback::
	clearflag FLAG_GOLDENROD_UNDERGROUND_WAREHOUSE_BLOCKED_OFF
	end

GoldenrodDeptStoreB1FMachopScript::
	lock
	message GoldenrodDeptStoreB1FMachokeText
	waitmessage
	playmoncry SPECIES_MACHOKE, 0
	waitbuttonpress
	closemessage
	releaseall
	end
