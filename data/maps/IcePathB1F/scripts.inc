IcePathB1F_MapScripts::
	.byte 0


IcePathB1FIron::
	finditem ITEM_IRON
	return


IcePathB1FBoulder::
	lock
	goto Crystal_Std_StrengthBoulderScript
