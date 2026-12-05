CeladonMansion2F_MapScripts::
	.byte 0


CeladonMansion2FComputer::
	msgbox CeladonMansion2FComputer_Text_0, MSGBOX_SIGN
	return


CeladonMansion2FMeetingRoomSign::
	msgbox CeladonMansion2FMeetingRoomSign_Text_0, MSGBOX_SIGN
	return


CeladonMansion2FBookshelf::
	lockall
	goto Crystal_Std_DifficultBookshelfScript

CeladonMansion2FComputer_Text_0:
	.string "{PLAYER} turned on\n"
	.string "the PC.\p"
	.string "…\p"
	.string "Someone was in the\n"
	.string "middle of compos-\l"
	.string "ing an e-mail.\p"
	.string "…I hope you'll\n"
	.string "come visit KANTO.\p"
	.string "I think you'll be\n"
	.string "surprised at how\p"
	.string "much things have\n"
	.string "changed here.\p"
	.string "You'll also see\n"
	.string "many POKéMON that\p"
	.string "aren't native to\n"
	.string "JOHTO.\p"
	.string "To the PRODUCER\p"
	.string "…$"

CeladonMansion2FMeetingRoomSign_Text_0:
	.string "GAME FREAK\n"
	.string "MEETING ROOM$"
