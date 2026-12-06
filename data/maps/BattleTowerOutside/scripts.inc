BattleTowerOutside_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, BattleTowerOutsideNoopCallback_Callback
	map_script MAP_SCRIPT_ON_TRANSITION, BattleTowerOutsideShowCiviliansCallback_Callback
	.byte 0


BattleTowerOutsideYoungsterScript::
	msgbox BattleTowerOutside_Text_BattleTowerOutsideYoungsterText, MSGBOX_NPC
	return


BattleTowerOutsideBeautyScript::
	msgbox BattleTowerOutside_Text_BattleTowerOutsideBeautyText, MSGBOX_NPC
	return


BattleTowerOutsideSailorScript::
	msgbox BattleTowerOutside_Text_BattleTowerOutsideSailorText, MSGBOX_NPC
	return


BattleTowerOutsideSign::
	msgbox BattleTowerOutside_Text_BattleTowerOutsideSignText, MSGBOX_SIGN
	return


BattleTowerOutsideNoopCallback_Callback::
	end

BattleTowerOutsideShowCiviliansCallback_Callback::
	clearflag FLAG_BATTLE_TOWER_OPEN_CIVILIANS
	end

BattleTowerOutside_ObjectEvent::
	lock
	faceplayer
	message BattleTowerOutside_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
