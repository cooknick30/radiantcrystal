CeladonMansion2F_MapScripts::
	.byte 0


CeladonMansion2FComputer::
	msgbox CeladonMansion2F_Text_CeladonMansion2FComputerText, MSGBOX_SIGN
	return


CeladonMansion2FMeetingRoomSign::
	msgbox CeladonMansion2F_Text_CeladonMansion2FMeetingRoomSignText, MSGBOX_SIGN
	return


CeladonMansion2FBookshelf::
	lockall
	goto Crystal_Std_DifficultBookshelfScript
