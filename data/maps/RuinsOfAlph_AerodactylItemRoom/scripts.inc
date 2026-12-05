RuinsOfAlph_AerodactylItemRoom_MapScripts::
	.byte 0


RuinsOfAlphAerodactylItemRoomGoldBerry::
	finditem ITEM_GOLD_BERRY
	return


RuinsOfAlphAerodactylItemRoomMoonStone::
	finditem ITEM_MOON_STONE
	return


RuinsOfAlphAerodactylItemRoomHealPowder::
	finditem ITEM_HEAL_POWDER
	return


RuinsOfAlphAerodactylItemRoomEnergyRoot::
	finditem ITEM_ENERGY_ROOT
	return


RuinsOfAlphAerodactylItemRoomAncientReplica::
	msgbox RuinsOfAlphAerodactylItemRoomAncientReplica_Text_0, MSGBOX_SIGN
	return


RuinsOfAlphAerodactylItemRoomAncientReplica_Text_0:
	.string "It's a replica of\n"
	.string "an ancient POKé-\l"
	.string "MON.$"
