Route16FuchsiaSpeechHouse_MapScripts::
	.byte 0


Route16FuchsiaSpeechHouseSuperNerdScript::
	msgbox Route16FuchsiaSpeechHouseSuperNerdScript_Text_0, MSGBOX_NPC
	return


Route16FuchsiaSpeechHouseBookshelf::
	lockall
	goto Crystal_Std_PictureBookshelfScript

Route16FuchsiaSpeechHouseSuperNerdScript_Text_0:
	.string "If you cruise down\n"
	.string "CYCLING ROAD, you\p"
	.string "will end up in\n"
	.string "FUCHSIA CITY.$"
