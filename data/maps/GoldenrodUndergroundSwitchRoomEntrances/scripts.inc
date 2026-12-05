GoldenrodUndergroundSwitchRoomEntrances_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_Callback
	.byte 0


GoldenrodUndergroundSwitchRoomEntrancesTeacherScript::
	msgbox GoldenrodUndergroundSwitchRoomEntrancesTeacherScript_Text_0, MSGBOX_NPC
	return


GoldenrodUndergroundSwitchRoomEntrancesSuperNerdScript::
	msgbox GoldenrodUndergroundSwitchRoomEntrancesSuperNerdScript_Text_0, MSGBOX_NPC
	return


GoldenrodUndergroundSwitchRoomEntrancesSmokeBall::
	finditem ITEM_SMOKE_BALL
	return


GoldenrodUndergroundSwitchRoomEntrancesFullHeal::
	finditem ITEM_FULL_HEAL
	return


GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_Callback::
	@ TODO: for n, 1, ugdoor_n + 1
	@ TODO: changeugdoor n, OPEN
	goto GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door__Callback

GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback_door__Callback::
	@ TODO: {d:n}_closed
	@ TODO: endr
	end

GoldenrodUndergroundSwitchRoomEntrances_TrainerBurglarDuncan::
	trainerbattle_single TRAINER_BURGLAR_DUNCAN, GoldenrodUndergroundSwitchRoomEntrances_BurglarDuncanSeenText, GoldenrodUndergroundSwitchRoomEntrances_BurglarDuncanBeatenText
	goto GoldenrodUndergroundSwitchRoomEntrances_TrainerBurglarDuncan_Script

GoldenrodUndergroundSwitchRoomEntrances_BurglarDuncanSeenText:
	.string "Fork over your\n"
	.string "goodies!$"

GoldenrodUndergroundSwitchRoomEntrances_BurglarDuncanBeatenText:
	.string "Mercy!$"

GoldenrodUndergroundSwitchRoomEntrances_TrainerBurglarDuncan_Script::
	message GoldenrodUndergroundSwitchRoomEntrances_BurglarDuncanAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_BurglarDuncanAfterBattleText:
	.string "Steal and sell!\n"
	.string "That's basic in\l"
	.string "crime, kid!$"

GoldenrodUndergroundSwitchRoomEntrances_TrainerBurglarEddie::
	trainerbattle_single TRAINER_BURGLAR_EDDIE, GoldenrodUndergroundSwitchRoomEntrances_BurglarEddieSeenText, GoldenrodUndergroundSwitchRoomEntrances_BurglarEddieBeatenText
	goto GoldenrodUndergroundSwitchRoomEntrances_TrainerBurglarEddie_Script

GoldenrodUndergroundSwitchRoomEntrances_BurglarEddieSeenText:
	.string "They ditched this\n"
	.string "project before\l"
	.string "they finished.\p"
	.string "I'm searching for\n"
	.string "leftover loot.$"

GoldenrodUndergroundSwitchRoomEntrances_BurglarEddieBeatenText:
	.string "Over the top!$"

GoldenrodUndergroundSwitchRoomEntrances_TrainerBurglarEddie_Script::
	message GoldenrodUndergroundSwitchRoomEntrances_BurglarEddieAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_BurglarEddieAfterBattleText:
	.string "UNDERGROUND WARE-\n"
	.string "HOUSE?\p"
	.string "What do you want\n"
	.string "to go there for?\p"
	.string "There's nothing\n"
	.string "down there.$"

GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM13::
	trainerbattle_single TRAINER_GRUNT_M_13, GoldenrodUndergroundSwitchRoomEntrances_GruntM13SeenText, GoldenrodUndergroundSwitchRoomEntrances_GruntM13BeatenText
	goto GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM13_Script

GoldenrodUndergroundSwitchRoomEntrances_GruntM13SeenText:
	.string "I don't care if\n"
	.string "you're lost.\p"
	.string "You show up here,\n"
	.string "you're nothing but\l"
	.string "a victim!$"

GoldenrodUndergroundSwitchRoomEntrances_GruntM13BeatenText:
	.string "Urk! Yeah, think\n"
	.string "you're cool, huh?$"

GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM13_Script::
	message GoldenrodUndergroundSwitchRoomEntrances_GruntM13AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_GruntM13AfterBattleText:
	.string "You must have ice\n"
	.string "in your veins to\l"
	.string "dis TEAM ROCKET.$"

GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM11::
	trainerbattle_single TRAINER_GRUNT_M_11, GoldenrodUndergroundSwitchRoomEntrances_GruntM11SeenText, GoldenrodUndergroundSwitchRoomEntrances_GruntM11BeatenText
	goto GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM11_Script

