CianwoodCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CianwoodCityFlypointAndSuicuneCallback_Callback
	.byte 0


CianwoodCityYoungster::
	msgbox CianwoodCity_Text_CianwoodCityYoungsterText, MSGBOX_NPC
	return


CianwoodCityPokefanM::
	msgbox CianwoodCity_Text_CianwoodCityPokefanMText, MSGBOX_NPC
	return


CianwoodCityLass::
	msgbox CianwoodCity_Text_CianwoodCityLassText, MSGBOX_NPC
	return


CianwoodCitySign::
	msgbox CianwoodCity_Text_CianwoodCitySignText, MSGBOX_SIGN
	return


CianwoodGymSign::
	msgbox CianwoodCity_Text_CianwoodGymSignText, MSGBOX_SIGN
	return


CianwoodPokecenterSign::
	msgbox Crystal_StdText_PokecenterSignText, MSGBOX_SIGN
	return


CianwoodPharmacySign::
	msgbox CianwoodCity_Text_CianwoodPharmacySignText, MSGBOX_SIGN
	return


CianwoodPhotoStudioSign::
	msgbox CianwoodCity_Text_CianwoodPhotoStudioSignText, MSGBOX_SIGN
	return


CianwoodPokeSeerSign::
	msgbox CianwoodCity_Text_CianwoodPokeSeerSignText, MSGBOX_SIGN
	return


CianwoodCityFlypointAndSuicuneCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_CIANWOOD
	setflag FLAG_EUSINE_IN_BURNED_TOWER
	goto_if_unset FLAG_FOUGHT_EUSINE, CianwoodCityFlypointAndSuicuneCallback_Done_Callback
	setflag FLAG_CIANWOOD_CITY_EUSINE
	goto CianwoodCityFlypointAndSuicuneCallback_Done_Callback

CianwoodCityFlypointAndSuicuneCallback_Done_Callback::
	end

CianwoodCityRock::
	lock
	goto Crystal_Std_SmashRockScript

CianwoodCityChucksWife::
	lock
	faceplayer
	goto_if_set FLAG_GOT_HM02_FLY, CianwoodCityChucksWife_GotFly
	message CianwoodCity_ChucksWifeEasierToFlyText
	waitmessage
	waitbuttonpress
	goto_if_set FLAG_BEAT_CHUCK, CianwoodCityChucksWife_BeatChuck
	message CianwoodCity_ChucksWifeBeatChuckText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CianwoodCityChucksWife_GotFly::
	message CianwoodCity_ChucksWifeChubbyText
	waitmessage
	waitbuttonpress
	goto CianwoodCityChucksWife_Done


CianwoodCityChucksWife_BeatChuck::
	message CianwoodCity_ChucksWifeGiveHMText
	waitmessage
	waitbuttonpress
	giveitem ITEM_HM02_FLY, 1
	compare VAR_RESULT, FALSE
	goto_if_eq CianwoodCityChucksWife_Done
	setflag FLAG_GOT_HM02_FLY
	message CianwoodCity_ChucksWifeFlySpeechText
	waitmessage
	waitbuttonpress
	goto CianwoodCityChucksWife_GotFly



CianwoodCityChucksWife_Done::
	closemessage
	releaseall
	end



CianwoodCity_ObjectEvent::
	lock
	faceplayer
	message CianwoodCity_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


CianwoodCitySuicuneAndEusine::
	lockall
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	delay 30
	playse SE_WARP_OUT
	applymovement 12, CianwoodCitySuicuneApproachMovement
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	delay 30
	playse SE_WARP_OUT
	applymovement 12, CianwoodCitySuicuneDepartMovement
	waitmovement 0
	removeobject 12
	delay 20
	setvar VAR_SCENE_CIANWOOD_CITY, SCENE_CIANWOODCITY_NOOP
	clearflag FLAG_SAW_SUICUNE_ON_ROUTE_42
	setvar VAR_SCENE_ROUTE_42, SCENE_ROUTE42_SUICUNE
	goto_if_set FLAG_FOUGHT_EUSINE, CianwoodCitySuicuneAndEusine_Done
	setflag FLAG_FOUGHT_EUSINE
	@ TODO: playmusic MUSIC_MYSTICALMAN_ENCOUNTER
	clearflag FLAG_CIANWOOD_CITY_EUSINE
	addobject 11
	applymovement 11, CianwoodCityEusineApproachMovement
	waitmovement 0
	message CianwoodCity_EusineSuicuneText
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_LAST_TALKED, 11
	trainerbattle_no_intro TRAINER_MYSTICALMAN_EUSINE, CianwoodCity_EusineBeatenText
	@ TODO: playmusic MUSIC_MYSTICALMAN_ENCOUNTER
	message CianwoodCity_EusineAfterText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 11, CianwoodCityEusineDepartMovement
	waitmovement 0
	removeobject 11
	delay 40
	fadeoutbgm 0
	fadedefaultbgm
	delay 20
	goto CianwoodCitySuicuneAndEusine_Done

CianwoodCitySuicuneApproachMovement:
	@ set_sliding: no walking animation in Crystal; Emerald walks normally
	jump_2_down
	jump_2_down
	jump_2_right
	@ remove_sliding: no walking animation in Crystal; Emerald walks normally
	step_end

CianwoodCitySuicuneDepartMovement:
	@ set_sliding: no walking animation in Crystal; Emerald walks normally
	jump_2_right
	jump_2_up
	jump_2_right
	jump_2_right
	@ remove_sliding: no walking animation in Crystal; Emerald walks normally
	step_end

CianwoodCitySuicuneAndEusine_Done::
	releaseall
	end

CianwoodCityEusineApproachMovement:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end




CianwoodCityEusineDepartMovement:
	walk_down
	walk_down
	walk_down
	walk_down
	step_end
