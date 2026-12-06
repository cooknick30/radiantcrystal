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


Route28SteelWingHouse_Celebrity_Done::
	closemessage
	releaseall
	end


Route28SteelWingHouse_CelebritysFearow::
	lock
	message Route28SteelWingHouse_CelebritysFearowText
	waitmessage
	playmoncry SPECIES_FEAROW, 0
	waitbuttonpress
	closemessage
	releaseall
	end


Route28SteelWingHouse_CelebrityHouseBookshelf::
	lockall
	goto Crystal_Std_MagazineBookshelfScript
