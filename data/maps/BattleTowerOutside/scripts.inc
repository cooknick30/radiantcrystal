BattleTowerOutside_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, BattleTowerOutsideNoopCallback_Callback
	map_script MAP_SCRIPT_ON_TRANSITION, BattleTowerOutsideShowCiviliansCallback_Callback
	.byte 0


BattleTowerOutsideYoungsterScript::
	msgbox BattleTowerOutsideYoungsterScript_Text_0, MSGBOX_NPC
	return


BattleTowerOutsideBeautyScript::
	msgbox BattleTowerOutsideBeautyScript_Text_0, MSGBOX_NPC
	return


BattleTowerOutsideSailorScript::
	msgbox BattleTowerOutsideSailorScript_Text_0, MSGBOX_NPC
	return


BattleTowerOutsideSign::
	msgbox BattleTowerOutsideSign_Text_0, MSGBOX_SIGN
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

BattleTowerOutside_ObjectEventText:
	.string "Object event$"

BattleTowerOutsideYoungsterScript_Text_0:
	.string "Wow, the BATTLE\n"
	.string "TOWER is huge!\p"
	.string "There must be many\n"
	.string "kinds of POKéMON\l"
	.string "in there!$"

BattleTowerOutsideBeautyScript_Text_0:
	.string "You can use only\n"
	.string "three POKéMON.\p"
	.string "It's so hard to\n"
	.string "decide which three\p"
	.string "should go into\n"
	.string "battle…$"

BattleTowerOutsideSailorScript_Text_0:
	.string "Hehehe, I snuck\n"
	.string "out from work.\p"
	.string "I can't bail out\n"
	.string "until I've won!\p"
	.string "I have to win it\n"
	.string "all. That I must!$"

BattleTowerOutsideSign_Text_0:
	.string "BATTLE TOWER\p"
	.string "Take the Ultimate\n"
	.string "Trainer Challenge!$"
