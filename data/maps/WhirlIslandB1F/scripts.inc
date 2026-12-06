WhirlIslandB1F_MapScripts::
	.byte 0


WhirlIslandB1FFullRestore::
	finditem ITEM_FULL_RESTORE
	return


WhirlIslandB1FCarbos::
	finditem ITEM_CARBOS
	return


WhirlIslandB1FCalcium::
	finditem ITEM_CALCIUM
	return


WhirlIslandB1FNugget::
	finditem ITEM_NUGGET
	return


WhirlIslandB1FEscapeRope::
	finditem ITEM_ESCAPE_ROPE
	return


WhirlIslandB1FBoulder::
	lock
	goto Crystal_Std_StrengthBoulderScript
