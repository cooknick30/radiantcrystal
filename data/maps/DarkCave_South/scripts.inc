DarkCave_South_MapScripts::
	.byte 0


DarkCaveVioletEntrancePotion::
	finditem ITEM_POTION
	return


DarkCaveVioletEntranceFullHeal::
	finditem ITEM_FULL_HEAL
	return


DarkCaveVioletEntranceHyperPotion::
	finditem ITEM_HYPER_POTION
	return


DarkCaveVioletEntranceDireHit::
	finditem ITEM_DIRE_HIT
	return


DarkCaveVioletEntranceRock::
	lock
	goto Crystal_Std_SmashRockScript
