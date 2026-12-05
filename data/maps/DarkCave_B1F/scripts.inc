DarkCave_B1F_MapScripts::
	.byte 0


DarkCaveBlackthornEntranceRevive::
	finditem ITEM_REVIVE
	return


DarkCaveBlackthornEntrancePharmacistScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_BLACKGLASSES_IN_DARK_CAVE, DarkCaveBlackthornEntrancePharmacistScript_GotBlackglasses
	message DarkCaveBlackthornEntrancePharmacistText1
	waitmessage
	waitbuttonpress
	giveitem ITEM_BLACK_GLASSES, 1
	compare VAR_RESULT, FALSE
	goto_if_eq DarkCaveBlackthornEntrancePharmacistScript_PackFull
	setflag FLAG_GOT_BLACKGLASSES_IN_DARK_CAVE
	goto DarkCaveBlackthornEntrancePharmacistScript_GotBlackglasses

DarkCaveBlackthornEntrancePharmacistScript_GotBlackglasses::
	message DarkCaveBlackthornEntrancePharmacistText2
	waitmessage
	waitbuttonpress
	goto DarkCaveBlackthornEntrancePharmacistScript_PackFull

DarkCaveBlackthornEntrancePharmacistText1:
	.string "Whoa! You startled\n"
	.string "me there!\p"
	.string "I had my BLACK-\n"
	.string "GLASSES on, so I\p"
	.string "didn't notice you\n"
	.string "at all.\p"
	.string "What am I doing\n"
	.string "here?\p"
	.string "Hey, don't you\n"
	.string "worry about it.\p"
	.string "I'll give you a\n"
	.string "pair of BLACK-\l"
	.string "GLASSES, so forget\l"
	.string "you saw me, OK?$"

DarkCaveBlackthornEntrancePharmacistScript_PackFull::
	closemessage
	releaseall
	end

DarkCaveBlackthornEntrancePharmacistText2:
	.string "BLACKGLASSES ups\n"
	.string "the power of dark-\l"
	.string "type moves.$"

DarkCaveBlackthornEntranceTMSnore::
	lock
	@ TODO: itemball TM_SNORE
