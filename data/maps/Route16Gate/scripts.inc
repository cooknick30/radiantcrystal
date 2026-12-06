Route16Gate_MapScripts::
	.byte 0


Route16GateOfficerScript::
	msgbox Route16Gate_Text_Route16GateOfficerText, MSGBOX_NPC
	return


Route16GateBicycleCheck::
	lockall
	checkitem ITEM_BICYCLE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route16GateBicycleCheck_NoBicycle
	releaseall
	end

Route16GateBicycleCheck_NoBicycle::
	applymovement 1, Crystal_Movement_EmoteShock
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	message Route16GateCannotPassText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Route16GateCannotPassMovement
	waitmovement 0
	releaseall
	end


Route16GateCannotPassMovement:
	walk_right
	face_left
	step_end
