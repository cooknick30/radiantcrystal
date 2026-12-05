Route43Gate_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route43GateCheckIfRocketsCallback_Callback
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route43Gate_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

Route43Gate_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_ROUTE_43_GATE, SCENE_ROUTE43GATE_ROCKET_SHAKEDOWN, Route43GateRocketShakedownScene
	.2byte 0


RocketScript_MakingABundle::
	msgbox RocketScript_MakingABundle_Text_0, MSGBOX_NPC
	return


Route43GateRocketShakedownScene::
	lockall
	goto Route43GateRocketTakeoverScript

Route43GateRocketTakeoverScript::
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 0
	goto_if_eq Route43Gate_RocketScript_Southbound
	compare VAR_RESULT, 1
	goto_if_eq Route43Gate_RocketScript_Northbound
	setvar VAR_SCENE_ROUTE_43_GATE, SCENE_ROUTE43GATE_NOOP
	releaseall
	end

Route43Gate_RocketScript_Southbound::
	applymovement OBJ_EVENT_ID_PLAYER, Route43Gate_PlayerStepsIn
	waitmovement 0
	applymovement 3, Crystal_Movement_EmoteShock
	waitmovement 0
	applymovement 3, Route43Gate_Rocket2Script_BlocksYouSouth
	waitmovement 0
	turnobject 2, DIR_NORTH
	applymovement 2, Crystal_Movement_EmoteShock
	waitmovement 0
	applymovement 2, Route43Gate_Rocket1Script_BlocksYouSouth
	waitmovement 0
	message Route43Gate_RocketText_TollFee
	waitmessage
	waitbuttonpress
	checkmoney 999, 0
	compare VAR_RESULT, TRUE
	goto_if_eq Route43Gate_RocketScript_TollSouth
	goto Route43Gate_RocketScript_YoureBrokeSouth

Route43Gate_RocketScript_Northbound::
	applymovement 2, Crystal_Movement_EmoteShock
	waitmovement 0
	applymovement 2, Route43Gate_Rocket1Script_BlocksYouNorth
	waitmovement 0
	turnobject 3, DIR_SOUTH
	applymovement 3, Crystal_Movement_EmoteShock
	waitmovement 0
	applymovement 3, Route43Gate_Rocket2Script_BlocksYouNorth
	waitmovement 0
	message Route43Gate_RocketText_TollFee
	waitmessage
	waitbuttonpress
	checkmoney 999, 0
	compare VAR_RESULT, TRUE
	goto_if_eq Route43Gate_RocketScript_TollNorth
	goto Route43Gate_RocketScript_YoureBrokeNorth

Route43Gate_PlayerStepsIn:
	walk_down
	step_end

Route43Gate_Rocket2Script_BlocksYouSouth:
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	face_up
	step_end

Route43Gate_Rocket1Script_BlocksYouSouth:
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	face_up
	step_end

Route43Gate_RocketText_TollFee:
	.string "Hold it there,\n"
	.string "kiddo!\p"
	.string "The toll is ¥1000\n"
	.string "to go through.$"

Route43Gate_RocketScript_TollSouth::
	removemoney 1000, 0
	message Route43Gate_RocketText_ThankYou
	waitmessage
	goto Route43Gate_RocketScript_ShakeDownSouth

Route43Gate_RocketScript_YoureBrokeSouth::
	removemoney 1000, 0
	message Route43Gate_RocketText_AllYouGot
	waitmessage
	goto Route43Gate_RocketScript_ShakeDownSouth

Route43Gate_Rocket1Script_BlocksYouNorth:
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	face_down
	step_end

Route43Gate_Rocket2Script_BlocksYouNorth:
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	face_down
	step_end

Route43Gate_RocketScript_TollNorth::
	removemoney 1000, 0
	message Route43Gate_RocketText_ThankYou
	waitmessage
	goto Route43Gate_RocketScript_ShakeDownNorth

