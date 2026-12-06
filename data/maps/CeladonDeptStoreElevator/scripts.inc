CeladonDeptStoreElevator_MapScripts::
	.byte 0


CeladonDeptStoreElevatorData::
	specialvar VAR_RESULT, Crystal_GetElevatorOrigin
	setvar VAR_0x8006, ELEVATOR_FLOORNUM_1F
	setvar VAR_0x8007, 0
	compare VAR_RESULT, MAP_CELADON_DEPT_STORE_1F
	goto_if_eq CeladonDeptStoreElevatorData_Ask
	setvar VAR_0x8006, ELEVATOR_FLOORNUM_2F
	setvar VAR_0x8007, 1
	compare VAR_RESULT, MAP_CELADON_DEPT_STORE_2F
	goto_if_eq CeladonDeptStoreElevatorData_Ask
	setvar VAR_0x8006, ELEVATOR_FLOORNUM_3F
	setvar VAR_0x8007, 2
	compare VAR_RESULT, MAP_CELADON_DEPT_STORE_3F
	goto_if_eq CeladonDeptStoreElevatorData_Ask
	setvar VAR_0x8006, ELEVATOR_FLOORNUM_4F
	setvar VAR_0x8007, 3
	compare VAR_RESULT, MAP_CELADON_DEPT_STORE_4F
	goto_if_eq CeladonDeptStoreElevatorData_Ask
	setvar VAR_0x8006, ELEVATOR_FLOORNUM_5F
	setvar VAR_0x8007, 4
	compare VAR_RESULT, MAP_CELADON_DEPT_STORE_5F
	goto_if_eq CeladonDeptStoreElevatorData_Ask
	setvar VAR_0x8006, ELEVATOR_FLOORNUM_6F
	setvar VAR_0x8007, 5
	compare VAR_RESULT, MAP_CELADON_DEPT_STORE_6F
	goto_if_eq CeladonDeptStoreElevatorData_Ask
	setvar VAR_RESULT, FALSE
	return
CeladonDeptStoreElevatorData_Ask:
	special DrawElevatorCurrentFloorWindow
	message Crystal_Text_AskFloorElevator
	waitmessage
	multichoicedefault 0, 0, MULTI_CRYSTAL_CELADONDEPTSTOREELEVATORDATA, 0, FALSE
	special CloseDeptStoreElevatorWindow
	compare VAR_RESULT, VAR_0x8007
	goto_if_eq CeladonDeptStoreElevatorData_Stay
	compare VAR_RESULT, 0
	goto_if_eq CeladonDeptStoreElevatorData_0
	compare VAR_RESULT, 1
	goto_if_eq CeladonDeptStoreElevatorData_1
	compare VAR_RESULT, 2
	goto_if_eq CeladonDeptStoreElevatorData_2
	compare VAR_RESULT, 3
	goto_if_eq CeladonDeptStoreElevatorData_3
	compare VAR_RESULT, 4
	goto_if_eq CeladonDeptStoreElevatorData_4
	compare VAR_RESULT, 5
	goto_if_eq CeladonDeptStoreElevatorData_5
CeladonDeptStoreElevatorData_Stay:
	setvar VAR_RESULT, FALSE
	return
CeladonDeptStoreElevatorData_0:
	setdynamicwarp MAP_CELADON_DEPT_STORE_1F, 3, 0, 0
	setvar VAR_RESULT, TRUE
	return
CeladonDeptStoreElevatorData_1:
	setdynamicwarp MAP_CELADON_DEPT_STORE_2F, 2, 0, 0
	setvar VAR_RESULT, TRUE
	return
CeladonDeptStoreElevatorData_2:
	setdynamicwarp MAP_CELADON_DEPT_STORE_3F, 2, 0, 0
	setvar VAR_RESULT, TRUE
	return
CeladonDeptStoreElevatorData_3:
	setdynamicwarp MAP_CELADON_DEPT_STORE_4F, 2, 0, 0
	setvar VAR_RESULT, TRUE
	return
CeladonDeptStoreElevatorData_4:
	setdynamicwarp MAP_CELADON_DEPT_STORE_5F, 2, 0, 0
	setvar VAR_RESULT, TRUE
	return
CeladonDeptStoreElevatorData_5:
	setdynamicwarp MAP_CELADON_DEPT_STORE_6F, 1, 0, 0
	setvar VAR_RESULT, TRUE
	return

CeladonDeptStoreElevatorScript::
	lockall
	call CeladonDeptStoreElevatorData
	closemessage
	compare VAR_RESULT, FALSE
	goto_if_eq CeladonDeptStoreElevatorScript_Done
	delay 10
	playse SE_ELEVATOR
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 15
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	waitse
	goto CeladonDeptStoreElevatorScript_Done

CeladonDeptStoreElevatorScript_Done::
	releaseall
	end
