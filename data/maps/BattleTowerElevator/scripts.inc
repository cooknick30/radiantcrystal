BattleTowerElevator_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleTowerElevator_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

BattleTowerElevator_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_BATTLE_TOWER_ELEVATOR, SCENE_BATTLETOWERELEVATOR_ENTER, BattleTowerElevatorEnterScene
	.2byte 0


BattleTowerElevatorEnterScene::
	lockall
	setvar VAR_SCENE_BATTLE_TOWER_ELEVATOR, SCENE_BATTLETOWERELEVATOR_NOOP
	goto BattleTowerElevatorRideElevatorScript

BattleTowerElevatorRideElevatorScript::
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, OBJ_EVENT_ID_PLAYER
	special Crystal_StartFollow
	applymovement 1, BattleTowerElevator_MovementData_BattleTowerElevatorReceptionistWalksIn
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, BattleTowerElevator_MovementData_BattleTowerElevatorPlayerWalksIn
	waitmovement 0
	setvar VAR_RESULT, 10
	specialvar VAR_RESULT, Crystal_BattleTowerAction
	playse SE_ELEVATOR
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 15
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	waitse
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, OBJ_EVENT_ID_PLAYER
	special Crystal_StartFollow
	applymovement 1, BattleTowerElevator_MovementData_BattleTowerElevatorExitElevator
	waitmovement 0
	special Crystal_StopFollow
	playse SE_EXIT
	removeobject 1
	applymovement OBJ_EVENT_ID_PLAYER, BattleTowerElevator_MovementData_BattleTowerElevatorPlayerExitsElevator
	waitmovement 0
	call Crystal_EventScript_WarpCheck
	releaseall
	end

BattleTowerElevator_MovementData_BattleTowerElevatorReceptionistWalksIn:
	walk_up
	walk_right
	face_down
	step_end

BattleTowerElevator_MovementData_BattleTowerElevatorPlayerWalksIn:
	face_down
	step_end

BattleTowerElevator_MovementData_BattleTowerElevatorExitElevator:
	walk_down
	walk_down
	step_end

BattleTowerElevator_MovementData_BattleTowerElevatorPlayerExitsElevator:
	walk_down
	step_end
