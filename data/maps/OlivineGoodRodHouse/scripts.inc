OlivineGoodRodHouse_MapScripts::
	.byte 0


OlivineGoodRodHouse_GoodRodGuru::
	lock
	faceplayer
	goto_if_set FLAG_GOT_GOOD_ROD, OlivineGoodRodHouse_GoodRodGuru_AlreadyGotItem
	message OlivineGoodRodHouse_OfferGoodRodText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq OlivineGoodRodHouse_GoodRodGuru_DontWantIt
	message OlivineGoodRodHouse_GiveGoodRodText
	waitmessage
	waitbuttonpress
	giveitem ITEM_GOOD_ROD, 1
	message OlivineGoodRodHouse_GaveGoodRodText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_GOT_GOOD_ROD
	releaseall
	end

OlivineGoodRodHouse_GoodRodGuru_AlreadyGotItem::
	message OlivineGoodRodHouse_HaveGoodRodText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OlivineGoodRodHouse_OfferGoodRodText:
	.string "OLIVINE is on the\n"
	.string "sea!\p"
	.string "And if it's on the\n"
	.string "sea, there are\l"
	.string "bound to be fish!\p"
	.string "I've fished here\n"
	.string "for 30 years.\p"
	.string "Would you like to\n"
	.string "face the sea and\l"
	.string "fish?$"

OlivineGoodRodHouse_GoodRodGuru_DontWantIt::
	message OlivineGoodRodHouse_DontWantGoodRodText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OlivineGoodRodHouse_GiveGoodRodText:
	.string "Ah, hahah!\n"
	.string "We have ourselves\l"
	.string "a new angler!$"

OlivineGoodRodHouse_GaveGoodRodText:
	.string "Fish aren't found\n"
	.string "in the sea alone.\p"
	.string "They go wherever\n"
	.string "there is water.$"

OlivineGoodRodHouse_HaveGoodRodText:
	.string "How are things?\n"
	.string "Land the big one?$"

OlivineGoodRodHouse_DontWantGoodRodText:
	.string "Whaaat? You don't\n"
	.string "like to fish!?\l"
	.string "Incomprehensible!$"
