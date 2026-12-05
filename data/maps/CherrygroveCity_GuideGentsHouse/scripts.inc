CherrygroveCity_GuideGentsHouse_MapScripts::
	.byte 0


GuideGentsHouseGuideGent::
	msgbox GuideGentsHouseGuideGent_Text_0, MSGBOX_NPC
	return


GuideGentsHouseBookshelf::
	lockall
	goto Crystal_Std_MagazineBookshelfScript

GuideGentsHouseGuideGent_Text_0:
	.string "When I was a wee\n"
	.string "lad, I was a hot-\l"
	.string "shot trainer!\p"
	.string "Here's a word of\n"
	.string "advice: Catch lots\l"
	.string "of POKéMON!\p"
	.string "Treat them all\n"
	.string "with kindness!$"
