Route16FuchsiaSpeechHouse_MapScripts::
	.byte 0


Route16FuchsiaSpeechHouseSuperNerdScript::
	msgbox Route16FuchsiaSpeechHouse_Text_Route16FuchsiaSpeechHouseSuperNerdText, MSGBOX_NPC
	return


Route16FuchsiaSpeechHouseBookshelf::
	lockall
	goto Crystal_Std_PictureBookshelfScript
