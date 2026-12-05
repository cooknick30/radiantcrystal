RuinsOfAlph_OmanyteItemRoom_MapScripts::
	.byte 0


RuinsOfAlphOmanyteItemRoomMysteryberry::
	finditem ITEM_MYSTERYBERRY
	return


RuinsOfAlphOmanyteItemRoomMysticWater::
	finditem ITEM_MYSTIC_WATER
	return


RuinsOfAlphOmanyteItemRoomStardust::
	finditem ITEM_STARDUST
	return


RuinsOfAlphOmanyteItemRoomStarPiece::
	finditem ITEM_STAR_PIECE
	return


RuinsOfAlphOmanyteItemRoomAncientReplica::
	msgbox RuinsOfAlphOmanyteItemRoomAncientReplica_Text_0, MSGBOX_SIGN
	return


RuinsOfAlphOmanyteItemRoomAncientReplica_Text_0:
	.string "It's a replica of\n"
	.string "an ancient POKé-\l"
	.string "MON.$"
