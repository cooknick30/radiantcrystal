LavenderSpeechHouse_MapScripts::
	.byte 0


LavenderSpeechHousePokefanFScript::
	msgbox LavenderSpeechHouse_Text_LavenderSpeechHousePokefanFText, MSGBOX_NPC
	return


LavenderSpeechHouseBookshelf::
	lockall
	goto Crystal_Std_PictureBookshelfScript
