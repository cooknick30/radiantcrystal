IcePathB3F_MapScripts::
	.byte 0


IcePathB3FNevermeltice::
	finditem ITEM_NEVER_MELT_ICE
	return


IcePathB3FRock::
	lock
	goto Crystal_Std_SmashRockScript
