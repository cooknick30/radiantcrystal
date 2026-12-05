OlivineCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OlivineCityFlypointCallback_Callback
	.byte 0


OlivineCitySailor1Script::
	msgbox OlivineCitySailor1Script_Text_0, MSGBOX_NPC
	return


OlivineCitySailor2Script::
	msgbox OlivineCitySailor2Script_Text_0, MSGBOX_NPC
	return


OlivineCitySign::
	msgbox OlivineCitySign_Text_0, MSGBOX_SIGN
	return


OlivineCityPortSign::
	msgbox OlivineCityPortSign_Text_0, MSGBOX_SIGN
	return


OlivineGymSign::
	msgbox OlivineGymSign_Text_0, MSGBOX_SIGN
	return


OlivineLighthouseSign::
	msgbox OlivineLighthouseSign_Text_0, MSGBOX_SIGN
	return


OlivineCityBattleTowerSign::
	msgbox OlivineCityBattleTowerSign_Text_0, MSGBOX_SIGN
	return


OlivineCityPokecenterSign::
	msgbox OlivineCityPokecenterSign_Text_0, MSGBOX_SIGN
	return


OlivineCityMartSign::
	msgbox OlivineCityMartSign_Text_0, MSGBOX_SIGN
	return


OlivineCityFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_OLIVINE
	end

OlivineCityStandingYoungsterScript::
	lock
	faceplayer
	random 2
	compare VAR_RESULT, 0
	goto_if_eq OlivineCityStandingYoungsterScript_FiftyFifty
	message OlivineCityStandingYoungsterPokegearText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OlivineCityStandingYoungsterScript_FiftyFifty::
	message OlivineCityStandingYoungsterPokedexText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OlivineCityStandingYoungsterPokegearText:
	.string "That thing you\n"
	.string "have--it's a POKé-\l"
	.string "GEAR, right? Wow,\l"
	.string "that's cool.$"

OlivineCityStandingYoungsterPokedexText:
	.string "Wow, you have a\n"
	.string "POKéDEX!\p"
	.string "That is just so\n"
	.string "awesome.$"

OlivineCity_ObjectEvent::
	lock
	faceplayer
	message OlivineCity_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OlivineCity_ObjectEventText:
	.string "Object event$"

OlivineCityRivalSceneTop::
	lockall
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	fadeoutbgm 0
	delay 30
	playse SE_DOOR
	clearflag FLAG_RIVAL_OLIVINE_CITY
	addobject 4
	waitse
	applymovement 4, OlivineCityRivalApproachesTopMovement
	waitmovement 0
	playbgm MUS_ENCOUNTER_RIVAL, FALSE
	message OlivineCityRivalText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, OlivineCityPlayerStepsAsideTopMovement
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	applymovement 4, OlivineCityRivalLeavesTopMovement
	waitmovement 0
	setvar VAR_SCENE_OLIVINE_CITY, SCENE_OLIVINECITY_NOOP
	removeobject 4
	fadedefaultbgm
	@ variablesprite SPRITE_OLIVINE_RIVAL, SPRITE_SWIMMER_GUY: variable sprites keep their first look for now
	releaseall
	end

OlivineCityRivalApproachesTopMovement:
	walk_down
	walk_right
	walk_right
	step_end

OlivineCityRivalText:
	.string "…\p"
	.string "You again?\p"
	.string "There's no need to\n"
	.string "panic. I don't\p"
	.string "bother with wimps\n"
	.string "like you.\p"
	.string "Speaking of weak-\n"
	.string "lings, the city's\p"
	.string "GYM LEADER isn't\n"
	.string "here.\p"
	.string "Supposedly taking\n"
	.string "care of a sick\p"
	.string "POKéMON at the\n"
	.string "LIGHTHOUSE.\p"
	.string "Humph! Boo-hoo!\n"
	.string "Just let sick\l"
	.string "POKéMON go!\p"
	.string "A POKéMON that\n"
	.string "can't battle is\l"
	.string "worthless!\p"
	.string "Why don't you go\n"
	.string "train at the\l"
	.string "LIGHTHOUSE?\p"
	.string "Who knows. It may\n"
	.string "make you a bit\l"
	.string "less weak!$"

OlivineCityPlayerStepsAsideTopMovement:
	walk_down
	face_up
	step_end

OlivineCityRivalLeavesTopMovement:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

OlivineCityRivalSceneBottom::
	lockall
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	fadeoutbgm 0
	delay 30
	playse SE_DOOR
	clearflag FLAG_RIVAL_OLIVINE_CITY
	addobject 4
	waitse
	applymovement 4, OlivineCityRivalApproachesBottomMovement
	waitmovement 0
	playbgm MUS_ENCOUNTER_RIVAL, FALSE
	message OlivineCityRivalText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, OlivineCityPlayerStepsAsideBottomMovement
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	applymovement 4, OlivineCityRivalLeavesBottomMovement
	waitmovement 0
	removeobject 4
	setvar VAR_SCENE_OLIVINE_CITY, SCENE_OLIVINECITY_NOOP
	fadedefaultbgm
	@ variablesprite SPRITE_OLIVINE_RIVAL, SPRITE_SWIMMER_GUY: variable sprites keep their first look for now
	releaseall
	end

OlivineCityRivalApproachesBottomMovement:
	walk_down
	walk_down
	walk_right
	walk_right
	step_end

OlivineCityPlayerStepsAsideBottomMovement:
	walk_up
	face_down
	step_end

OlivineCityRivalLeavesBottomMovement:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

OlivineCitySailor1Script_Text_0:
	.string "Dark roads are\n"
	.string "dangerous at\l"
	.string "night.\p"
	.string "But in the pitch-\n"
	.string "black of night,\p"
	.string "the sea is even\n"
	.string "more treacherous!\p"
	.string "Without the beacon\n"
	.string "of the LIGHTHOUSE\p"
	.string "to guide it, no\n"
	.string "ship can sail.$"

OlivineCitySailor2Script_Text_0:
	.string "The sea is sweet!\p"
	.string "Sunsets on the sea\n"
	.string "are marvelous!\p"
	.string "Sing with me! \n"
	.string "Yo-ho! Blow the\l"
	.string "man down!…$"

OlivineCitySign_Text_0:
	.string "OLIVINE CITY\p"
	.string "The Port Closest\n"
	.string "to Foreign Lands$"

OlivineCityPortSign_Text_0:
	.string "OLIVINE PORT\n"
	.string "FAST SHIP PIER$"

OlivineGymSign_Text_0:
	.string "OLIVINE CITY\n"
	.string "POKéMON GYM\l"
	.string "LEADER: JASMINE\p"
	.string "The Steel-Clad\n"
	.string "Defense Girl$"

OlivineLighthouseSign_Text_0:
	.string "OLIVINE LIGHTHOUSE\n"
	.string "Also known as the\l"
	.string "GLITTER LIGHTHOUSE$"

OlivineCityBattleTowerSign_Text_0:
	.string "BATTLE TOWER AHEAD\n"
	.string "Opening Now!$"

OlivineCityPokecenterSign_Text_0:
	.string "Heal Your POKéMON!\n"
	.string "POKéMON CENTER$"

OlivineCityMartSign_Text_0:
	.string "For All Your\n"
	.string "POKéMON Needs\p"
	.string "POKéMON MART$"
