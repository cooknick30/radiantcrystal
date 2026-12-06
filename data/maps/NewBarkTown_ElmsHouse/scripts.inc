NewBarkTown_ElmsHouse_MapScripts::
	.byte 0


ElmsWife::
	msgbox ElmsHouse_Text_ElmsWifeText, MSGBOX_NPC
	return


ElmsSon::
	msgbox ElmsHouse_Text_ElmsSonText, MSGBOX_NPC
	return


ElmsHousePC::
	msgbox ElmsHouse_Text_ElmsHousePCText, MSGBOX_SIGN
	return


ElmsHouseBookshelf::
	lockall
	goto Crystal_Std_DifficultBookshelfScript
