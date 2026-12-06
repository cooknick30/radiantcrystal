VictoryRoadGate_MapScripts::
	.byte 0


VictoryRoadGateLeftBlackBeltScript::
	msgbox VictoryRoadGate_Text_VictoryRoadGateLeftBlackBeltText, MSGBOX_NPC
	return


VictoryRoadGateRightBlackBeltScript::
	msgbox VictoryRoadGate_Text_VictoryRoadGateRightBlackBeltText, MSGBOX_NPC
	return


VictoryRoadGateOfficerScript::
	lock
	faceplayer
	goto VictoryRoadGate__VictoryRoadGateBadgeCheckScript

VictoryRoadGate__VictoryRoadGateBadgeCheckScript::
	message VictoryRoadGateOfficerText
	waitmessage
	waitbuttonpress
	specialvar VAR_RESULT, Crystal_CountBadges
	compare VAR_RESULT, 7
	goto_if_gt VictoryRoadGate__VictoryRoadGateBadgeCheckScript_AllEightBadges
	message VictoryRoadGateNotEnoughBadgesText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, VictoryRoadGateStepDownMovement
	waitmovement 0
	releaseall
	end


VictoryRoadGate__VictoryRoadGateBadgeCheckScript_AllEightBadges::
	message VictoryRoadGateEightBadgesText
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_SCENE_VICTORY_ROAD_GATE, SCENE_VICTORYROADGATE_NOOP
	releaseall
	end


VictoryRoadGateStepDownMovement:
	walk_down
	step_end


VictoryRoadGateBadgeCheckScript::
	lockall
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	goto VictoryRoadGate__VictoryRoadGateBadgeCheckScript
