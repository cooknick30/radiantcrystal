Route30_BerryMansHouse_MapScripts::
	.byte 0


Route30BerryHousePokefanMScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_BERRY_FROM_ROUTE_30_HOUSE, Route30BerryHousePokefanMScript_GotBerry
	message Route30BerryHouse_Route30BerrySpeechHouseMonEatBerriesText
	waitmessage
	waitbuttonpress
	giveitem ITEM_BERRY, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route30BerryHousePokefanMScript_NoRoom
	setflag FLAG_GOT_BERRY_FROM_ROUTE_30_HOUSE
	goto Route30BerryHousePokefanMScript_GotBerry

Route30BerryHousePokefanMScript_GotBerry::
	message Route30BerryHouse_Route30BerrySpeechHouseCheckTreesText
	waitmessage
	waitbuttonpress
	goto Route30BerryHousePokefanMScript_NoRoom

Route30BerryHouse_Route30BerrySpeechHouseMonEatBerriesText:
	.string "You know, POKéMON\n"
	.string "eat BERRIES.\p"
	.string "Well, my POKéMON\n"
	.string "got healthier by\l"
	.string "eating a BERRY.\p"
	.string "Here. I'll share\n"
	.string "one with you!$"

Route30BerryHousePokefanMScript_NoRoom::
	closemessage
	releaseall
	end

Route30BerryHouse_Route30BerrySpeechHouseCheckTreesText:
	.string "Check trees for\n"
	.string "BERRIES. They just\l"
	.string "drop right off.$"

Route30BerryHouseBookshelf::
	lockall
	goto Crystal_Std_MagazineBookshelfScript
