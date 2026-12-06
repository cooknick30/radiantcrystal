OlivineCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OlivineCityFlypointCallback_Callback
	.byte 0


OlivineCitySailor1Script::
	msgbox OlivineCity_Text_OlivineCitySailor1Text, MSGBOX_NPC
	return


OlivineCitySailor2Script::
	msgbox OlivineCity_Text_OlivineCitySailor2Text, MSGBOX_NPC
	return


OlivineCitySign::
	msgbox OlivineCity_Text_OlivineCitySignText, MSGBOX_SIGN
	return


OlivineCityPortSign::
	msgbox OlivineCity_Text_OlivineCityPortSignText, MSGBOX_SIGN
	return


OlivineGymSign::
	msgbox OlivineCity_Text_OlivineGymSignText, MSGBOX_SIGN
	return


OlivineLighthouseSign::
	msgbox OlivineCity_Text_OlivineLighthouseSignText, MSGBOX_SIGN
	return


OlivineCityBattleTowerSign::
	msgbox OlivineCity_Text_OlivineCityBattleTowerSignText, MSGBOX_SIGN
	return


OlivineCityPokecenterSign::
	msgbox Crystal_StdText_PokecenterSignText, MSGBOX_SIGN
	return


OlivineCityMartSign::
	msgbox Crystal_StdText_MartSignText, MSGBOX_SIGN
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



OlivineCity_ObjectEvent::
	lock
	faceplayer
	message OlivineCity_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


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
