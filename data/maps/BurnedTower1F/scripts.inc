BurnedTower1F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, BurnedTower1FHoleAndLadderCallback_Callback
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BurnedTower1F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

BurnedTower1F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_BURNED_TOWER_1F, SCENE_BURNEDTOWER1F_MEET_EUSINE, BurnedTower1FMeetEusineScene
	.2byte 0


BurnedTower1FEusineScript::
	msgbox BurnedTower1F_Text_BurnedTower1FEusineText, MSGBOX_NPC
	return


BurnedTower1FMortyScript::
	msgbox BurnedTower1F_Text_BurnedTower1FMortyText, MSGBOX_NPC
	return


BurnedTower1FHPUp::
	finditem ITEM_HP_UP
	return


BurnedTower1FMeetEusineScene::
	lockall
	goto BurnedTower1FMeetEusineScript

BurnedTower1FMeetEusineScript::
	turnobject 2, DIR_SOUTH
	applymovement 2, Crystal_Movement_EmoteShock
	waitmovement 0
	applymovement 2, BurnedTower1FEusineMovement
	waitmovement 0
	message BurnedTower1FEusineIntroText
	waitmessage
	waitbuttonpress
	closemessage
	setobjectxyperm 2, 9, 14
	setvar VAR_SCENE_BURNED_TOWER_1F, SCENE_BURNEDTOWER1F_RIVAL_BATTLE
	releaseall
	end

BurnedTower1FEusineMovement:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	step_end


BurnedTower1FHoleAndLadderCallback_Callback::
	goto_if_set FLAG_HOLE_IN_BURNED_TOWER, BurnedTower1FHoleAndLadderCallback_KeepHoleOpen_Callback
	setmetatile 10, 8, 671, TRUE
	setmetatile 11, 8, 671, TRUE
	setmetatile 10, 9, 641, FALSE
	setmetatile 11, 9, 641, FALSE
	goto BurnedTower1FHoleAndLadderCallback_KeepHoleOpen_Callback

BurnedTower1FHoleAndLadderCallback_KeepHoleOpen_Callback::
	goto_if_set FLAG_RELEASED_THE_BEASTS, BurnedTower1FHoleAndLadderCallback_HideBasement_Callback
	setmetatile 6, 14, 641, FALSE
	setmetatile 7, 14, 641, FALSE
	setmetatile 6, 15, 641, FALSE
	setmetatile 7, 15, 641, FALSE
	goto BurnedTower1FHoleAndLadderCallback_HideBasement_Callback

BurnedTower1FHoleAndLadderCallback_HideBasement_Callback::
	end

BurnedTower1FRock::
	lock
	goto Crystal_Std_SmashRockScript

BurnedTower1F_ObjectEvent::
	lock
	faceplayer
	message BurnedTower1F_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


BurnedTower1F_BurnedTowerRivalBattleScript::
	lockall
	applymovement 3, Crystal_Movement_EmoteShock
	waitmovement 0
	fadeoutbgm 0
	delay 30
	turnobject 3, DIR_EAST
	delay 30
	applymovement OBJ_EVENT_ID_PLAYER, BurnedTower1F_BurnedTowerMovement_PlayerWalksToRival
	waitmovement 0
	applymovement 3, BurnedTower1F_BurnedTowerMovement_RivalWalksToPlayer
	waitmovement 0
	playbgm MUS_ENCOUNTER_RIVAL, FALSE
	message BurnedTower1F_BurnedTowerRival_BeforeText
	waitmessage
	waitbuttonpress
	closemessage
	compare VAR_STARTER_MON, 1
	goto_if_eq BurnedTower1F_BurnedTowerRivalBattleScript_totodile
	compare VAR_STARTER_MON, 0
	goto_if_eq BurnedTower1F_BurnedTowerRivalBattleScript_chikorita
	setvar VAR_LAST_TALKED, 3
	trainerbattle_wintext TRAINER_RIVAL1_3_TOTODILE, 0, BurnedTower1F_BurnedTowerRival_WinText, BurnedTower1F_BurnedTowerRival_LossText
	goto BurnedTower1F_BurnedTowerRivalBattleScript_returnfrombattle

BurnedTower1F_BurnedTowerMovement_PlayerWalksToRival:
	walk_left
	step_end

BurnedTower1F_BurnedTowerMovement_RivalWalksToPlayer:
	walk_right
	step_end


BurnedTower1F_BurnedTowerRivalBattleScript_totodile::
	setvar VAR_LAST_TALKED, 3
	trainerbattle_wintext TRAINER_RIVAL1_3_CHIKORITA, 0, BurnedTower1F_BurnedTowerRival_WinText, BurnedTower1F_BurnedTowerRival_LossText
	goto BurnedTower1F_BurnedTowerRivalBattleScript_returnfrombattle

BurnedTower1F_BurnedTowerRivalBattleScript_chikorita::
	setvar VAR_LAST_TALKED, 3
	trainerbattle_wintext TRAINER_RIVAL1_3_CYNDAQUIL, 0, BurnedTower1F_BurnedTowerRival_WinText, BurnedTower1F_BurnedTowerRival_LossText
	goto BurnedTower1F_BurnedTowerRivalBattleScript_returnfrombattle



BurnedTower1F_BurnedTowerRivalBattleScript_returnfrombattle::
	playbgm MUS_RIVAL_EXIT, FALSE
	message BurnedTower1F_BurnedTowerRival_AfterText1
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_SCENE_BURNED_TOWER_1F, SCENE_BURNEDTOWER1F_NOOP
	setflag FLAG_RIVAL_BURNED_TOWER
	fadeoutbgm 0
	delay 30
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 12
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	playse SE_DOOR
	waitse
	setmetatile 10, 8, 671, TRUE
	setmetatile 11, 8, 671, TRUE
	setmetatile 10, 9, 672, FALSE
	setmetatile 11, 9, 641, FALSE
	special DrawWholeMapView
	delay 30
	applymovement OBJ_EVENT_ID_PLAYER, BurnedTower1FMovement_PlayerStartsToFall
	waitmovement 0
	playse SE_M_TELEPORT
	applymovement 3, Crystal_Movement_EmoteShock
	waitmovement 0
	message BurnedTower1F_BurnedTowerRival_AfterText2
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_HOLE_IN_BURNED_TOWER
	delay 30
	call Crystal_EventScript_WarpCheck
	releaseall
	end


BurnedTower1FMovement_PlayerStartsToFall:
	@ TODO: skyfall_top
	step_end
