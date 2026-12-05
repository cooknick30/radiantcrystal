LakeOfRageHiddenPowerHouse_MapScripts::
	.byte 0


LakeOfRageHiddenPowerHouse_HiddenPowerGuy::
	lock
	faceplayer
	goto_if_set FLAG_GOT_TM10_HIDDEN_POWER, LakeOfRageHiddenPowerHouse_HiddenPowerGuy_AlreadyGotItem
	message LakeOfRageHiddenPowerHouse_HiddenPowerGuyText1
	waitmessage
	waitbuttonpress
	giveitem ITEM_TM10_HIDDEN_POWER, 1
	compare VAR_RESULT, FALSE
	goto_if_eq LakeOfRageHiddenPowerHouse_HiddenPowerGuy_Done
	setflag FLAG_GOT_TM10_HIDDEN_POWER
	message LakeOfRageHiddenPowerHouse_HiddenPowerGuyText2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

LakeOfRageHiddenPowerHouse_HiddenPowerGuy_AlreadyGotItem::
	message LakeOfRageHiddenPowerHouse_HiddenPowerGuyText3
	waitmessage
	waitbuttonpress
	goto LakeOfRageHiddenPowerHouse_HiddenPowerGuy_Done

LakeOfRageHiddenPowerHouse_HiddenPowerGuyText1:
	.string "…You have strayed\n"
	.string "far…\p"
	.string "Here I have medi-\n"
	.string "tated. Inside me,\p"
	.string "a new power has\n"
	.string "been awakened.\p"
	.string "Let me share my\n"
	.string "power with your\p"
	.string "POKéMON.\n"
	.string "Take this, child.$"

LakeOfRageHiddenPowerHouse_HiddenPowerGuy_Done::
	closemessage
	releaseall
	end

LakeOfRageHiddenPowerHouse_HiddenPowerGuyText2:
	.string "Do you see it? It\n"
	.string "is HIDDEN POWER!\p"
	.string "It draws out the\n"
	.string "power of POKéMON\l"
	.string "for attacking.\p"
	.string "Remember this: its\n"
	.string "type and power de-\l"
	.string "pend on the POKé-\l"
	.string "MON using it.$"

LakeOfRageHiddenPowerHouse_HiddenPowerGuyText3:
	.string "I am meditating…$"

LakeOfRageHiddenPowerHouse_HiddenPowerHouseBookshelf::
	lockall
	goto Crystal_Std_DifficultBookshelfScript
