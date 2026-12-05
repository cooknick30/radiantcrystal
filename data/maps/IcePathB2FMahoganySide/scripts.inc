IcePathB2FMahoganySide_MapScripts::
	.byte 0


IcePathB2FMahoganySideBoulder::
	lock
	msgbox IcePathB2FMahoganySideBoulder_Text_0
	release
	return


IcePathB2FMahoganySideFullHeal::
	finditem ITEM_FULL_HEAL
	return


IcePathB2FMahoganySideMaxPotion::
	finditem ITEM_MAX_POTION
	return


IcePathB2FMahoganySideBoulder_Text_0:
	.string "It's immovably\n"
	.string "imbedded in ice.$"
