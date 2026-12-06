GoldenrodCity_DeptStore_Elevator_MapScripts::
	.byte 0


GoldenrodDeptStoreElevatorData::
	specialvar VAR_RESULT, Crystal_GetElevatorOrigin
	setvar VAR_0x8006, ELEVATOR_FLOORNUM_B1F
	setvar VAR_0x8007, 0
	compare VAR_RESULT, MAP_GOLDENROD_CITY_DEPT_STORE_B1F
	goto_if_eq GoldenrodDeptStoreElevatorData_Ask
	setvar VAR_0x8006, ELEVATOR_FLOORNUM_1F
	setvar VAR_0x8007, 1
	compare VAR_RESULT, MAP_GOLDENROD_CITY_DEPT_STORE_1F
	goto_if_eq GoldenrodDeptStoreElevatorData_Ask
	setvar VAR_0x8006, ELEVATOR_FLOORNUM_2F
	setvar VAR_0x8007, 2
	compare VAR_RESULT, MAP_GOLDENROD_CITY_DEPT_STORE_2F
	goto_if_eq GoldenrodDeptStoreElevatorData_Ask
	setvar VAR_0x8006, ELEVATOR_FLOORNUM_3F
	setvar VAR_0x8007, 3
	compare VAR_RESULT, MAP_GOLDENROD_CITY_DEPT_STORE_3F
	goto_if_eq GoldenrodDeptStoreElevatorData_Ask
	setvar VAR_0x8006, ELEVATOR_FLOORNUM_4F
	setvar VAR_0x8007, 4
	compare VAR_RESULT, MAP_GOLDENROD_CITY_DEPT_STORE_4F
	goto_if_eq GoldenrodDeptStoreElevatorData_Ask
	setvar VAR_0x8006, ELEVATOR_FLOORNUM_5F
	setvar VAR_0x8007, 5
	compare VAR_RESULT, MAP_GOLDENROD_CITY_DEPT_STORE_5F
	goto_if_eq GoldenrodDeptStoreElevatorData_Ask
	setvar VAR_0x8006, ELEVATOR_FLOORNUM_6F
	setvar VAR_0x8007, 6
	compare VAR_RESULT, MAP_GOLDENROD_CITY_DEPT_STORE_6F
	goto_if_eq GoldenrodDeptStoreElevatorData_Ask
	setvar VAR_RESULT, FALSE
	return
GoldenrodDeptStoreElevatorData_Ask:
	special DrawElevatorCurrentFloorWindow
	message Crystal_Text_AskFloorElevator
	waitmessage
	multichoicedefault 0, 0, MULTI_CRYSTAL_GOLDENRODDEPTSTOREELEVATORDATA, 0, FALSE
	special CloseDeptStoreElevatorWindow
	compare VAR_RESULT, VAR_0x8007
	goto_if_eq GoldenrodDeptStoreElevatorData_Stay
	compare VAR_RESULT, 0
	goto_if_eq GoldenrodDeptStoreElevatorData_0
	compare VAR_RESULT, 1
	goto_if_eq GoldenrodDeptStoreElevatorData_1
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodDeptStoreElevatorData_2
	compare VAR_RESULT, 3
	goto_if_eq GoldenrodDeptStoreElevatorData_3
	compare VAR_RESULT, 4
	goto_if_eq GoldenrodDeptStoreElevatorData_4
	compare VAR_RESULT, 5
	goto_if_eq GoldenrodDeptStoreElevatorData_5
	compare VAR_RESULT, 6
	goto_if_eq GoldenrodDeptStoreElevatorData_6
GoldenrodDeptStoreElevatorData_Stay:
	setvar VAR_RESULT, FALSE
	return
GoldenrodDeptStoreElevatorData_0:
	setdynamicwarp MAP_GOLDENROD_CITY_DEPT_STORE_B1F, 1, 0, 0
	setvar VAR_RESULT, TRUE
	return
GoldenrodDeptStoreElevatorData_1:
	setdynamicwarp MAP_GOLDENROD_CITY_DEPT_STORE_1F, 3, 0, 0
	setvar VAR_RESULT, TRUE
	return
GoldenrodDeptStoreElevatorData_2:
	setdynamicwarp MAP_GOLDENROD_CITY_DEPT_STORE_2F, 2, 0, 0
	setvar VAR_RESULT, TRUE
	return
GoldenrodDeptStoreElevatorData_3:
	setdynamicwarp MAP_GOLDENROD_CITY_DEPT_STORE_3F, 2, 0, 0
	setvar VAR_RESULT, TRUE
	return
GoldenrodDeptStoreElevatorData_4:
	setdynamicwarp MAP_GOLDENROD_CITY_DEPT_STORE_4F, 2, 0, 0
	setvar VAR_RESULT, TRUE
	return
GoldenrodDeptStoreElevatorData_5:
	setdynamicwarp MAP_GOLDENROD_CITY_DEPT_STORE_5F, 2, 0, 0
	setvar VAR_RESULT, TRUE
	return
GoldenrodDeptStoreElevatorData_6:
	setdynamicwarp MAP_GOLDENROD_CITY_DEPT_STORE_6F, 1, 0, 0
	setvar VAR_RESULT, TRUE
	return

GoldenrodDeptStoreElevatorScript::
	lockall
	call GoldenrodDeptStoreElevatorData
	closemessage
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodDeptStoreElevatorScript_Done
	delay 10
	playse SE_ELEVATOR
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 15
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	waitse
	goto_if_set FLAG_GOLDENROD_UNDERGROUND_WAREHOUSE_BLOCKED_OFF, GoldenrodDeptStoreElevatorScript_Done
	goto_if_set FLAG_GOLDENROD_DEPT_STORE_B1F_LAYOUT_1, GoldenrodDeptStoreElevatorScript_BoxLayout1
	goto_if_set FLAG_GOLDENROD_DEPT_STORE_B1F_LAYOUT_2, GoldenrodDeptStoreElevatorScript_BoxLayout2
	goto_if_set FLAG_GOLDENROD_DEPT_STORE_B1F_LAYOUT_3, GoldenrodDeptStoreElevatorScript_BoxLayout3
	goto GoldenrodDeptStoreElevatorScript_BoxLayout3

GoldenrodDeptStoreElevatorScript_Done::
	releaseall
	end

GoldenrodDeptStoreElevatorScript_BoxLayout1::
	clearflag FLAG_GOLDENROD_DEPT_STORE_B1F_LAYOUT_1
	setflag FLAG_GOLDENROD_DEPT_STORE_B1F_LAYOUT_2
	clearflag FLAG_GOLDENROD_DEPT_STORE_B1F_LAYOUT_3
	releaseall
	end

GoldenrodDeptStoreElevatorScript_BoxLayout2::
	clearflag FLAG_GOLDENROD_DEPT_STORE_B1F_LAYOUT_1
	clearflag FLAG_GOLDENROD_DEPT_STORE_B1F_LAYOUT_2
	setflag FLAG_GOLDENROD_DEPT_STORE_B1F_LAYOUT_3
	releaseall
	end

GoldenrodDeptStoreElevatorScript_BoxLayout3::
	setflag FLAG_GOLDENROD_DEPT_STORE_B1F_LAYOUT_1
	clearflag FLAG_GOLDENROD_DEPT_STORE_B1F_LAYOUT_2
	clearflag FLAG_GOLDENROD_DEPT_STORE_B1F_LAYOUT_3
	releaseall
	end
