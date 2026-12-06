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


OlivineGoodRodHouse_GoodRodGuru_DontWantIt::
	message OlivineGoodRodHouse_DontWantGoodRodText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
