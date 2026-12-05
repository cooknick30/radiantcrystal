LavenderSpeechHouse_MapScripts::
	.byte 0


LavenderSpeechHousePokefanFScript::
	msgbox LavenderSpeechHousePokefanFScript_Text_0, MSGBOX_NPC
	return


LavenderSpeechHouseBookshelf::
	lockall
	goto Crystal_Std_PictureBookshelfScript

LavenderSpeechHousePokefanFScript_Text_0:
	.string "LAVENDER is a\n"
	.string "tiny, quiet town\p"
	.string "at the foot of the\n"
	.string "mountains.\p"
	.string "It's gotten a bit\n"
	.string "busier since the\p"
	.string "RADIO TOWER was\n"
	.string "built.$"
