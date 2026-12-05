CianwoodLugiaSpeechHouse_MapScripts::
	.byte 0


CianwoodLugiaSpeechHouseTeacherScript::
	msgbox CianwoodLugiaSpeechHouseTeacherScript_Text_0, MSGBOX_NPC
	return


CianwoodLugiaSpeechHouseLassScript::
	msgbox CianwoodLugiaSpeechHouseLassScript_Text_0, MSGBOX_NPC
	return


CianwoodLugiaSpeechHouseTwinScript::
	msgbox CianwoodLugiaSpeechHouseTwinScript_Text_0, MSGBOX_NPC
	return


CianwoodLugiaSpeechHouseBookshelf::
	lockall
	goto Crystal_Std_PictureBookshelfScript

CianwoodLugiaSpeechHouseTeacherScript_Text_0:
	.string "You came from\n"
	.string "OLIVINE?\p"
	.string "Do you remember\n"
	.string "the four islands\l"
	.string "along the way?\p"
	.string "I heard that a \n"
	.string "mythical sea crea-\l"
	.string "ture is hiding in\l"
	.string "them.$"

CianwoodLugiaSpeechHouseLassScript_Text_0:
	.string "I heard that you\n"
	.string "can only see it if\p"
	.string "you have a SILVER\n"
	.string "WING.\p"
	.string "It must have the\n"
	.string "same scent as the\l"
	.string "creature.$"

CianwoodLugiaSpeechHouseTwinScript_Text_0:
	.string "I've heard that\n"
	.string "the whirlpools\p"
	.string "around the islands\n"
	.string "are caused by the\l"
	.string "sea creature.\p"
	.string "You might need a\n"
	.string "special move to\l"
	.string "get past them.$"
