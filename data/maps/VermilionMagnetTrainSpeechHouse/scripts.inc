VermilionMagnetTrainSpeechHouse_MapScripts::
	.byte 0


VermilionMagnetTrainSpeechHousePokefanFScript::
	msgbox VermilionMagnetTrainSpeechHousePokefanFScript_Text_0, MSGBOX_NPC
	return


VermilionMagnetTrainSpeechHouseYoungsterScript::
	msgbox VermilionMagnetTrainSpeechHouseYoungsterScript_Text_0, MSGBOX_NPC
	return


VermilionMagnetTrainSpeechHouseBookshelf::
	lockall
	goto Crystal_Std_PictureBookshelfScript

VermilionMagnetTrainSpeechHousePokefanFScript_Text_0:
	.string "Do you know about\n"
	.string "the MAGNET TRAIN?\p"
	.string "It's a railway\n"
	.string "that goes to GOL-\l"
	.string "DENROD in JOHTO.$"

VermilionMagnetTrainSpeechHouseYoungsterScript_Text_0:
	.string "I want to go to\n"
	.string "SAFFRON to see\l"
	.string "the MAGNET TRAIN.$"
