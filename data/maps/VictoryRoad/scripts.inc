VictoryRoad_MapScripts::
	.byte 0


VictoryRoadTMEarthquake::
	finditem ITEM_TM26_EARTHQUAKE
	return


VictoryRoadMaxRevive::
	finditem ITEM_MAX_REVIVE
	return


VictoryRoadFullRestore::
	finditem ITEM_FULL_RESTORE
	return


VictoryRoadFullHeal::
	finditem ITEM_FULL_HEAL
	return


VictoryRoadHPUp::
	finditem ITEM_HP_UP
	return


VictoryRoad_ObjectEvent::
	lock
	faceplayer
	message VictoryRoad_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


VictoryRoadRivalLeft::
	lockall
	setobjectxyperm 1, 18, 11
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	fadeoutbgm 0
	delay 30
	clearflag FLAG_RIVAL_VICTORY_ROAD
	addobject 1
	applymovement 1, VictoryRoadRivalBattleApproachMovement1
	waitmovement 0
	call VictoryRoadRivalNext_Call
	applymovement 1, VictoryRoadRivalBattleExitMovement1
	waitmovement 0
	removeobject 1
	setvar VAR_SCENE_VICTORY_ROAD, SCENE_VICTORYROAD_NOOP
	fadedefaultbgm
	releaseall
	end

VictoryRoadRivalBattleApproachMovement1:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	step_end

VictoryRoadRivalNext_Call::
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	playbgm MUS_ENCOUNTER_RIVAL, FALSE
	message VictoryRoadRivalBeforeText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_RIVAL_VICTORY_ROAD
	compare VAR_STARTER_MON, 1
	goto_if_eq VictoryRoadRivalNext_GotTotodile_Call
	compare VAR_STARTER_MON, 0
	goto_if_eq VictoryRoadRivalNext_GotChikorita_Call
	setvar VAR_LAST_TALKED, 1
	trainerbattle_wintext TRAINER_RIVAL1_5_TOTODILE, 0, VictoryRoadRivalDefeatText, VictoryRoadRivalVictoryText
	goto VictoryRoadRivalNext_AfterBattle_Call

VictoryRoadRivalBattleExitMovement1:
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end


VictoryRoadRivalNext_GotTotodile_Call::
	setvar VAR_LAST_TALKED, 1
	trainerbattle_wintext TRAINER_RIVAL1_5_CHIKORITA, 0, VictoryRoadRivalDefeatText, VictoryRoadRivalVictoryText
	goto VictoryRoadRivalNext_AfterBattle_Call

VictoryRoadRivalNext_GotChikorita_Call::
	setvar VAR_LAST_TALKED, 1
	trainerbattle_wintext TRAINER_RIVAL1_5_CYNDAQUIL, 0, VictoryRoadRivalDefeatText, VictoryRoadRivalVictoryText
	goto VictoryRoadRivalNext_AfterBattle_Call



VictoryRoadRivalNext_AfterBattle_Call::
	playbgm MUS_RIVAL_EXIT, FALSE
	message VictoryRoadRivalAfterText
	waitmessage
	waitbuttonpress
	closemessage
	return


VictoryRoadRivalRight::
	lockall
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	fadeoutbgm 0
	delay 30
	clearflag FLAG_RIVAL_VICTORY_ROAD
	addobject 1
	applymovement 1, VictoryRoadRivalBattleApproachMovement2
	waitmovement 0
	call VictoryRoadRivalNext_Call
	applymovement 1, VictoryRoadRivalBattleExitMovement2
	waitmovement 0
	removeobject 1
	setvar VAR_SCENE_VICTORY_ROAD, SCENE_VICTORYROAD_NOOP
	fadedefaultbgm
	releaseall
	end

VictoryRoadRivalBattleApproachMovement2:
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	step_end

VictoryRoadRivalBattleExitMovement2:
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	step_end
