Route17Route18Gate_MapScripts::
	.byte 0


Route17Route18GateOfficerScript::
	msgbox Route17Route18Gate_Text_Route17Route18GateOfficerText, MSGBOX_NPC
	return


Route17Route18GateBicycleCheck::
	lockall
	checkitem ITEM_BICYCLE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route17Route18GateBicycleCheck_NoBicycle
	releaseall
	end

Route17Route18GateBicycleCheck_NoBicycle::
	applymovement 1, Crystal_Movement_EmoteShock
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	message Route17Route18GateCannotPassText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Route17Route18GateCannotPassMovement
	waitmovement 0
	releaseall
	end


Route17Route18GateCannotPassMovement:
	walk_right
	face_left
	step_end