GoldenrodUndergroundSwitchRoomEntrances_GruntM11SeenText:
	.string "Open one shutter,\n"
	.string "another closes.\p"
	.string "Bet you can't get\n"
	.string "where you want!$"

GoldenrodUndergroundSwitchRoomEntrances_GruntM11BeatenText:
	.string "Drat! I was sunk\n"
	.string "by indecision!$"

GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM11_Script::
	message GoldenrodUndergroundSwitchRoomEntrances_GruntM11AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_GruntM11AfterBattleText:
	.string "I'm confused too…\n"
	.string "The switch on the\p"
	.string "end is the one to\n"
	.string "press first, but…$"

GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM25::
	trainerbattle_single TRAINER_GRUNT_M_25, GoldenrodUndergroundSwitchRoomEntrances_GruntM25SeenText, GoldenrodUndergroundSwitchRoomEntrances_GruntM25BeatenText
	goto GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM25_Script

GoldenrodUndergroundSwitchRoomEntrances_GruntM25SeenText:
	.string "Kwahaha!\p"
	.string "Confounded by the\n"
	.string "shutters, are we?\p"
	.string "I'll let you in on\n"
	.string "a secret if you\l"
	.string "can beat me!$"

GoldenrodUndergroundSwitchRoomEntrances_GruntM25BeatenText:
	.string "Uwww…\n"
	.string "I blew it.$"

GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM25_Script::
	message GoldenrodUndergroundSwitchRoomEntrances_GruntM25AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_GruntM25AfterBattleText:
	.string "All right. A hint!\p"
	.string "Change the order\n"
	.string "of switching.\p"
	.string "That'll change the\n"
	.string "ways the shutters\l"
	.string "open and close.$"

GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntF3::
	trainerbattle_single TRAINER_GRUNT_F_3, GoldenrodUndergroundSwitchRoomEntrances_GruntF3SeenText, GoldenrodUndergroundSwitchRoomEntrances_GruntF3BeatenText
	goto GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntF3_Script

GoldenrodUndergroundSwitchRoomEntrances_GruntF3SeenText:
	.string "Are you lost? No,\n"
	.string "you can't be.\p"
	.string "You don't have\n"
	.string "that scared look.\p"
	.string "I'll give you\n"
	.string "something to be\l"
	.string "scared about!$"

GoldenrodUndergroundSwitchRoomEntrances_GruntF3BeatenText:
	.string "How could you?$"

GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntF3_Script::
	message GoldenrodUndergroundSwitchRoomEntrances_GruntF3AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_GruntF3AfterBattleText:
	.string "Go wherever you'd\n"
	.string "like! Get lost!\l"
	.string "See if I care!$"

GoldenrodUndergroundSwitchRoomEntrances_ObjectEvent::
	lock
	faceplayer
	message GoldenrodUndergroundSwitchRoomEntrances_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_ObjectEventText:
	.string "Object event$"

GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalScene1::
	lockall
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	fadeoutbgm 0
	delay 30
	playse SE_EXIT
	clearflag FLAG_RIVAL_GOLDENROD_UNDERGROUND
	addobject 11
	waitse
	applymovement 11, GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalApproachMovement1
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	call GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_Call
	applymovement 11, GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalRetreatMovement1
	waitmovement 0
	playse SE_EXIT
	removeobject 11
	setvar VAR_SCENE_GOLDENROD_UNDERGROUND_SWITCH_ROOM_ENTRANCES, SCENE_GOLDENRODUNDERGROUNDSWITCHROOMENTRANCES_NOOP
	waitse
	fadedefaultbgm
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalApproachMovement1:
	walk_down
	walk_left
	walk_left
	walk_left
	step_end

GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_Call::
	goto_if_set FLAG_RIVAL_BURNED_TOWER, GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_Continue_Call
	setflag FLAG_RIVAL_BURNED_TOWER
	setvar VAR_SCENE_BURNED_TOWER_1F, SCENE_BURNEDTOWER1F_RIVAL_BATTLE
	goto GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_Continue_Call

GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalRetreatMovement1:
	walk_right
	walk_right
	walk_right
	walk_up
	step_end

GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_Continue_Call::
	playbgm MUS_ENCOUNTER_RIVAL, FALSE
	message GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBeforeText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_RIVAL_GOLDENROD_UNDERGROUND
	compare VAR_STARTER_MON, 1
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_Totodile_Call
	compare VAR_STARTER_MON, 0
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_Chikorita_Call
	setvar VAR_LAST_TALKED, 11
	trainerbattle_wintext TRAINER_RIVAL1_4_TOTODILE, 0, GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalWinText, GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalLossText
	goto GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_FinishRivalBattle_Call

GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBeforeText:
	.string "Hold it!\p"
	.string "I saw you, so I\n"
	.string "tailed you.\p"
	.string "I don't need you\n"
	.string "underfoot while I\p"
	.string "take care of TEAM\n"
	.string "ROCKET.\p"
	.string "…Wait a second.\n"
	.string "You beat me be-\l"
	.string "fore, didn't you?\p"
	.string "That was just a\n"
	.string "fluke.\p"
	.string "But I repay my\n"
	.string "debts!$"

GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_Totodile_Call::
	setvar VAR_LAST_TALKED, 11
	trainerbattle_wintext TRAINER_RIVAL1_4_CHIKORITA, 0, GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalWinText, GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalLossText
	goto GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_FinishRivalBattle_Call

GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_Chikorita_Call::
	setvar VAR_LAST_TALKED, 11
	trainerbattle_wintext TRAINER_RIVAL1_4_CYNDAQUIL, 0, GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalWinText, GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalLossText
	goto GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_FinishRivalBattle_Call

GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalWinText:
	.string "…Why…\n"
	.string "Why do I lose?\p"
	.string "I've assembled the\n"
	.string "toughest POKéMON.\p"
	.string "I didn't ease up\n"
	.string "on the gas.\p"
	.string "So why do I lose?$"

GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalLossText:
	.string "Humph. This is my\n"
	.string "real power, wimp.\p"
	.string "I'll make TEAM\n"
	.string "ROCKET history.\p"
	.string "And I'm going to\n"
	.string "grind that LANCE\l"
	.string "under my heels.$"

GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_FinishRivalBattle_Call::
	playbgm MUS_RIVAL_EXIT, FALSE
	message GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalAfterText
	waitmessage
	waitbuttonpress
	closemessage
	return

GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalAfterText:
	.string "…I don't under-\n"
	.string "stand…\p"
	.string "Is what that LANCE\n"
	.string "guy said true?\p"
	.string "That I don't treat\n"
	.string "POKéMON properly?\p"
	.string "Love…\p"
	.string "Trust…\p"
	.string "Are they really\n"
	.string "what I lack?\p"
	.string "Are they keeping\n"
	.string "me from winning?\p"
	.string "I… I just don't\n"
	.string "understand.\p"
	.string "But it's not going\n"
	.string "to end here.\p"
	.string "Not now. Not\n"
	.string "because of this.\p"
	.string "I won't give up my\n"
	.string "dream of becoming\p"
	.string "the world's best\n"
	.string "POKéMON trainer!$"

GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalScene2::
	lockall
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	fadeoutbgm 0
	delay 30
	playse SE_EXIT
	clearflag FLAG_RIVAL_GOLDENROD_UNDERGROUND
	addobject 11
	waitse
	applymovement 11, GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalApproachMovement2
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	call GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalBattleScript_Call
	applymovement 11, GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalRetreatMovement2
	waitmovement 0
	playse SE_EXIT
	removeobject 11
	setvar VAR_SCENE_GOLDENROD_UNDERGROUND_SWITCH_ROOM_ENTRANCES, SCENE_GOLDENRODUNDERGROUNDSWITCHROOMENTRANCES_NOOP
	waitse
	fadedefaultbgm
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalApproachMovement2:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	step_end

GoldenrodUndergroundSwitchRoomEntrances_UndergroundRivalRetreatMovement2:
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	step_end

GoldenrodUndergroundSwitchRoomEntrances_Switch1Script::
	lockall
	message GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_Switch1
	waitmessage
	waitbuttonpress
	goto_if_set FLAG_SWITCH_1, GoldenrodUndergroundSwitchRoomEntrances_Switch1Script_On
	message GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_OffTurnOn
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_DontToggle
	copyvar VAR_RESULT, VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS
	addvar VAR_RESULT, 1
	copyvar VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS, VAR_RESULT
	setflag FLAG_SWITCH_1
	goto GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors

GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_Switch1:
	.string "It's labeled\n"
	.string "SWITCH 1.$"

GoldenrodUndergroundSwitchRoomEntrances_Switch1Script_On::
	message GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_OnTurnOff
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_DontToggle
	copyvar VAR_RESULT, VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS
	addvar VAR_RESULT, -1
	copyvar VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS, VAR_RESULT
	clearflag FLAG_SWITCH_1
	goto GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors

GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_OffTurnOn:
	.string "It's OFF.\n"
	.string "Turn it ON?$"

GoldenrodUndergroundSwitchRoomEntrances_DontToggle::
	closemessage
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors::
	copyvar VAR_RESULT, VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS
	compare VAR_RESULT, 0
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position0
	compare VAR_RESULT, 1
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position1
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position2
	compare VAR_RESULT, 3
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position3
	compare VAR_RESULT, 4
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position4
	compare VAR_RESULT, 5
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position5
	compare VAR_RESULT, 6
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position6
	compare VAR_RESULT, 7
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_EmergencyPosition
	goto GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position0

GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_OnTurnOff:
	.string "It's ON.\n"
	.string "Turn it OFF?$"

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position0::
	playse SE_DOOR
	special DrawWholeMapView
	closemessage
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position1::
	playse SE_DOOR
	special DrawWholeMapView
	closemessage
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position2::
	playse SE_DOOR
	special DrawWholeMapView
	closemessage
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position3::
	playse SE_DOOR
	special DrawWholeMapView
	closemessage
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position4::
	playse SE_DOOR
	special DrawWholeMapView
	closemessage
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position5::
	playse SE_DOOR
	special DrawWholeMapView
	closemessage
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_Position6::
	playse SE_DOOR
	special DrawWholeMapView
	closemessage
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors_EmergencyPosition::
	playse SE_DOOR
	special DrawWholeMapView
	closemessage
	setvar VAR_RESULT, 6
	copyvar VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS, VAR_RESULT
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_Switch2Script::
	lockall
	message GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_Switch2
	waitmessage
	waitbuttonpress
	goto_if_set FLAG_SWITCH_2, GoldenrodUndergroundSwitchRoomEntrances_Switch2Script_On
	message GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_OffTurnOn
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_DontToggle
	copyvar VAR_RESULT, VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS
	addvar VAR_RESULT, 2
	copyvar VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS, VAR_RESULT
	setflag FLAG_SWITCH_2
	goto GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors

GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_Switch2:
	.string "It's labeled\n"
	.string "SWITCH 2.$"

GoldenrodUndergroundSwitchRoomEntrances_Switch2Script_On::
	message GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_OnTurnOff
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_DontToggle
	copyvar VAR_RESULT, VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS
	addvar VAR_RESULT, -2
	copyvar VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS, VAR_RESULT
	clearflag FLAG_SWITCH_2
	goto GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors

GoldenrodUndergroundSwitchRoomEntrances_Switch3Script::
	lockall
	message GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_Switch3
	waitmessage
	waitbuttonpress
	goto_if_set FLAG_SWITCH_3, GoldenrodUndergroundSwitchRoomEntrances_Switch3Script_On
	message GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_OffTurnOn
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_DontToggle
	copyvar VAR_RESULT, VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS
	addvar VAR_RESULT, 3
	copyvar VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS, VAR_RESULT
	setflag FLAG_SWITCH_3
	goto GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors

GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_Switch3:
	.string "It's labeled\n"
	.string "SWITCH 3.$"

GoldenrodUndergroundSwitchRoomEntrances_Switch3Script_On::
	message GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_OnTurnOff
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_DontToggle
	copyvar VAR_RESULT, VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS
	addvar VAR_RESULT, -3
	copyvar VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS, VAR_RESULT
	clearflag FLAG_SWITCH_3
	goto GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors

GoldenrodUndergroundSwitchRoomEntrances_EmergencySwitchScript::
	lockall
	message GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_Emergency
	waitmessage
	waitbuttonpress
	goto_if_set FLAG_EMERGENCY_SWITCH, GoldenrodUndergroundSwitchRoomEntrances_EmergencySwitchScript_On
	message GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_OffTurnOn
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_DontToggle
	setvar VAR_RESULT, 7
	copyvar VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS, VAR_RESULT
	setflag FLAG_EMERGENCY_SWITCH
	setflag FLAG_SWITCH_1
	setflag FLAG_SWITCH_2
	setflag FLAG_SWITCH_3
	goto GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors

GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_Emergency:
	.string "It's labeled\n"
	.string "EMERGENCY.$"

GoldenrodUndergroundSwitchRoomEntrances_EmergencySwitchScript_On::
	message GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_OnTurnOff
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodUndergroundSwitchRoomEntrances_DontToggle
	setvar VAR_RESULT, 0
	copyvar VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS, VAR_RESULT
	clearflag FLAG_EMERGENCY_SWITCH
	clearflag FLAG_SWITCH_1
	clearflag FLAG_SWITCH_2
	clearflag FLAG_SWITCH_3
	goto GoldenrodUndergroundSwitchRoomEntrances_UpdateDoors

GoldenrodUndergroundSwitchRoomEntrancesTeacherScript_Text_0:
	.string "There are some\n"
	.string "shops downstairs…\p"
	.string "But there are\n"
	.string "also trainers.\p"
	.string "I'm scared to go\n"
	.string "down there.$"

GoldenrodUndergroundSwitchRoomEntrancesSuperNerdScript_Text_0:
	.string "I was challenged\n"
	.string "to a battle down-\l"
	.string "stairs.\p"
	.string "It's rough down\n"
	.string "there. You'd\l"
	.string "better be careful.$"
