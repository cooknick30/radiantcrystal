Route17Route18Gate_MapScripts::
	.byte 0


Route17Route18GateOfficerScript::
	msgbox Route17Route18GateOfficerScript_Text_0, MSGBOX_NPC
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

Route17Route18GateCannotPassText:
	.string "Hang on! Don't you\n"
	.string "have a BICYCLE?\p"
	.string "The CYCLING ROAD\n"
	.string "is beyond here.\p"
	.string "You have to have a\n"
	.string "BICYCLE to go on.$"

Route17Route18GateCannotPassMovement:
	walk_right
	face_left
	step_end

Route17Route18GateOfficerScript_Text_0:
	.string "CYCLING ROAD\n"
	.string "Uphill Starts Here$"
