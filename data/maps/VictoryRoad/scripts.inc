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

VictoryRoad_ObjectEventText:
	.string "Object event$"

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

VictoryRoadRivalBeforeText:
	.string "Hold it.\p"
	.string "…Are you going to\n"
	.string "take the POKéMON\l"
	.string "LEAGUE challenge?\p"
	.string "…Don't make me\n"
	.string "laugh.\p"
	.string "You're so much\n"
	.string "weaker than I am.\p"
	.string "I'm not like I was\n"
	.string "before.\p"
	.string "I now have the\n"
	.string "best and strongest\p"
	.string "POKéMON with me.\n"
	.string "I'm invincible!\p"
	.string "{PLAYER}!\n"
	.string "I challenge you!$"

VictoryRoadRivalNext_GotTotodile_Call::
	setvar VAR_LAST_TALKED, 1
	trainerbattle_wintext TRAINER_RIVAL1_5_CHIKORITA, 0, VictoryRoadRivalDefeatText, VictoryRoadRivalVictoryText
	goto VictoryRoadRivalNext_AfterBattle_Call

VictoryRoadRivalNext_GotChikorita_Call::
	setvar VAR_LAST_TALKED, 1
	trainerbattle_wintext TRAINER_RIVAL1_5_CYNDAQUIL, 0, VictoryRoadRivalDefeatText, VictoryRoadRivalVictoryText
	goto VictoryRoadRivalNext_AfterBattle_Call

VictoryRoadRivalDefeatText:
	.string "…I couldn't win…\p"
	.string "I gave it every-\n"
	.string "thing I had…\p"
	.string "What you possess,\n"
	.string "and what I lack…\p"
	.string "I'm beginning to\n"
	.string "understand what\p"
	.string "that dragon master\n"
	.string "said to me…$"

VictoryRoadRivalVictoryText:
	.string "…Humph!\p"
	.string "When it comes down\n"
	.string "to it, nothing can\l"
	.string "beat power.\p"
	.string "I don't need any-\n"
	.string "thing else.$"

VictoryRoadRivalNext_AfterBattle_Call::
	playbgm MUS_RIVAL_EXIT, FALSE
	message VictoryRoadRivalAfterText
	waitmessage
	waitbuttonpress
	closemessage
	return

VictoryRoadRivalAfterText:
	.string "…I haven't given up\n"
	.string "on becoming the\l"
	.string "greatest trainer…\p"
	.string "I'm going to find\n"
	.string "out why I can't\p"
	.string "win and become\n"
	.string "stronger…\p"
	.string "When I do, I will\n"
	.string "challenge you.\p"
	.string "And I'll beat you\n"
	.string "down with all my\l"
	.string "power.\p"
	.string "…Humph! You keep\n"
	.string "at it until then.$"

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
