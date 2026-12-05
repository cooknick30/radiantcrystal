Route40BattleTowerGate_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route40BattleTowerGate_RouteBattleTowerGateShowSailorCallback_Callback
	.byte 0


Route40BattleTowerGateRockerScript::
	msgbox Route40BattleTowerGateRockerScript_Text_0, MSGBOX_NPC
	return


Route40BattleTowerGateTwinScript::
	msgbox Route40BattleTowerGateTwinScript_Text_0, MSGBOX_NPC
	return


Route40BattleTowerGate_RouteBattleTowerGateShowSailorCallback_Callback::
	clearflag FLAG_BATTLE_TOWER_OPEN_CIVILIANS
	end

Route40BattleTowerGateRockerScript_Text_0:
	.string "Are you going to\n"
	.string "the BATTLE TOWER?\p"
	.string "This is a secret,\n"
	.string "but if you win a\p"
	.string "whole lot, you can\n"
	.string "win special gifts.$"

Route40BattleTowerGateTwinScript_Text_0:
	.string "The levels of the\n"
	.string "POKéMON I want to\p"
	.string "use are all\n"
	.string "different.\p"
	.string "I have to go train\n"
	.string "them now!$"
