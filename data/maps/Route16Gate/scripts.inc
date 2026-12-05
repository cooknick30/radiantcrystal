Route16Gate_MapScripts::
	.byte 0


Route16GateOfficerScript::
	msgbox Route16GateOfficerScript_Text_0, MSGBOX_NPC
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

Route16GateCannotPassText:
	.string "Hey! Whoa! Stop!\p"
	.string "You can't go out\n"
	.string "on the CYCLING\p"
	.string "ROAD without a\n"
	.string "BICYCLE.$"

Route16GateCannotPassMovement:
	walk_right
	face_left
	step_end

Route16GateOfficerScript_Text_0:
	.string "CYCLING ROAD\n"
	.string "starts here.\p"
	.string "It's all downhill,\n"
	.string "so it's totally\l"
	.string "exhilarating.\p"
	.string "It's a great sort\n"
	.string "of feeling that\p"
	.string "you can't get from\n"
	.string "a ship or train.$"
