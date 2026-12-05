EcruteakLugiaSpeechHouse_MapScripts::
	.byte 0


EcruteakLugiaSpeechHouseGrampsScript::
	msgbox EcruteakLugiaSpeechHouseGrampsScript_Text_0, MSGBOX_NPC
	return


EcruteakLugiaSpeechHouseYoungsterScript::
	msgbox EcruteakLugiaSpeechHouseYoungsterScript_Text_0, MSGBOX_NPC
	return


EcruteakLugiaSpeechHouse_LugiaSpeechHouseRadio::
	lockall
	goto Crystal_Std_Radio2Script

EcruteakLugiaSpeechHouseGrampsScript_Text_0:
	.string "This happened when\n"
	.string "I was young.\p"
	.string "The sky suddenly\n"
	.string "turned black. A\p"
	.string "giant flying POKé-\n"
	.string "MON was blocking\l"
	.string "out the sun.\p"
	.string "I wonder what that\n"
	.string "POKéMON was? \p"
	.string "It was like a bird\n"
	.string "and a dragon.$"

EcruteakLugiaSpeechHouseYoungsterScript_Text_0:
	.string "Is there really a\n"
	.string "POKéMON that big?\p"
	.string "If it exists, it\n"
	.string "must be powerful.$"
