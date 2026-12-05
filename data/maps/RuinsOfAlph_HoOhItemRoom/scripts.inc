RuinsOfAlph_HoOhItemRoom_MapScripts::
	.byte 0


RuinsOfAlphHoOhItemRoomGoldBerry::
	finditem ITEM_GOLD_BERRY
	return


RuinsOfAlphHoOhItemRoomMysteryberry::
	finditem ITEM_MYSTERYBERRY
	return


RuinsOfAlphHoOhItemRoomRevivalHerb::
	finditem ITEM_REVIVAL_HERB
	return


RuinsOfAlphHoOhItemRoomCharcoal::
	finditem ITEM_CHARCOAL
	return


RuinsOfAlphHoOhItemRoomAncientReplica::
	msgbox RuinsOfAlphHoOhItemRoomAncientReplica_Text_0, MSGBOX_SIGN
	return


RuinsOfAlphHoOhItemRoomAncientReplica_Text_0:
	.string "It's a replica of\n"
	.string "an ancient POKé-\l"
	.string "MON.$"
