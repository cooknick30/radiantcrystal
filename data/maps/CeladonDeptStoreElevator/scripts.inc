CeladonDeptStoreElevator_MapScripts::
	.byte 0


CeladonDeptStoreElevatorScript::
	lockall
	@ TODO: elevator CeladonDeptStoreElevatorData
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
