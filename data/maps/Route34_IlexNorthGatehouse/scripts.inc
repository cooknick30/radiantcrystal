Route34_IlexNorthGatehouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route34IlexForestGate_Route34IsForestRestlessCallback_Callback
	.byte 0


Route34IlexForestGateLassScript::
	msgbox Route34IlexForestGateLassScript_Text_0, MSGBOX_NPC
	return


Route34IlexForestGate_Route34IsForestRestlessCallback_Callback::
	goto_if_unset FLAG_FOREST_IS_RESTLESS, Route34IlexForestGate_Route34IsForestRestlessCallback_Normal_Callback
	setflag FLAG_ROUTE_34_ILEX_FOREST_GATE_TEACHER_BEHIND_COUNTER
	clearflag FLAG_ROUTE_34_ILEX_FOREST_GATE_TEACHER_IN_WALKWAY
	end

Route34IlexForestGate_Route34IsForestRestlessCallback_Normal_Callback::
	setflag FLAG_ROUTE_34_ILEX_FOREST_GATE_TEACHER_IN_WALKWAY
	clearflag FLAG_ROUTE_34_ILEX_FOREST_GATE_TEACHER_BEHIND_COUNTER
	end

Route34IlexForestGateTeacherScript::
	lock
	faceplayer
	goto_if_set FLAG_FOREST_IS_RESTLESS, Route34IlexForestGateTeacherScript_ForestIsRestless
	goto_if_set FLAG_GOT_TM12_SWEET_SCENT, Route34IlexForestGateTeacherScript_GotSweetScent
	message Route34IlexForestGateTeacherText
	waitmessage
	waitbuttonpress
	giveitem ITEM_TM12_SWEET_SCENT, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route34IlexForestGateTeacherScript_NoRoom
	setflag FLAG_GOT_TM12_SWEET_SCENT
	goto Route34IlexForestGateTeacherScript_GotSweetScent

Route34IlexForestGateTeacherScript_ForestIsRestless::
	message Route34IlexForestGateTeacher_ForestIsRestless
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route34IlexForestGateTeacherScript_GotSweetScent::
	message Route34IlexForestGateTeacher_GotSweetScent
	waitmessage
	waitbuttonpress
	goto Route34IlexForestGateTeacherScript_NoRoom

Route34IlexForestGateTeacherText:
	.string "Oh, honey. You're\n"
	.string "making a POKéDEX?\p"
	.string "It must be hard if\n"
	.string "POKéMON won't\p"
	.string "appear. Try using\n"
	.string "this TM.$"

Route34IlexForestGateTeacherScript_NoRoom::
	closemessage
	releaseall
	end

Route34IlexForestGateTeacher_ForestIsRestless:
	.string "Something's wrong\n"
	.string "in ILEX FOREST…\p"
	.string "You should stay\n"
	.string "away right now.$"

Route34IlexForestGateTeacher_GotSweetScent:
	.string "It's SWEET SCENT.\p"
	.string "Use it wherever\n"
	.string "POKéMON appear.\p"
	.string "POKéMON will be\n"
	.string "enticed by it.$"

Route34IlexForestGateButterfreeScript::
	lock
	message Route34IlexForestGateButterfreeText
	waitmessage
	playmoncry SPECIES_BUTTERFREE, 0
	waitbuttonpress
	closemessage
	releaseall
	end

Route34IlexForestGateButterfreeText:
	.string "BUTTERFREE: Freeh!$"

Route34IlexForestGateCelebiEvent::
	lockall
	goto_if_unset FLAG_FOREST_IS_RESTLESS, Route34IlexForestGateCelebiEvent_skip
	applymovement 4, Crystal_Movement_EmoteShock
	waitmovement 0
	turnobject 4, DIR_WEST
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	@ TODO: follow PLAYER, ROUTE34ILEXFORESTGATE_TEACHER2 (no follow in this engine yet)
	applymovement OBJ_EVENT_ID_PLAYER, Route34IlexForestGateTeacherBlocksPlayerMovement
	waitmovement 0
	@ TODO: stopfollow (no follow in this engine yet)
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	message Route34IlexForestGateTeacher_ForestIsRestless
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 4, Route34IlexForestGateTeacherReturnsMovement
	waitmovement 0
	goto Route34IlexForestGateCelebiEvent_skip

Route34IlexForestGateCelebiEvent_skip::
	releaseall
	end

Route34IlexForestGateTeacherBlocksPlayerMovement:
	walk_up
	walk_up
	step_end

Route34IlexForestGateTeacherReturnsMovement:
	walk_down
	walk_right
	step_end

Route34IlexForestGateLassScript_Text_0:
	.string "Did you see the\n"
	.string "shrine honoring\l"
	.string "the protector?\p"
	.string "It watches over\n"
	.string "the FOREST from\l"
	.string "across time.\p"
	.string "I think that it\n"
	.string "must be a grass-\l"
	.string "type POKéMON.$"