Route43Gate_RocketScript_YoureBrokeNorth::
	removemoney 1000, 0
	message Route43Gate_RocketText_AllYouGot
	waitmessage
	goto Route43Gate_RocketScript_ShakeDownNorth

Route43Gate_RocketText_ThankYou:
	.string "Thank you very\n"
	.string "much!$"

Route43Gate_RocketScript_ShakeDownSouth::
	waitbuttonpress
	closemessage
	applymovement 2, Route43Gate_Rocket1Script_LetsYouPassSouth
	waitmovement 0
	applymovement 3, Route43Gate_Rocket2Script_LetsYouPassSouth
	waitmovement 0
	setvar VAR_SCENE_ROUTE_43_GATE, SCENE_ROUTE43GATE_NOOP
	fadedefaultbgm
	releaseall
	end

Route43Gate_RocketText_AllYouGot:
	.string "Then pay what you\n"
	.string "have, please.$"

Route43Gate_RocketScript_ShakeDownNorth::
	waitbuttonpress
	closemessage
	applymovement 3, Route43Gate_Rocket2Script_LetsYouPassNorth
	waitmovement 0
	applymovement 2, Route43Gate_Rocket1Script_LetsYouPassNorth
	waitmovement 0
	setvar VAR_SCENE_ROUTE_43_GATE, SCENE_ROUTE43GATE_NOOP
	fadedefaultbgm
	releaseall
	end

Route43Gate_Rocket1Script_LetsYouPassSouth:
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	step_end

Route43Gate_Rocket2Script_LetsYouPassSouth:
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	face_up
	step_end

Route43Gate_Rocket2Script_LetsYouPassNorth:
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	step_end

Route43Gate_Rocket1Script_LetsYouPassNorth:
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	face_down
	step_end

Route43GateCheckIfRocketsCallback_Callback::
	goto_if_set FLAG_CLEARED_ROCKET_HIDEOUT, Route43GateCheckIfRocketsCallback_NoRockets_Callback
	@ setmapscene ROUTE_43, 0 (that map has no scene variable in Crystal either)
	end

Route43GateCheckIfRocketsCallback_NoRockets_Callback::
	@ setmapscene ROUTE_43, 1 (that map has no scene variable in Crystal either)
	end

Route43Gate_OfficerScript_GuardWithSludgeBomb::
	lock
	faceplayer
	goto_if_set FLAG_GOT_TM36_SLUDGE_BOMB, Route43Gate_OfficerScript_GuardWithSludgeBomb_GotSludgeBomb
	message Route43Gate_OfficerText_FoundTM
	waitmessage
	waitbuttonpress
	giveitem ITEM_TM36_SLUDGE_BOMB, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route43Gate_OfficerScript_GuardWithSludgeBomb_NoRoomForSludgeBomb
	setflag FLAG_GOT_TM36_SLUDGE_BOMB
	closemessage
	releaseall
	end

Route43Gate_OfficerScript_GuardWithSludgeBomb_GotSludgeBomb::
	message Route43Gate_OfficerText_AvoidGrass
	waitmessage
	waitbuttonpress
	goto Route43Gate_OfficerScript_GuardWithSludgeBomb_NoRoomForSludgeBomb

Route43Gate_OfficerText_FoundTM:
	.string "I got chased from\n"
	.string "my post by these\l"
	.string "thugs in black.\p"
	.string "They left this\n"
	.string "behind.\p"
	.string "It makes me uncom-\n"
	.string "fortable. Could\l"
	.string "you take it away?$"

Route43Gate_OfficerScript_GuardWithSludgeBomb_NoRoomForSludgeBomb::
	closemessage
	releaseall
	end

Route43Gate_OfficerText_AvoidGrass:
	.string "Use this gate to\n"
	.string "avoid walking in\l"
	.string "the grass.$"

RocketScript_MakingABundle_Text_0:
	.string "He-he-he. We're\n"
	.string "making a bundle.\p"
	.string "Everyone wants to\n"
	.string "see what's going\p"
	.string "on up at LAKE OF\n"
	.string "RAGE.$"
