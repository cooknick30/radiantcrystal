IcePathB2FMahoganySide_MapScripts::
	.byte 0


IcePathB2FMahoganySideBoulder::
	lock
	msgbox IcePathB2FMahoganySide_Text_IcePathB2FMahoganySideBoulderText
	release
	return


IcePathB2FMahoganySideFullHeal::
	finditem ITEM_FULL_HEAL
	return


IcePathB2FMahoganySideMaxPotion::
	finditem ITEM_MAX_POTION
	return

