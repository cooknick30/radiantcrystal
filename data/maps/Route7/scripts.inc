Route7_MapScripts::
	.byte 0


Route7UndergroundPathSign::
	msgbox Route7UndergroundPathSign_Text_0, MSGBOX_SIGN
	return


Route7LockedDoor::
	msgbox Route7LockedDoor_Text_0, MSGBOX_SIGN
	return


Route7UndergroundPathSign_Text_0:
	.string "What's this flyer?\p"
	.string "… Uncouth trainers\n"
	.string "have been holding\p"
	.string "battles in the\n"
	.string "UNDERGROUND PATH.\p"
	.string "Because of rising\n"
	.string "complaints by lo-\l"
	.string "cal residents, the\l"
	.string "UNDERGROUND PATH\l"
	.string "has been sealed\l"
	.string "indefinitely.\p"
	.string "CELADON POLICE$"

Route7LockedDoor_Text_0:
	.string "It's locked…$"
