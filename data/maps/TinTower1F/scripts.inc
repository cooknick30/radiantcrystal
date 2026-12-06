TinTower1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, TinTower1FNPCsCallback_Callback
	map_script MAP_SCRIPT_ON_LOAD, TinTower1FStairsCallback_Callback
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TinTower1F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

TinTower1F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_TIN_TOWER_1F, SCENE_TINTOWER1F_SUICUNE_BATTLE, TinTower1FSuicuneBattleScene
	.2byte 0


TinTower1FEusine::
	msgbox TinTower1F_Text_TinTower1FEusineHoOhText, MSGBOX_NPC
	return


TinTower1FSage1Script::
	msgbox TinTower1F_Text_TinTower1FSage1Text, MSGBOX_NPC
	return


TinTower1FSage2Script::
	msgbox TinTower1F_Text_TinTower1FSage2Text, MSGBOX_NPC
	return


TinTower1FSage3Script::
	msgbox TinTower1F_Text_TinTower1FSage3Text, MSGBOX_NPC
	return


TinTower1FSuicuneBattleScene::
	lockall
	goto TinTower1FSuicuneBattleScript

TinTower1FSuicuneBattleScript::
	applymovement OBJ_EVENT_ID_PLAYER, TinTower1FPlayerEntersMovement
	waitmovement 0
	delay 30
	setvar VAR_RESULT, 243
	specialvar VAR_RESULT, Crystal_MonCheck
	compare VAR_RESULT, FALSE
	goto_if_ne TinTower1FSuicuneBattleScript_Next1
	applymovement 2, TinTower1FRaikouApproachesMovement
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	playmoncry SPECIES_RAIKOU, 0
	delay 20
	playse SE_WARP_OUT
	applymovement 2, TinTower1FRaikouLeavesMovement
	waitmovement 0
	removeobject 2
	playse SE_EXIT
	waitse
	goto TinTower1FSuicuneBattleScript_Next1

TinTower1FPlayerEntersMovement:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

TinTower1FSuicuneBattleScript_Next1::
	setvar VAR_RESULT, 244
	specialvar VAR_RESULT, Crystal_MonCheck
	compare VAR_RESULT, FALSE
	goto_if_ne TinTower1FSuicuneBattleScript_Next2
	applymovement 3, TinTower1FEnteiApproachesMovement
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	playmoncry SPECIES_ENTEI, 0
	delay 20
	playse SE_WARP_OUT
	applymovement 3, TinTower1FEnteiLeavesMovement
	waitmovement 0
	removeobject 3
	playse SE_EXIT
	waitse
	goto TinTower1FSuicuneBattleScript_Next2

TinTower1FRaikouApproachesMovement:
	@ set_sliding: no walking animation in Crystal; Emerald walks normally
	jump_2_down
	@ remove_sliding: no walking animation in Crystal; Emerald walks normally
	step_end

TinTower1FRaikouLeavesMovement:
	@ set_sliding: no walking animation in Crystal; Emerald walks normally
	jump_2_down
	jump_2_right
	jump_2_down
	@ remove_sliding: no walking animation in Crystal; Emerald walks normally
	step_end

