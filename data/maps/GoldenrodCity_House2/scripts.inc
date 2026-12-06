GoldenrodCity_House2_MapScripts::
	.byte 0


GoldenrodPPSpeechHouseFisherScript::
	msgbox GoldenrodPPSpeechHouse_Text_GoldenrodPPSpeechHouseFisherText, MSGBOX_NPC
	return


GoldenrodPPSpeechHouseLassScript::
	msgbox GoldenrodPPSpeechHouse_Text_GoldenrodPPSpeechHouseLassText, MSGBOX_NPC
	return


GoldenrodPPSpeechHouseBookshelf1::
	lockall
	goto Crystal_Std_MagazineBookshelfScript

GoldenrodPPSpeechHouseBookshelf2::
	lockall
	goto Crystal_Std_DifficultBookshelfScript

GoldenrodPPSpeechHouseRadio::
	lockall
	goto Crystal_Std_Radio2Script
