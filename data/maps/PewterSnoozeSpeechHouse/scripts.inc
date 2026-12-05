PewterSnoozeSpeechHouse_MapScripts::
	.byte 0


PewterSnoozeSpeechHouseGrampsScript::
	msgbox PewterSnoozeSpeechHouseGrampsScript_Text_0, MSGBOX_NPC
	return


PewterSnoozeSpeechHouseBookshelf::
	lockall
	goto Crystal_Std_PictureBookshelfScript

PewterSnoozeSpeechHouseGrampsScript_Text_0:
	.string "I like snoozing\n"
	.string "with the radio on…\l"
	.string "…Zzzz…$"
