SafariZoneWardensHome_MapScripts::
	.byte 0


WardenPhoto::
	msgbox WardenPhoto_Text_0, MSGBOX_SIGN
	return


SafariZonePhoto::
	msgbox SafariZonePhoto_Text_0, MSGBOX_SIGN
	return


SafariZoneWardensHome_WardensGranddaughter::
	lock
	faceplayer
	goto_if_set FLAG_TALKED_TO_WARDENS_GRANDDAUGHTER, SafariZoneWardensHome_WardensGranddaughter_AlreadyMet
	message SafariZoneWardensHome_WardensGranddaughterText1
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_TALKED_TO_WARDENS_GRANDDAUGHTER
	releaseall
	end

SafariZoneWardensHome_WardensGranddaughter_AlreadyMet::
	message SafariZoneWardensHome_WardensGranddaughterText2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SafariZoneWardensHome_WardensGranddaughterText1:
	.string "My grandpa is the\n"
	.string "SAFARI ZONE WAR-\l"
	.string "DEN.\p"
	.string "At least he was…\p"
	.string "He decided to go\n"
	.string "on a vacation and\p"
	.string "took off overseas\n"
	.string "all by himself.\p"
	.string "He quit running\n"
	.string "SAFARI ZONE just\l"
	.string "like that.$"

SafariZoneWardensHome_WardensGranddaughterText2:
	.string "Many people were\n"
	.string "disappointed that\p"
	.string "SAFARI ZONE closed\n"
	.string "down, but Grandpa\l"
	.string "is so stubborn…$"

SafariZoneWardensHome_WardensHomeBookshelf::
	lockall
	goto Crystal_Std_PictureBookshelfScript

WardenPhoto_Text_0:
	.string "It's a photo of a\n"
	.string "grinning old man\p"
	.string "who's surrounded\n"
	.string "by POKéMON.$"

SafariZonePhoto_Text_0:
	.string "It's a photo of a\n"
	.string "huge grassy plain\p"
	.string "with rare POKéMON\n"
	.string "frolicking in it.$"
