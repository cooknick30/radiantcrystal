MahoganyRedGyaradosSpeechHouse_MapScripts::
	.byte 0


MahoganyRedGyaradosSpeechHouseBlackBeltScript::
	msgbox MahoganyRedGyaradosSpeechHouseBlackBeltScript_Text_0, MSGBOX_NPC
	return


MahoganyRedGyaradosSpeechHouseTeacherScript::
	lock
	faceplayer
	goto_if_set FLAG_ENGINE_ROCKETS_IN_RADIO_TOWER, MahoganyRedGyaradosSpeechHouseTeacherScript_RocketsInRadioTower
	message MahoganyRedGyaradosSpeechHouseTeacherText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

MahoganyRedGyaradosSpeechHouseTeacherScript_RocketsInRadioTower::
	message MahoganyRedGyaradosSpeechHouseTeacherText_RocketsInRadioTower
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

MahoganyRedGyaradosSpeechHouseTeacherText:
	.string "My favorite radio\n"
	.string "program? I'd say\l"
	.string "POKéMON MUSIC.$"

MahoganyRedGyaradosSpeechHouseTeacherText_RocketsInRadioTower:
	.string "I've been hearing\n"
	.string "laughter on the\p"
	.string "radio…\n"
	.string "It's creepy.$"

MahoganyRedGyaradosSpeechHouseBlackBeltScript_Text_0:
	.string "I heard that a red\n"
	.string "GYARADOS appeared\l"
	.string "at the LAKE.\p"
	.string "That's odd, since\n"
	.string "even ordinary\p"
	.string "GYARADOS are rare\n"
	.string "in that lake…$"
