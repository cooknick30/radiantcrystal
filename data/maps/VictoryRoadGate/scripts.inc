VictoryRoadGate_MapScripts::
	.byte 0


VictoryRoadGateLeftBlackBeltScript::
	msgbox VictoryRoadGateLeftBlackBeltScript_Text_0, MSGBOX_NPC
	return


VictoryRoadGateRightBlackBeltScript::
	msgbox VictoryRoadGateRightBlackBeltScript_Text_0, MSGBOX_NPC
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

VictoryRoadGateOfficerText:
	.string "Only trainers who\n"
	.string "have proven them-\l"
	.string "selves may pass.$"

VictoryRoadGate__VictoryRoadGateBadgeCheckScript_AllEightBadges::
	message VictoryRoadGateEightBadgesText
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_SCENE_VICTORY_ROAD_GATE, SCENE_VICTORYROADGATE_NOOP
	releaseall
	end

VictoryRoadGateNotEnoughBadgesText:
	.string "You don't have all\n"
	.string "the GYM BADGES of\l"
	.string "JOHTO.\p"
	.string "I'm sorry, but I\n"
	.string "can't let you go\l"
	.string "through.$"

VictoryRoadGateStepDownMovement:
	walk_down
	step_end

VictoryRoadGateEightBadgesText:
	.string "Oh! The eight\n"
	.string "BADGES of JOHTO!\p"
	.string "Please, go right\n"
	.string "on through!$"

VictoryRoadGateBadgeCheckScript::
	lockall
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	goto VictoryRoadGate__VictoryRoadGateBadgeCheckScript

VictoryRoadGateLeftBlackBeltScript_Text_0:
	.string "This way leads to\n"
	.string "MT.SILVER.\p"
	.string "You'll see scary-\n"
	.string "strong POKéMON out\l"
	.string "there.$"

VictoryRoadGateRightBlackBeltScript_Text_0:
	.string "Off to the POKéMON\n"
	.string "LEAGUE, are you?\p"
	.string "The ELITE FOUR are\n"
	.string "so strong it's\p"
	.string "scary, and they're\n"
	.string "ready for you!$"
