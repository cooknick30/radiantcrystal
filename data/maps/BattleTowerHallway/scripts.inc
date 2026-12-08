BattleTowerHallway_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, BattleTowerHallwayOpenDoorCallback
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleTowerHallway_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

BattleTowerHallway_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_BATTLE_TOWER_HALLWAY, SCENE_BATTLETOWERHALLWAY_ENTER, BattleTowerHallwayEnterScene
	.2byte 0


BattleTowerHallwayOpenDoorCallback::
	@ Emerald's corridor has two battle rooms: levels 10 to 40 go to the
	@ near one, 50 to 100 to the far one. Its door stands open on arrival.
	specialvar VAR_RESULT, Crystal_GetBattleTowerLevelGroup
	compare VAR_RESULT, 5
	goto_if_ge BattleTowerHallwayOpenDoorCallback_Far
	setmetatile 12, 0, METATILE_EmeraldBattleTower_CorridorOpenDoor_Top, 1
	setmetatile 12, 1, METATILE_EmeraldBattleTower_CorridorOpenDoor_Bottom, 0
	end

BattleTowerHallwayOpenDoorCallback_Far::
	setmetatile 15, 0, METATILE_EmeraldBattleTower_CorridorOpenDoor_Top, 1
	setmetatile 15, 1, METATILE_EmeraldBattleTower_CorridorOpenDoor_Bottom, 0
	end

BattleTowerHallwayEnterScene::
	lockall
	setvar VAR_SCENE_BATTLE_TOWER_HALLWAY, SCENE_BATTLETOWERHALLWAY_NOOP
	goto BattleTowerHallwayChooseBattleRoomScript

BattleTowerHallwayChooseBattleRoomScript::
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, OBJ_EVENT_ID_PLAYER
	special Crystal_StartFollow
	specialvar VAR_RESULT, Crystal_GetBattleTowerLevelGroup
	goto BattleTowerHallwayChooseBattleRoomScript_WalkToChosenBattleRoom

BattleTowerHallwayChooseBattleRoomScript_WalkToChosenBattleRoom::
	compare VAR_RESULT, 3
	goto_if_eq BattleTowerHallwayChooseBattleRoomScript_L30L40
	compare VAR_RESULT, 4
	goto_if_eq BattleTowerHallwayChooseBattleRoomScript_L30L40
	compare VAR_RESULT, 5
	goto_if_eq BattleTowerHallwayChooseBattleRoomScript_L50L60
	compare VAR_RESULT, 6
	goto_if_eq BattleTowerHallwayChooseBattleRoomScript_L50L60
	compare VAR_RESULT, 7
	goto_if_eq BattleTowerHallwayChooseBattleRoomScript_L70L80
	compare VAR_RESULT, 8
	goto_if_eq BattleTowerHallwayChooseBattleRoomScript_L70L80
	compare VAR_RESULT, 9
	goto_if_eq BattleTowerHallwayChooseBattleRoomScript_L90L100
	compare VAR_RESULT, 10
	goto_if_eq BattleTowerHallwayChooseBattleRoomScript_L90L100
	applymovement 1, BattleTowerHallway_MovementData_BattleTowerHallwayWalkTo1020Room
	waitmovement 0
	goto BattleTowerHallwayChooseBattleRoomScript_EnterBattleRoom

BattleTowerHallwayChooseBattleRoomScript_L30L40::
	applymovement 1, BattleTowerHallway_MovementData_BattleTowerHallwayWalkTo3040Room
	waitmovement 0
	goto BattleTowerHallwayChooseBattleRoomScript_EnterBattleRoom

BattleTowerHallwayChooseBattleRoomScript_L50L60::
	applymovement 1, BattleTowerHallway_MovementData_BattleTowerHallwayWalkTo5060Room
	waitmovement 0
	goto BattleTowerHallwayChooseBattleRoomScript_EnterBattleRoom

BattleTowerHallwayChooseBattleRoomScript_L70L80::
	applymovement 1, BattleTowerHallway_MovementData_BattleTowerHallwayWalkTo7080Room
	waitmovement 0
	goto BattleTowerHallwayChooseBattleRoomScript_EnterBattleRoom

BattleTowerHallwayChooseBattleRoomScript_L90L100::
	applymovement 1, BattleTowerHallway_MovementData_BattleTowerHallwayWalkTo90100Room
	waitmovement 0
	goto BattleTowerHallwayChooseBattleRoomScript_EnterBattleRoom

BattleTowerHallway_MovementData_BattleTowerHallwayWalkTo1020Room:
	walk_right
	walk_right
	walk_right
	walk_right
	face_left
	step_end

BattleTowerHallwayChooseBattleRoomScript_EnterBattleRoom::
	setvar VAR_0x8004, OBJ_EVENT_ID_PLAYER
	setvar VAR_0x8005, 1
	special Crystal_FaceObject
	message BattleTowerHallway_Text_PleaseStepThisWay
	waitmessage
	waitbuttonpress
	closemessage
	special Crystal_StopFollow
	applymovement OBJ_EVENT_ID_PLAYER, BattleTowerHallway_MovementData_BattleTowerHallwayPlayerEntersBattleRoom
	waitmovement 0
	call Crystal_EventScript_WarpCheck
	releaseall
	end

BattleTowerHallway_MovementData_BattleTowerHallwayWalkTo3040Room:
	walk_right
	walk_right
	walk_right
	walk_right
	face_left
	step_end

BattleTowerHallway_MovementData_BattleTowerHallwayWalkTo5060Room:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	face_left
	step_end

BattleTowerHallway_MovementData_BattleTowerHallwayWalkTo7080Room:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	face_left
	step_end

BattleTowerHallway_MovementData_BattleTowerHallwayWalkTo90100Room:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	face_left
	step_end


BattleTowerHallway_MovementData_BattleTowerHallwayPlayerEntersBattleRoom:
	walk_up
	step_end
