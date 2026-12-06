PewterSnoozeSpeechHouse_MapScripts::
	.byte 0


PewterSnoozeSpeechHouseGrampsScript::
	msgbox PewterSnoozeSpeechHouse_Text_PewterSnoozeSpeechHouseGrampsText, MSGBOX_NPC
	return


PewterSnoozeSpeechHouseBookshelf::
	lockall
	goto Crystal_Std_PictureBookshelfScript
