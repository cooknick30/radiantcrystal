RuinsOfAlph_KabutoItemRoom_MapScripts::
	.byte 0


RuinsOfAlphKabutoItemRoomBerry::
	finditem ITEM_BERRY
	return


RuinsOfAlphKabutoItemRoomPsncureberry::
	finditem ITEM_PSNCUREBERRY
	return


RuinsOfAlphKabutoItemRoomHealPowder::
	finditem ITEM_HEAL_POWDER
	return


RuinsOfAlphKabutoItemRoomEnergypowder::
	finditem ITEM_ENERGY_POWDER
	return


RuinsOfAlphKabutoItemRoomAncientReplica::
	msgbox RuinsOfAlphKabutoItemRoomAncientReplica_Text_0, MSGBOX_SIGN
	return


RuinsOfAlphKabutoItemRoomAncientReplica_Text_0:
	.string "It's a replica of\n"
	.string "an ancient POKé-\l"
	.string "MON.$"
