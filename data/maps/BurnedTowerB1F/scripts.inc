BurnedTowerB1F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, BurnedTowerB1FLadderCallback_Callback
	.byte 0


BurnedTowerB1FLadderCallback_Callback::
	goto_if_set FLAG_RELEASED_THE_BEASTS, BurnedTowerB1FLadderCallback_HideLadder_Callback
	setmetatile 6, 14, 641, FALSE
	setmetatile 7, 14, 641, FALSE
	setmetatile 6, 15, 641, FALSE
	setmetatile 7, 15, 641, FALSE
	goto BurnedTowerB1FLadderCallback_HideLadder_Callback

BurnedTowerB1FLadderCallback_HideLadder_Callback::
	end

BurnedTowerB1FBoulder::
	lock
	goto Crystal_Std_StrengthBoulderScript

BurnedTowerB1F_ObjectEvent::
	lock
	faceplayer
	message BurnedTowerB1F_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BurnedTowerB1F_ObjectEventText:
	.string "Object event$"

BurnedTowerB1FTMEndure::
	lock
	@ TODO: itemball TM_ENDURE

BurnedTowerB1FEusine::
	lock
	faceplayer
	message BurnedTowerB1FEusineText
	waitmessage
	waitbuttonpress
	closemessage
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 1
	goto_if_eq BurnedTowerB1FEusine_Movement2
	applymovement 9, BurnedTowerB1FEusineMovement1
	waitmovement 0
	goto BurnedTowerB1FEusine_Finish

BurnedTowerB1FEusineText:
	.string "EUSINE: I dug a\n"
	.string "hole here, too…\p"
	.string "I was shocked!\p"
	.string "SUICUNE raced by\n"
	.string "like a blur, right\p"
	.string "in front of my\n"
	.string "eyes!\p"
	.string "For ten years I\n"
	.string "chased SUICUNE,\p"
	.string "and I finally got\n"
	.string "to see it.\p"
	.string "I'm all choked up!\p"
	.string "{PLAYER}, I owe\n"
	.string "this all to you!\p"
	.string "Thank you!\p"
	.string "I heard that the\n"
	.string "legendary POKéMON\p"
	.string "of ECRUTEAK test\n"
	.string "chosen humans by\p"
	.string "allowing them to\n"
	.string "get close.\p"
	.string "I'm going to track\n"
	.string "SUICUNE.\p"
	.string "{PLAYER}, let's\n"
	.string "meet again!\p"
	.string "Farewell!$"

BurnedTowerB1FEusine_Movement2::
	applymovement 9, BurnedTowerB1FEusineMovement2
	waitmovement 0
	goto BurnedTowerB1FEusine_Finish

BurnedTowerB1FEusineMovement1:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	step_end

BurnedTowerB1FEusine_Finish::
	removeobject 9
	playse SE_EXIT
	waitse
	releaseall
	end

BurnedTowerB1FEusineMovement2:
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	walk_down
	step_end

BurnedTowerB1F_ReleaseTheBeasts::
	lockall
	playbgm MUS_NONE, FALSE
	delay 60
	clearflag FLAG_BURNED_TOWER_B1F_BEASTS_1
	addobject 2
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	delay 10
	removeobject 5
	delay 30
	playmoncry SPECIES_RAIKOU, 0
	clearflag FLAG_BURNED_TOWER_B1F_BEASTS_1
	addobject 3
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	delay 10
	removeobject 6
	delay 30
	playmoncry SPECIES_ENTEI, 0
	clearflag FLAG_BURNED_TOWER_B1F_BEASTS_1
	addobject 4
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	delay 10
	removeobject 7
	delay 30
	playmoncry SPECIES_SUICUNE, 0
	delay 30
	playse SE_WARP_OUT
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	applymovement 2, BurnedTowerB1F_BurnedTowerRaikouMovement
	waitmovement 0
	removeobject 2
	waitse
	playse SE_WARP_OUT
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	applymovement 3, BurnedTowerB1F_BurnedTowerEnteiMovement
	waitmovement 0
	removeobject 3
	waitse
	delay 30
	playse SE_WARP_OUT
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	applymovement 4, BurnedTowerB1F_BurnedTowerSuicuneMovement1
	waitmovement 0
	playse SE_WARP_OUT
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	applymovement 4, BurnedTowerB1F_BurnedTowerSuicuneMovement2
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	delay 40
	playmoncry SPECIES_SUICUNE, 0
	delay 60
	playse SE_WARP_OUT
	applymovement 4, BurnedTowerB1F_BurnedTowerSuicuneMovement3
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	removeobject 4
	waitse
	fadedefaultbgm
	setvar VAR_SCENE_BURNED_TOWER_B1F, SCENE_BURNEDTOWERB1F_NOOP
	setflag FLAG_RELEASED_THE_BEASTS
	special InitRoamer
	setvar VAR_SCENE_ECRUTEAK_GYM, SCENE_ECRUTEAKGYM_NOOP
	setvar VAR_SCENE_CIANWOOD_CITY, SCENE_CIANWOODCITY_SUICUNE_AND_EUSINE
	clearflag FLAG_SAW_SUICUNE_AT_CIANWOOD_CITY
	setflag FLAG_ECRUTEAK_GYM_GRAMPS
	clearflag FLAG_ECRUTEAK_CITY_GRAMPS
	setflag FLAG_BURNED_TOWER_MORTY
	setflag FLAG_BURNED_TOWER_1F_EUSINE
	clearflag FLAG_EUSINE_IN_BURNED_TOWER
	addobject 9
	setmetatile 6, 14, 641, FALSE
	setmetatile 7, 14, 641, FALSE
	setmetatile 6, 15, 641, FALSE
	setmetatile 7, 15, 662, FALSE
	special DrawWholeMapView
	closemessage
	setvar VAR_SCENE_BURNED_TOWER_B1F, SCENE_BURNEDTOWERB1F_NOOP
	releaseall
	end

BurnedTowerB1F_BurnedTowerRaikouMovement:
	@ set_sliding: no walking animation in Crystal; Emerald walks normally
	jump_2_down
	jump_2_left
	@ remove_sliding: no walking animation in Crystal; Emerald walks normally
	step_end

BurnedTowerB1F_BurnedTowerEnteiMovement:
	@ set_sliding: no walking animation in Crystal; Emerald walks normally
	jump_2_right
	jump_2_down
	jump_2_right
	@ remove_sliding: no walking animation in Crystal; Emerald walks normally
	step_end

BurnedTowerB1F_BurnedTowerSuicuneMovement1:
	@ set_sliding: no walking animation in Crystal; Emerald walks normally
	jump_2_right
	jump_2_down
	jump_2_down
	jump_2_left
	@ remove_sliding: no walking animation in Crystal; Emerald walks normally
	step_end

BurnedTowerB1F_BurnedTowerSuicuneMovement2:
	@ set_sliding: no walking animation in Crystal; Emerald walks normally
	jump_2_left
	jump_2_up
	walk_fast_up
	jump_2_right
	@ remove_sliding: no walking animation in Crystal; Emerald walks normally
	step_end

BurnedTowerB1F_BurnedTowerSuicuneMovement3:
	@ set_sliding: no walking animation in Crystal; Emerald walks normally
	walk_fast_up
	jump_2_right
	jump_2_down
	jump_2_down
	jump_2_down
	jump_2_down
	@ remove_sliding: no walking animation in Crystal; Emerald walks normally
	step_end
