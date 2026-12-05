GoldenrodCity_PokecomCenterAdminRoom_MapScripts::
	.byte 0


PokecomCenterAdminOfficeMobileScientist1Script::
	msgbox PokecomCenterAdminOfficeMobileScientist1Script_Text_0, MSGBOX_NPC
	return


PokecomCenterAdminOfficeMobileScientist2Script::
	msgbox PokecomCenterAdminOfficeMobileScientist2Script_Text_0, MSGBOX_NPC
	return


PokecomCenterAdminOfficeMobileScientist3Script::
	msgbox PokecomCenterAdminOfficeMobileScientist3Script_Text_0, MSGBOX_NPC
	return


PokecomCenterAdminOfficeMobileComputer3::
	msgbox PokecomCenterAdminOfficeMobileComputer3_Text_0, MSGBOX_SIGN
	return


PokecomCenterAdminOfficeMobileComputer1::
	lockall
	message PokecomCenterAdminOfficeMobileComputer1Text
	waitmessage
	waitbuttonpress
	goto PokecomCenterAdminOfficeMobileComputer1_loop

PokecomCenterAdminOfficeMobileComputer1Text:
	.string "It's a notice\n"
	.string "about where MOBILE\p"
	.string "ADAPTERS are to be\n"
	.string "used…$"

PokecomCenterAdminOfficeMobileComputer1_loop::
	special DrawWholeMapView
	@ TODO: loadmenu .Computer1MenuHeader
	@ TODO: verticalmenu
	@ TODO: closewindow
	compare VAR_RESULT, 1
	goto_if_eq PokecomCenterAdminOfficeMobileComputer1_PokeComClub
	compare VAR_RESULT, 2
	goto_if_eq PokecomCenterAdminOfficeMobileComputer1_MobileCenter
	goto PokecomCenterAdminOfficeMobileComputer1_Quit

PokecomCenterAdminOfficeMobileComputer1_PokeComClub::
	message PokecomCenterAdminOfficeMobileComputer1Text_PokeComClub
	waitmessage
	waitbuttonpress
	goto PokecomCenterAdminOfficeMobileComputer1_loop

PokecomCenterAdminOfficeMobileComputer1_MobileCenter::
	message PokecomCenterAdminOfficeMobileComputer1Text_MobileCenter
	waitmessage
	waitbuttonpress
	goto PokecomCenterAdminOfficeMobileComputer1_loop

PokecomCenterAdminOfficeMobileComputer1_Quit::
	closemessage
	releaseall
	end

PokecomCenterAdminOfficeMobileComputer1Text_PokeComClub:
	.string "There's a POKéCOM\n"
	.string "CLUB upstairs in\p"
	.string "any POKéMON\n"
	.string "CENTER.\p"
	.string "There, you can\n"
	.string "battle or trade\p"
	.string "with a friend far\n"
	.string "away by using a\l"
	.string "MOBILE ADAPTER.\p"
	.string "To link up, your\n"
	.string "friend must have\p"
	.string "the same kind of\n"
	.string "MOBILE ADAPTER as\l"
	.string "you.$"

PokecomCenterAdminOfficeMobileComputer1Text_MobileCenter:
	.string "To use the TRADE\n"
	.string "CORNER or read the\p"
	.string "POKéMON NEWS, you\n"
	.string "need to phone the\l"
	.string "MOBILE CENTER.\p"
	.string "You must register\n"
	.string "at the MOBILE\p"
	.string "CENTER before\n"
	.string "connecting there.$"

PokecomCenterAdminOfficeMobileComputer2::
	lockall
	message PokecomCenterAdminOfficeMobileComputer2Text
	waitmessage
	waitbuttonpress
	goto PokecomCenterAdminOfficeMobileComputer2_loop

PokecomCenterAdminOfficeMobileComputer2Text:
	.string "It's a notice\n"
	.string "about using the\l"
	.string "phone…$"

PokecomCenterAdminOfficeMobileComputer2_loop::
	special DrawWholeMapView
	@ TODO: loadmenu .Computer2MenuHeader
	@ TODO: verticalmenu
	@ TODO: closewindow
	compare VAR_RESULT, 1
	goto_if_eq PokecomCenterAdminOfficeMobileComputer2_UsePhone
	compare VAR_RESULT, 2
	goto_if_eq PokecomCenterAdminOfficeMobileComputer2_DontUsePhone
	goto PokecomCenterAdminOfficeMobileComputer2_Quit

PokecomCenterAdminOfficeMobileComputer2_UsePhone::
	message PokecomCenterAdminOfficeMobileComputer2Text_UsePhone
	waitmessage
	waitbuttonpress
	goto PokecomCenterAdminOfficeMobileComputer2_loop

PokecomCenterAdminOfficeMobileComputer2_DontUsePhone::
	message PokecomCenterAdminOfficeMobileComputer2Text_DontUsePhone
	waitmessage
	waitbuttonpress
	goto PokecomCenterAdminOfficeMobileComputer2_loop

PokecomCenterAdminOfficeMobileComputer2_Quit::
	closemessage
	releaseall
	end

PokecomCenterAdminOfficeMobileComputer2Text_UsePhone:
	.string "Please ensure that\n"
	.string "your phone and\p"
	.string "MOBILE ADAPTER are\n"
	.string "properly linked.\p"
	.string "Please make sure\n"
	.string "the wireless phone\l"
	.string "signal is strong.\p"
	.string "Don't touch or\n"
	.string "hang up the phone\l"
	.string "while linking.$"

PokecomCenterAdminOfficeMobileComputer2Text_DontUsePhone:
	.string "If the server is\n"
	.string "busy, it may not\p"
	.string "be possible to log\n"
	.string "on.\p"
	.string "If so, please call\n"
	.string "back later.\p"
	.string "If you are unable\n"
	.string "to log on or don't\p"
	.string "understand the\n"
	.string "error messages,\p"
	.string "call a support\n"
	.string "center or read the\l"
	.string "instructions.$"

PokecomCenterAdminOfficeMobileScientist1Script_Text_0:
	.string "POKéCOM CENTER and\n"
	.string "MOBILE CENTER were\p"
	.string "built to satisfy\n"
	.string "demands for trades\p"
	.string "and battles with\n"
	.string "trainers far away\p"
	.string "and with total\n"
	.string "strangers.$"

PokecomCenterAdminOfficeMobileScientist2Script_Text_0:
	.string "When you linked\n"
	.string "with someone by\p"
	.string "mobile phone for\n"
	.string "the first time,\p"
	.string "weren't you\n"
	.string "impressed?\p"
	.string "When my first try\n"
	.string "worked, I was so\p"
	.string "impressed that I\n"
	.string "got the shakes!$"

PokecomCenterAdminOfficeMobileScientist3Script_Text_0:
	.string "They were able to\n"
	.string "build this huge\p"
	.string "facility thanks to\n"
	.string "advances in wire-\l"
	.string "less technology.$"

PokecomCenterAdminOfficeMobileComputer3_Text_0:
	.string "The ADMINISTRATION\n"
	.string "OFFICE received an\l"
	.string "e-mail. It says…\p"
	.string "…… …… ……\p"
	.string "To the POKéCOM\n"
	.string "CENTER staff…\p"
	.string "Wireless communi-\n"
	.string "cation has enabled\p"
	.string "POKéMON trainers\n"
	.string "to interact across\p"
	.string "the nation. Let's\n"
	.string "keep working for\p"
	.string "the day when all\n"
	.string "the trainers in\p"
	.string "the world can link\n"
	.string "without barriers!\p"
	.string "…… …… ……$"