TinTower1FSuicuneBattleScript_Next2::
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	delay 20
	applymovement OBJ_EVENT_ID_PLAYER, TinTower1FPlayerBacksUpMovement
	waitmovement 0
	applymovement 1, TinTower1FSuicuneApproachesMovement
	waitmovement 0
	playmoncry SPECIES_SUICUNE, 0
	delay 40
	@ loadvar VAR_BATTLETYPE, BATTLETYPE_SUICUNE: Emerald scripted wild battles cannot be run from
	setwildbattle SPECIES_SUICUNE, 40, ITEM_NONE
	dowildbattle
	special Crystal_GetBattleResult
	removeobject 1
	setflag FLAG_FOUGHT_SUICUNE
	setflag FLAG_SAW_SUICUNE_ON_ROUTE_42
	setvar VAR_SCENE_ROUTE_42, SCENE_ROUTE42_NOOP
	setflag FLAG_SAW_SUICUNE_ON_ROUTE_36
	setvar VAR_SCENE_ROUTE_36, SCENE_ROUTE36_NOOP
	setflag FLAG_SAW_SUICUNE_AT_CIANWOOD_CITY
	setvar VAR_SCENE_CIANWOOD_CITY, SCENE_CIANWOODCITY_NOOP
	setvar VAR_SCENE_TIN_TOWER_1F, SCENE_TINTOWER1F_NOOP
	clearflag FLAG_SET_WHEN_FOUGHT_HO_OH
	delay 40
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	@ TODO: playmusic MUSIC_MYSTICALMAN_ENCOUNTER
	playse SE_DOOR
	setobjectxyperm 4, 10, 15
	clearflag FLAG_TIN_TOWER_1F_EUSINE
	addobject 4
	applymovement 4, TinTower1FEusineEntersMovement
	waitmovement 0
	playse SE_DOOR
	setobjectxyperm 5, 9, 15
	clearflag FLAG_TIN_TOWER_1F_WISE_TRIO_1
	addobject 5
	applymovement 5, TinTower1FSage1EntersMovement
	waitmovement 0
	playse SE_DOOR
	setobjectxyperm 6, 9, 15
	clearflag FLAG_TIN_TOWER_1F_WISE_TRIO_1
	addobject 6
	applymovement 6, TinTower1FSage2EntersMovement
	waitmovement 0
	playse SE_DOOR
	setobjectxyperm 7, 9, 15
	clearflag FLAG_TIN_TOWER_1F_WISE_TRIO_1
	addobject 7
	applymovement 7, TinTower1FSage3EntersMovement
	waitmovement 0
	setobjectxyperm 5, 7, 13
	setobjectxyperm 6, 9, 13
	setobjectxyperm 7, 11, 13
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	message TinTower1FEusineSuicuneText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 4, TinTower1FEusineLeavesMovement
	waitmovement 0
	playse SE_EXIT
	removeobject 4
	waitse
	fadeoutbgm 0
	delay 40
	fadedefaultbgm
	releaseall
	end

TinTower1FEnteiApproachesMovement:
	@ set_sliding: no walking animation in Crystal; Emerald walks normally
	jump_2_down
	@ remove_sliding: no walking animation in Crystal; Emerald walks normally
	step_end

TinTower1FEnteiLeavesMovement:
	@ set_sliding: no walking animation in Crystal; Emerald walks normally
	jump_2_down
	jump_2_left
	jump_2_down
	@ remove_sliding: no walking animation in Crystal; Emerald walks normally
	step_end

TinTower1FPlayerBacksUpMovement:
	lock_facing_direction
	walk_fast_down
	unlock_facing_direction
	step_end

TinTower1FSuicuneApproachesMovement:
	@ set_sliding: no walking animation in Crystal; Emerald walks normally
	jump_2_down
	@ remove_sliding: no walking animation in Crystal; Emerald walks normally
	step_end

TinTower1FEusineEntersMovement:
	walk_up
	walk_up
	walk_up
	face_left
	step_end

TinTower1FSage1EntersMovement:
	walk_up
	walk_up
	walk_left
	walk_left
	face_up
	step_end

TinTower1FSage2EntersMovement:
	walk_up
	walk_up
	step_end

TinTower1FSage3EntersMovement:
	walk_up
	walk_right
	walk_right
	walk_up
	step_end


TinTower1FEusineLeavesMovement:
	walk_down
	walk_down
	walk_down
	step_end

TinTower1FNPCsCallback_Callback::
	goto_if_set FLAG_GOT_RAINBOW_WING, TinTower1FNPCsCallback_GotRainbowWing_Callback
	goto_if_unset FLAG_BEAT_ELITE_FOUR, TinTower1FNPCsCallback_FaceBeasts_Callback
	specialvar VAR_RESULT, Crystal_BeastsCheck
	compare VAR_RESULT, FALSE
	goto_if_eq TinTower1FNPCsCallback_FaceBeasts_Callback
	clearflag FLAG_TIN_TOWER_1F_WISE_TRIO_2
	setflag FLAG_TIN_TOWER_1F_WISE_TRIO_1
	goto TinTower1FNPCsCallback_GotRainbowWing_Callback

TinTower1FNPCsCallback_GotRainbowWing_Callback::
	goto_if_unset FLAG_FOUGHT_HO_OH, TinTower1FNPCsCallback_Done_Callback
	clearflag FLAG_TIN_TOWER_1F_EUSINE
	goto TinTower1FNPCsCallback_Done_Callback

