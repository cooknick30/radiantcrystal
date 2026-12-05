TinTower1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, TinTower1FNPCsCallback_Callback
	map_script MAP_SCRIPT_ON_LOAD, TinTower1FStairsCallback_Callback
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TinTower1F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

TinTower1F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_TIN_TOWER_1F, SCENE_TINTOWER1F_SUICUNE_BATTLE, TinTower1FSuicuneBattleScene
	.2byte 0


TinTower1FEusine::
	msgbox TinTower1FEusine_Text_0, MSGBOX_NPC
	return


TinTower1FSage1Script::
	msgbox TinTower1FSage1Script_Text_0, MSGBOX_NPC
	return


TinTower1FSage2Script::
	msgbox TinTower1FSage2Script_Text_0, MSGBOX_NPC
	return


TinTower1FSage3Script::
	msgbox TinTower1FSage3Script_Text_0, MSGBOX_NPC
	return


TinTower1FSuicuneBattleScene::
	lockall
	goto TinTower1FSuicuneBattleScript

TinTower1FSuicuneBattleScript::
	applymovement OBJ_EVENT_ID_PLAYER, TinTower1FPlayerEntersMovement
	waitmovement 0
	delay 30
	setvar VAR_RESULT, 243
	@ TODO: special MonCheck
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
	@ TODO: special MonCheck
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

TinTower1FEusineSuicuneText:
	.string "EUSINE: Awesome!\n"
	.string "Too awesome, even!\p"
	.string "I've never seen a\n"
	.string "battle that great.\p"
	.string "That was truly\n"
	.string "inspiring to see.\p"
	.string "SUICUNE was tough,\n"
	.string "but you were even\p"
	.string "more incredible,\n"
	.string "{PLAYER}.\p"
	.string "I heard SUICUNE's\n"
	.string "mystic power\p"
	.string "summons a rainbow-\n"
	.string "colored POKéMON.\p"
	.string "Maybe, just maybe,\n"
	.string "what went on today\p"
	.string "will cause that\n"
	.string "POKéMON to appear.\p"
	.string "I'm going to study\n"
	.string "the legends more.\p"
	.string "Thanks for showing\n"
	.string "me that fantastic\l"
	.string "battle.\p"
	.string "Later, {PLAYER}!$"

TinTower1FEusineLeavesMovement:
	walk_down
	walk_down
	walk_down
	step_end

TinTower1FNPCsCallback_Callback::
	goto_if_set FLAG_GOT_RAINBOW_WING, TinTower1FNPCsCallback_GotRainbowWing_Callback
	goto_if_unset FLAG_BEAT_ELITE_FOUR, TinTower1FNPCsCallback_FaceBeasts_Callback
	@ TODO: special BeastsCheck
	goto_if_unset FLAG_BEAT_ELITE_FOUR, TinTower1FNPCsCallback_FaceBeasts_Callback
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
	@ TODO: special MonCheck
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
	@ TODO: special MonCheck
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

TinTower1F_ObjectEventText:
	.string "Object event$"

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

TinTower1FSage4Text1:
	.string "HO-OH appears to\n"
	.string "have descended\p"
	.string "upon this, the TIN\n"
	.string "TOWER!$"

TinTower1FSage4Text2:
	.string "The legendary\n"
	.string "POKéMON are said\p"
	.string "to embody three\n"
	.string "powers…\p"
	.string "The lightning that\n"
	.string "struck the TOWER.\p"
	.string "The fire that\n"
	.string "burned the TOWER.\p"
	.string "And the rain that\n"
	.string "put out the fire…$"

TinTower1FSage5Script::
	lock
	faceplayer
	goto_if_set FLAG_FOUGHT_HO_OH, TinTower1FSage5Script_FoughtHoOh
	goto_if_set FLAG_GOT_RAINBOW_WING, TinTower1FSage5Script_GotRainbowWing
	message TinTower1FSage5Text1
	waitmessage
	waitbuttonpress
	@ TODO: verbosegiveitem RAINBOW_WING
	setvar VAR_RESULT, FALSE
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

TinTower1FSage5Text1:
	.string "This will protect\n"
	.string "you. Take it.$"

TinTower1FSage5Text3:
	.string "When the legendary\n"
	.string "POKéMON appeared…\p"
	.string "They struck terror\n"
	.string "in those who saw\l"
	.string "their rise.\p"
	.string "And…\p"
	.string "Some even took to\n"
	.string "futile attacks.\p"
	.string "The legendary\n"
	.string "POKéMON, knowing\p"
	.string "their own power,\n"
	.string "fled, ignoring the\l"
	.string "frightened people.$"

TinTower1FSage5Text2:
	.string "Now, go.$"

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

TinTower1FSage6Text1:
	.string "I believe you are\n"
	.string "being tested.\p"
	.string "Free your mind\n"
	.string "from uncertainty,\l"
	.string "and advance.$"

TinTower1FSage6Text2:
	.string "Of the legendary\n"
	.string "POKéMON, SUICUNE\p"
	.string "is said to be the\n"
	.string "closest to HO-OH.\p"
	.string "I hear there may\n"
	.string "also be a link to\p"
	.string "POKéMON known as\n"
	.string "UNOWN.\p"
	.string "The POKéMON UNOWN\n"
	.string "must be sharing a\p"
	.string "cooperative bond\n"
	.string "with SUICUNE.$"

TinTower1FEusine_Text_0:
	.string "I knew it.\p"
	.string "I knew you'd get\n"
	.string "to see the POKéMON\p"
	.string "of rainbow colors,\n"
	.string "{PLAYER}.\p"
	.string "It happened just\n"
	.string "as I envisioned.\p"
	.string "My research isn't\n"
	.string "bad, I might say.\p"
	.string "I'm going to keep\n"
	.string "studying POKéMON\p"
	.string "to become a famous\n"
	.string "POKéMANIAC!$"

TinTower1FSage1Script_Text_0:
	.string "According to\n"
	.string "legend…\p"
	.string "When the souls of\n"
	.string "POKéMON and humans\p"
	.string "commune, from the\n"
	.string "heavens descends a\p"
	.string "POKéMON of rainbow\n"
	.string "colors…\p"
	.string "Could it mean the\n"
	.string "legendary POKéMON\p"
	.string "are testing us\n"
	.string "humans?$"

TinTower1FSage2Script_Text_0:
	.string "When the BRASS\n"
	.string "TOWER burned down,\p"
	.string "three nameless\n"
	.string "POKéMON were said\p"
	.string "to have perished.\n"
	.string "It was tragic.\p"
	.string "However…\p"
	.string "A rainbow-colored\n"
	.string "POKéMON…\p"
	.string "In other words…\p"
	.string "HO-OH descended\n"
	.string "from the sky and\p"
	.string "gave new life to\n"
	.string "the three POKéMON.\p"
	.string "They are…\p"
	.string "SUICUNE, ENTEI and\n"
	.string "RAIKOU.\p"
	.string "That is what they\n"
	.string "say.$"

TinTower1FSage3Script_Text_0:
	.string "The two TOWERS are\n"
	.string "said to have been\p"
	.string "built to foster\n"
	.string "friendship and\p"
	.string "hope between POKé-\n"
	.string "MON and people.\p"
	.string "That was 700 years\n"
	.string "ago, but the ideal\p"
	.string "still remains\n"
	.string "important today.$"
