Route28SteelWingHouse_MapScripts::
	.byte 0


Route28SteelWingHouse_Celebrity::
	lock
	faceplayer
	goto_if_set FLAG_GOT_TM47_STEEL_WING, Route28SteelWingHouse_Celebrity_AlreadyGotItem
	message Route28SteelWingHouse_CelebrityText1
	waitmessage
	waitbuttonpress
	giveitem ITEM_TM47_STEEL_WING, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route28SteelWingHouse_Celebrity_Done
	setflag FLAG_GOT_TM47_STEEL_WING
	goto Route28SteelWingHouse_Celebrity_Done

Route28SteelWingHouse_Celebrity_AlreadyGotItem::
	message Route28SteelWingHouse_CelebrityText2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route28SteelWingHouse_CelebrityText1:
	.string "Oh, dear.\n"
	.string "You've found me.\p"
	.string "Please don't tell\n"
	.string "anyone about me.\p"
	.string "I'll give you this\n"
	.string "for keeping my\l"
	.string "secret. Please?$"

Route28SteelWingHouse_Celebrity_Done::
	closemessage
	releaseall
	end

Route28SteelWingHouse_CelebrityText2:
	.string "It's tough being a\n"
	.string "top celebrity.\p"
	.string "Everywhere I go,\n"
	.string "people chase me.\p"
	.string "I just want to be\n"
	.string "left alone…$"

Route28SteelWingHouse_CelebritysFearow::
	lock
	message Route28SteelWingHouse_CelebritysFearowText
	waitmessage
	playmoncry SPECIES_FEAROW, 0
	waitbuttonpress
	closemessage
	releaseall
	end

Route28SteelWingHouse_CelebritysFearowText:
	.string "FEAROW: Feero!$"

Route28SteelWingHouse_CelebrityHouseBookshelf::
	lockall
	goto Crystal_Std_MagazineBookshelfScript
