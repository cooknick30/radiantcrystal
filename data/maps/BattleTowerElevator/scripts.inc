BattleTowerElevator_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleTowerElevator_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

BattleTowerElevator_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_BATTLE_TOWER_ELEVATOR, SCENE_BATTLETOWERELEVATOR_ENTER, BattleTowerElevatorEnterScene
	.2byte 0


BattleTowerElevatorEnterScene::
	lockall
	goto BattleTowerElevatorRideElevatorScript

BattleTowerElevatorRideElevatorScript::
	@ TODO: follow BATTLETOWERELEVATOR_RECEPTIONIST, PLAYER (no follow in this engine yet)
	applymovement 1, BattleTowerElevator_MovementData_BattleTowerElevatorReceptionistWalksIn
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, BattleTowerElevator_MovementData_BattleTowerElevatorPlayerWalksIn
	waitmovement 0
	setvar VAR_RESULT, 10
	@ TODO: special BattleTowerAction
	playse SE_ELEVATOR
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 15
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	waitse
	@ TODO: follow BATTLETOWERELEVATOR_RECEPTIONIST, PLAYER (no follow in this engine yet)
	applymovement 1, BattleTowerElevator_MovementData_BattleTowerElevatorExitElevator
	waitmovement 0
	@ TODO: stopfollow (no follow in this engine yet)
	@ TODO: warpsound
	removeobject 1
	applymovement OBJ_EVENT_ID_PLAYER, BattleTowerElevator_MovementData_BattleTowerElevatorExitElevator
	waitmovement 0
	releaseall
	end

BattleTowerElevator_MovementData_BattleTowerElevatorReceptionistWalksIn::
	lock
	@ TODO: step RIGHT
	@ TODO: turn_head DOWN
	@ TODO: step_end
	releaseall
	end

BattleTowerElevator_MovementData_BattleTowerElevatorPlayerWalksIn:
	face_down
	step_end

BattleTowerElevator_MovementData_BattleTowerElevatorExitElevator:
	walk_down
	step_end