TinTower1FNPCsCallback_FaceBeasts_Callback::
	goto_if_set FLAG_FOUGHT_SUICUNE, TinTower1FNPCsCallback_FoughtSuicune_Callback
	clearflag FLAG_TIN_TOWER_1F_SUICUNE
	setvar VAR_RESULT, 243
	specialvar VAR_RESULT, Crystal_MonCheck
	compare VAR_RESULT, FALSE
	goto_if_ne TinTower1FNPCsCallback_NoRaikou_Callback
	clearflag FLAG_TIN_TOWER_1F_RAIKOU
	goto TinTower1FNPCsCallback_CheckEntei_Callback

TinTower1FNPCsCallback_Done_Callback::
	end

TinTower1FNPCsCallback_FoughtSuicune_Callback::
	setflag FLAG_TIN_TOWER_1F_SUICUNE
	setflag FLAG_TIN_TOWER_1F_RAIKOU
	setflag FLAG_TIN_TOWER_1F_ENTEI
	clearflag FLAG_TIN_TOWER_1F_WISE_TRIO_1
	setflag FLAG_TIN_TOWER_1F_WISE_TRIO_2
	end

TinTower1FNPCsCallback_NoRaikou_Callback::
	setflag FLAG_TIN_TOWER_1F_RAIKOU
	goto TinTower1FNPCsCallback_CheckEntei_Callback

TinTower1FNPCsCallback_CheckEntei_Callback::
	setvar VAR_RESULT, 244
	specialvar VAR_RESULT, Crystal_MonCheck
	compare VAR_RESULT, FALSE
	goto_if_ne TinTower1FNPCsCallback_NoEntei_Callback
	clearflag FLAG_TIN_TOWER_1F_ENTEI
	goto TinTower1FNPCsCallback_BeastsDone_Callback

TinTower1FNPCsCallback_NoEntei_Callback::
	setflag FLAG_TIN_TOWER_1F_ENTEI
	goto TinTower1FNPCsCallback_BeastsDone_Callback

TinTower1FNPCsCallback_BeastsDone_Callback::
	end

TinTower1FStairsCallback_Callback::
	goto_if_set FLAG_GOT_RAINBOW_WING, TinTower1FStairsCallback_DontHideStairs_Callback
	setmetatile 10, 2, 641, FALSE
	setmetatile 11, 2, 641, FALSE
	setmetatile 10, 3, 641, FALSE
	setmetatile 11, 3, 641, FALSE
	goto TinTower1FStairsCallback_DontHideStairs_Callback

TinTower1FStairsCallback_DontHideStairs_Callback::
	end

TinTower1F_ObjectEvent::
	lock
	faceplayer
	message TinTower1F_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


TinTower1FSage4Script::
	lock
	goto_if_set FLAG_FOUGHT_HO_OH, TinTower1FSage4Script_FoughtHoOh
	faceplayer
	message TinTower1FSage4Text1
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

TinTower1FSage4Script_FoughtHoOh::
	faceplayer
	message TinTower1FSage4Text2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



TinTower1FSage5Script::
	lock
	faceplayer
	goto_if_set FLAG_FOUGHT_HO_OH, TinTower1FSage5Script_FoughtHoOh
	goto_if_set FLAG_GOT_RAINBOW_WING, TinTower1FSage5Script_GotRainbowWing
	message TinTower1FSage5Text1
	waitmessage
	waitbuttonpress
	giveitem ITEM_RAINBOW_WING, 1
	closemessage
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 18
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	waitse
	playse SE_M_STRENGTH
	setmetatile 10, 2, 643, FALSE
	setmetatile 11, 2, 641, FALSE
	setmetatile 10, 3, 641, FALSE
	setmetatile 11, 3, 641, FALSE
	special DrawWholeMapView
	setflag FLAG_GOT_RAINBOW_WING
	closemessage
	goto TinTower1FSage5Script_GotRainbowWing

TinTower1FSage5Script_FoughtHoOh::
	message TinTower1FSage5Text3
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

TinTower1FSage5Script_GotRainbowWing::
	message TinTower1FSage5Text2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end




TinTower1FSage6Script::
	lock
	goto_if_set FLAG_FOUGHT_HO_OH, TinTower1FSage6Script_FoughtHoOh
	faceplayer
	message TinTower1FSage6Text1
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

TinTower1FSage6Script_FoughtHoOh::
	faceplayer
	message TinTower1FSage6Text2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
