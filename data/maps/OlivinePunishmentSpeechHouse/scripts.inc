OlivinePunishmentSpeechHouse_MapScripts::
	.byte 0


OlivinePunishmentSpeechHouseDad::
	msgbox OlivinePunishmentSpeechHouseDad_Text_0, MSGBOX_NPC
	return


OlivinePunishmentSpeechHouseDaughter::
	msgbox OlivinePunishmentSpeechHouseDaughter_Text_0, MSGBOX_NPC
	return


OlivinePunishmentSpeechHouseBookshelf1::
	lockall
	goto Crystal_Std_MagazineBookshelfScript

OlivinePunishmentSpeechHouseBookshelf2::
	lockall
	goto Crystal_Std_PictureBookshelfScript

OlivinePunishmentSpeechHouseDad_Text_0:
	.string "Along the way to\n"
	.string "CIANWOOD, there\p"
	.string "are four deserted\n"
	.string "islands.\p"
	.string "Bad kids are taken\n"
	.string "to the islands as\l"
	.string "punishment!$"

OlivinePunishmentSpeechHouseDaughter_Text_0:
	.string "Whenever I get in\n"
	.string "trouble, Daddy\l"
	.string "always scares me.$"
