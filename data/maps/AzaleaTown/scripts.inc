AzaleaTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AzaleaTownFlypointCallback_Callback
	.byte 0


AzaleaTownRocket1Script::
	msgbox AzaleaTown_Text_AzaleaTownRocket1Text, MSGBOX_NPC
	return


AzaleaTownTeacherScript::
	msgbox AzaleaTown_Text_AzaleaTownTeacherText, MSGBOX_NPC
	return


AzaleaTownYoungsterScript::
	msgbox AzaleaTown_Text_AzaleaTownYoungsterText, MSGBOX_NPC
	return


WhiteApricornTree::
	setvar VAR_0x8004, 20
	goto Crystal_EventScript_FruitTree
	return


AzaleaTownRocket2Script::
	msgbox AzaleaTown_Text_AzaleaTownRocket2Text, MSGBOX_NPC
	return


AzaleaTownSign::
	msgbox AzaleaTown_Text_AzaleaTownSignText, MSGBOX_SIGN
	return


KurtsHouseSign::
	msgbox AzaleaTown_Text_KurtsHouseSignText, MSGBOX_SIGN
	return


AzaleaGymSign::
	msgbox AzaleaTown_Text_AzaleaGymSignText, MSGBOX_SIGN
	return


SlowpokeWellSign::
	msgbox AzaleaTown_Text_SlowpokeWellSignText, MSGBOX_SIGN
	return


CharcoalKilnSign::
	msgbox AzaleaTown_Text_CharcoalKilnSignText, MSGBOX_SIGN
	return


AzaleaTownPokecenterSign::
	msgbox Crystal_StdText_PokecenterSignText, MSGBOX_SIGN
	return


AzaleaTownMartSign::
	msgbox Crystal_StdText_MartSignText, MSGBOX_SIGN
	return


AzaleaTownIlextForestSign::
	msgbox AzaleaTown_Text_AzaleaTownIlexForestSignText, MSGBOX_SIGN
	return


AzaleaTownFlypointCallback_Callback::
	setflag FLAG_VISITED_AZALEA_TOWN
	end

AzaleaTownGrampsScript::
	lock
	faceplayer
	goto_if_set FLAG_CLEARED_SLOWPOKE_WELL, AzaleaTownGrampsScript_ClearedWell
	message AzaleaTownGrampsTextBefore
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

AzaleaTownGrampsScript_ClearedWell::
	message AzaleaTownGrampsTextAfter
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



AzaleaTownSlowpokeScript::
	lock
	message AzaleaTownSlowpokeText1
	waitmessage
	delay 120
	message AzaleaTownSlowpokeText2
	waitmessage
	playmoncry SPECIES_SLOWPOKE, 0
	waitbuttonpress
	closemessage
	releaseall
	end



AzaleaTown_ObjectEvent::
	lock
	faceplayer
	message AzaleaTown_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


AzaleaTownKurtScript::
	lock
	faceplayer
	message AzaleaTownKurtText3
	waitmessage
	waitbuttonpress
	turnobject 12, DIR_WEST
	closemessage
	releaseall
	end


AzaleaTownRivalBattleScene1::
	lockall
	setobjectxyperm 10, 11, 11
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	fadeoutbgm 0
	delay 30
	clearflag FLAG_RIVAL_AZALEA_TOWN
	addobject 10
	applymovement 10, AzaleaTownRivalBattleApproachMovement1
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	goto AzaleaTownRivalBattleScript

AzaleaTownRivalBattleApproachMovement1:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	face_up
	step_end

AzaleaTownRivalBattleScript::
	playbgm MUS_ENCOUNTER_RIVAL, FALSE
	message AzaleaTownRivalBeforeText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_RIVAL_AZALEA_TOWN
	compare VAR_STARTER_MON, 1
	goto_if_eq AzaleaTownRivalBattleScript_Totodile
	compare VAR_STARTER_MON, 0
	goto_if_eq AzaleaTownRivalBattleScript_Chikorita
	setvar VAR_LAST_TALKED, 10
	trainerbattle_wintext TRAINER_RIVAL_AZALEA_CYNDAQUIL, 0, AzaleaTownRivalWinText, AzaleaTownRivalLossText
	goto AzaleaTownRivalBattleScript_AfterBattle


AzaleaTownRivalBattleScript_Totodile::
	setvar VAR_LAST_TALKED, 10
	trainerbattle_wintext TRAINER_RIVAL_AZALEA_TOTODILE, 0, AzaleaTownRivalWinText, AzaleaTownRivalLossText
	goto AzaleaTownRivalBattleScript_AfterBattle

AzaleaTownRivalBattleScript_Chikorita::
	setvar VAR_LAST_TALKED, 10
	trainerbattle_wintext TRAINER_RIVAL_AZALEA_CHIKORITA, 0, AzaleaTownRivalWinText, AzaleaTownRivalLossText
	goto AzaleaTownRivalBattleScript_AfterBattle



AzaleaTownRivalBattleScript_AfterBattle::
	playbgm MUS_RIVAL_EXIT, FALSE
	message AzaleaTownRivalAfterText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	applymovement 10, AzaleaTownRivalBattleExitMovement
	waitmovement 0
	playse SE_EXIT
	removeobject 10
	setvar VAR_SCENE_AZALEA_TOWN, SCENE_AZALEATOWN_NOOP
	waitse
	fadedefaultbgm
	releaseall
	end


AzaleaTownRivalBattleExitMovement:
	walk_left
	walk_left
	walk_left
	step_end

AzaleaTownRivalBattleScene2::
	lockall
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	fadeoutbgm 0
	delay 30
	clearflag FLAG_RIVAL_AZALEA_TOWN
	addobject 10
	applymovement 10, AzaleaTownRivalBattleApproachMovement2
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	goto AzaleaTownRivalBattleScript

AzaleaTownRivalBattleApproachMovement2:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	face_down
	step_end

AzaleaTownCelebiScene::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, AzaleaTownPlayerLeavesKurtsHouseMovement
	waitmovement 0
	message AzaleaTownKurtText1
	waitmessage
	waitbuttonpress
	turnobject 12, DIR_EAST
	message AzaleaTownKurtText2
	waitmessage
	waitbuttonpress
	message AzaleaTownKurtText3
	waitmessage
	waitbuttonpress
	giveitem ITEM_GS_BALL, 1
	turnobject 12, DIR_WEST
	setflag FLAG_ENGINE_FOREST_IS_RESTLESS
	clearflag FLAG_ILEX_FOREST_LASS
	setflag FLAG_ROUTE_34_ILEX_FOREST_GATE_LASS
	setvar VAR_SCENE_AZALEA_TOWN, SCENE_AZALEATOWN_NOOP
	closemessage
	releaseall
	end

AzaleaTownPlayerLeavesKurtsHouseMovement:
	walk_left
	walk_left
	walk_up
	face_left
	step_end
