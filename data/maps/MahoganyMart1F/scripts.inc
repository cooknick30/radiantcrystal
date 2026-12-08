MahoganyMart1F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, MahoganyMart1FStaircaseCallback_Callback
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MahoganyMart1F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

MahoganyMart1F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_MAHOGANY_MART_1F, SCENE_MAHOGANYMART1F_LANCE_UNCOVERS_STAIRS, MahoganyMart1FLanceUncoversStairsScene
	.2byte 0


MahoganyMart1FLanceUncoversStairsScene::
	lockall
	goto MahoganyMart1FLanceUncoversStaircaseScript

MahoganyMart1FLanceUncoversStaircaseScript::
	delay 30
	message MahoganyMart1FLanceDragoniteHyperBeamText
	waitmessage
	delay 30
	closemessage
	playse SE_SELECT
	applymovement 4, MahoganyMart1FDragoniteTackleMovement
	waitmovement 0
	applymovement 2, MahoganyMart1FBlackBeltKnockedBackMovement
	waitmovement 0
	delay 30
	removeobject 4
	delay 30
	applymovement 3, MahoganyMart1FLanceApproachPlayerMovement
	waitmovement 0
	message MahoganyMart1FLanceRadioText
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, OBJ_EVENT_ID_PLAYER
	special Crystal_StartFollow
	applymovement 3, MahoganyMart1FLanceApproachPharmacistMovement
	waitmovement 0
	applymovement 1, MahoganyMart1FPharmacistShovedAsideMovement
	waitmovement 0
	applymovement 3, MahoganyMart1FLanceApproachHiddenStairsMovement
	waitmovement 0
	special Crystal_StopFollow
	message MahoganyMart1FLanceStairsText
	waitmessage
	waitbuttonpress
	applymovement 1, Crystal_Movement_EmoteShock
	waitmovement 0
	playse SE_SELECT
	setmetatile 7, 0, METATILE_EmeraldHerbShop_StairsWallLeft_Top, TRUE
	setmetatile 7, 1, METATILE_EmeraldHerbShop_StairsWallLeft_Bottom, TRUE
	setmetatile 8, 0, METATILE_EmeraldHerbShop_Stairs_Top, TRUE
	setmetatile 8, 1, METATILE_EmeraldHerbShop_Stairs_Bottom, FALSE
	setmetatile 9, 0, METATILE_EmeraldHerbShop_StairsWallRight_Top, TRUE
	setmetatile 9, 1, METATILE_EmeraldHerbShop_StairsWallRight_Bottom, TRUE
	special DrawWholeMapView
	closemessage
	setflag FLAG_UNCOVERED_STAIRCASE_IN_MAHOGANY_MART
	turnobject 3, DIR_WEST
	message MahoganyMart1FLanceSplitUpText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 3, MahoganyMart1FLanceGoDownStairsMovement
	waitmovement 0
	playse SE_EXIT
	removeobject 3
	setvar VAR_SCENE_MAHOGANY_MART_1F, SCENE_MAHOGANYMART1F_NOOP
	waitse
	releaseall
	end


MahoganyMart1FDragoniteTackleMovement:
	lock_facing_direction
	walk_fast_left
	walk_fast_right
	unlock_facing_direction
	step_end

MahoganyMart1FBlackBeltKnockedBackMovement:
	lock_facing_direction
	walk_fast_left
	unlock_facing_direction
	face_down
	face_left
	face_up
	face_right
	step_end

MahoganyMart1FLanceApproachPlayerMovement:
	walk_slow_left
	walk_slow_down
	face_down
	step_end


MahoganyMart1FLanceApproachPharmacistMovement:
	walk_slow_right
	walk_slow_right
	walk_slow_right
	walk_slow_right
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

MahoganyMart1FPharmacistShovedAsideMovement:
	lock_facing_direction
	walk_fast_left
	unlock_facing_direction
	step_end

MahoganyMart1FLanceApproachHiddenStairsMovement:
	walk_slow_up
	walk_slow_right
	face_up
	step_end



MahoganyMart1FLanceGoDownStairsMovement:
	walk_slow_up
	step_end

MahoganyMart1FStaircaseCallback_Callback::
	goto_if_set FLAG_UNCOVERED_STAIRCASE_IN_MAHOGANY_MART, MahoganyMart1FStaircaseCallback_ShowStairs_Callback
	end

MahoganyMart1FStaircaseCallback_ShowStairs_Callback::
	setmetatile 7, 0, METATILE_EmeraldHerbShop_StairsWallLeft_Top, TRUE
	setmetatile 7, 1, METATILE_EmeraldHerbShop_StairsWallLeft_Bottom, TRUE
	setmetatile 8, 0, METATILE_EmeraldHerbShop_Stairs_Top, TRUE
	setmetatile 8, 1, METATILE_EmeraldHerbShop_Stairs_Bottom, FALSE
	setmetatile 9, 0, METATILE_EmeraldHerbShop_StairsWallRight_Top, TRUE
	setmetatile 9, 1, METATILE_EmeraldHerbShop_StairsWallRight_Bottom, TRUE
	end

	.align 2
MahoganyMart1F_MartMahogany1:
	.2byte ITEM_TINYMUSHROOM
	.2byte ITEM_SLOWPOKETAIL
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_NONE

MahoganyMart1FPharmacistScript::
	lock
	faceplayer
	goto_if_set FLAG_DECIDED_TO_HELP_LANCE, MahoganyMart1FPharmacistScript_LanceEntered
	message gText_HowMayIHelpYou
	waitmessage
	pokemart MahoganyMart1F_MartMahogany1
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

MahoganyMart1FPharmacistScript_LanceEntered::
	message MahoganyMart1FPharmacistText_LanceEntered
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


MahoganyMart1FBlackBeltScript::
	lock
	faceplayer
	goto_if_set FLAG_DECIDED_TO_HELP_LANCE, MahoganyMart1FBlackBeltScript_LanceEntered
	message MahoganyMart1FBlackBeltText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

MahoganyMart1FBlackBeltScript_LanceEntered::
	message MahoganyMart1FBlackBeltText_LanceEntered
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



MahoganyMart1F_ObjectEvent::
	lock
	faceplayer
	message MahoganyMart1F_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


	.align 2
MahoganyMart1F_MartMahogany2:
	.2byte ITEM_RAGECANDYBAR
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_REVIVE
	.2byte ITEM_FLOWER_MAIL
	.2byte ITEM_NONE

MahoganyMart1FGrannyScript::
	lock
	faceplayer
	message gText_HowMayIHelpYou
	waitmessage
	pokemart MahoganyMart1F_MartMahogany2
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end
