CherrygroveCity_GuideGentsHouse_MapScripts::
	.byte 0


GuideGentsHouseGuideGent::
	msgbox GuideGentsHouse_Text_GuideGentsHouseGuideGentText, MSGBOX_NPC
	return


GuideGentsHouseBookshelf::
	lockall
	goto Crystal_Std_MagazineBookshelfScript
