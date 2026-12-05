CianwoodCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CianwoodCityFlypointAndSuicuneCallback_Callback
	.byte 0


CianwoodCityYoungster::
	msgbox CianwoodCityYoungster_Text_0, MSGBOX_NPC
	return


CianwoodCityPokefanM::
	msgbox CianwoodCityPokefanM_Text_0, MSGBOX_NPC
	return


CianwoodCityLass::
	msgbox CianwoodCityLass_Text_0, MSGBOX_NPC
	return


CianwoodCitySign::
	msgbox CianwoodCitySign_Text_0, MSGBOX_SIGN
	return


CianwoodGymSign::
	msgbox CianwoodGymSign_Text_0, MSGBOX_SIGN
	return


CianwoodPokecenterSign::
	msgbox CianwoodPokecenterSign_Text_0, MSGBOX_SIGN
	return


CianwoodPharmacySign::
	msgbox CianwoodPharmacySign_Text_0, MSGBOX_SIGN
	return


CianwoodPhotoStudioSign::
	msgbox CianwoodPhotoStudioSign_Text_0, MSGBOX_SIGN
	return


CianwoodPokeSeerSign::
	msgbox CianwoodPokeSeerSign_Text_0, MSGBOX_SIGN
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

CianwoodCity_ChucksWifeEasierToFlyText:
	.string "You crossed the\n"
	.string "sea to get here?\p"
	.string "That must have\n"
	.string "been hard.\p"
	.string "It would be much\n"
	.string "easier if your\p"
	.string "POKéMON knew how\n"
	.string "to FLY…$"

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

CianwoodCity_ChucksWifeBeatChuckText:
	.string "But you can't use\n"
	.string "FLY without this\l"
	.string "city's GYM BADGE.\p"
	.string "If you beat the\n"
	.string "GYM LEADER here,\l"
	.string "come see me.\p"
	.string "I'll have a nice\n"
	.string "gift for you.$"

CianwoodCity_ChucksWifeChubbyText:
	.string "My husband lost to\n"
	.string "you, so he needs\l"
	.string "to train harder.\p"
	.string "That's good, since\n"
	.string "he was getting a\l"
	.string "little chubby.$"

CianwoodCityChucksWife_Done::
	closemessage
	releaseall
	end

CianwoodCity_ChucksWifeGiveHMText:
	.string "That's CIANWOOD's\n"
	.string "GYM BADGE!\p"
	.string "Then you should\n"
	.string "take this HM.$"

CianwoodCity_ChucksWifeFlySpeechText:
	.string "Teach FLY to your\n"
	.string "POKéMON.\p"
	.string "You will be able\n"
	.string "to FLY instantly\p"
	.string "to anywhere you \n"
	.string "have visited.$"

CianwoodCity_ObjectEvent::
	lock
	faceplayer
	message CianwoodCity_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CianwoodCity_ObjectEventText:
	.string "Object event$"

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

CianwoodCity_EusineSuicuneText:
	.string "EUSINE: Yo,\n"
	.string "{PLAYER}.\p"
	.string "Wasn't that\n"
	.string "SUICUNE just now?\p"
	.string "I only caught a\n"
	.string "quick glimpse, but\p"
	.string "I thought I saw\n"
	.string "SUICUNE running on\l"
	.string "the waves.\p"
	.string "SUICUNE is beau-\n"
	.string "tiful and grand.\p"
	.string "And it races\n"
	.string "through towns and\p"
	.string "roads at simply\n"
	.string "awesome speeds.\p"
	.string "It's wonderful…\p"
	.string "I want to see\n"
	.string "SUICUNE up close…\p"
	.string "I've decided.\p"
	.string "I'll battle you as\n"
	.string "a trainer to earn\l"
	.string "SUICUNE's respect!\p"
	.string "Come on, {PLAYER}.\n"
	.string "Let's battle now!$"

CianwoodCity_EusineBeatenText:
	.string "I hate to admit\n"
	.string "it, but you win.$"

CianwoodCity_EusineAfterText:
	.string "You're amazing,\n"
	.string "{PLAYER}!\p"
	.string "No wonder POKéMON\n"
	.string "gravitate to you.\p"
	.string "I get it now.\p"
	.string "I'm going to keep\n"
	.string "searching for\l"
	.string "SUICUNE.\p"
	.string "I'm sure we'll see\n"
	.string "each other again.\p"
	.string "See you around!$"

CianwoodCityEusineDepartMovement:
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

CianwoodCityYoungster_Text_0:
	.string "If you use FLY,\n"
	.string "you can get back\p"
	.string "to OLIVINE in-\n"
	.string "stantly.$"

CianwoodCityPokefanM_Text_0:
	.string "Boulders to the\n"
	.string "north of town can\l"
	.string "be crushed.\p"
	.string "They may be hiding\n"
	.string "something.\p"
	.string "Your POKéMON could\n"
	.string "use ROCK SMASH to\l"
	.string "break them.$"

CianwoodCityLass_Text_0:
	.string "CHUCK, the GYM\n"
	.string "LEADER, spars with\p"
	.string "his fighting POKé-\n"
	.string "MON.$"

CianwoodCitySign_Text_0:
	.string "CIANWOOD CITY\p"
	.string "A Port Surrounded\n"
	.string "by Rough Seas$"

CianwoodGymSign_Text_0:
	.string "CIANWOOD CITY\n"
	.string "POKéMON GYM\p"
	.string "LEADER: CHUCK\p"
	.string "His Roaring Fists\n"
	.string "Do the Talking$"

CianwoodPokecenterSign_Text_0:
	.string "Heal Your POKéMON!\n"
	.string "POKéMON CENTER$"

CianwoodPharmacySign_Text_0:
	.string "500 Years of\n"
	.string "Tradition\p"
	.string "CIANWOOD CITY\n"
	.string "PHARMACY\p"
	.string "We Await Your\n"
	.string "Medicinal Queries$"

CianwoodPhotoStudioSign_Text_0:
	.string "CIANWOOD CITY\n"
	.string "PHOTO STUDIO\p"
	.string "Take a Snapshot as\n"
	.string "a Keepsake!$"

CianwoodPokeSeerSign_Text_0:
	.string "THE POKé SEER\n"
	.string "AHEAD$"
