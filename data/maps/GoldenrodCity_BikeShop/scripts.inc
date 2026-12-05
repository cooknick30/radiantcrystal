GoldenrodCity_BikeShop_MapScripts::
	.byte 0


GoldenrodBikeShopBicycle::
	msgbox GoldenrodBikeShopBicycle_Text_0, MSGBOX_SIGN
	return


GoldenrodBikeShopClerkScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_BICYCLE, GoldenrodBikeShopClerkScript_GotBicycle
	message GoldenrodBikeShopClerkIntroText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodBikeShopClerkScript_Refused
	message GoldenrodBikeShopClerkAgreedText
	waitmessage
	waitbuttonpress
	waitse
	additem ITEM_BICYCLE, 1
	message GoldenrodBikeShop_BorrowedABicycleText
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	setflag FLAG_ENGINE_BIKE_SHOP_CALL_ENABLED
	setflag FLAG_GOT_BICYCLE
	goto GoldenrodBikeShopClerkScript_GotBicycle

GoldenrodBikeShopClerkScript_GotBicycle::
	message GoldenrodBikeShopClerkFirstRateBikesText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodBikeShopClerkIntroText:
	.string "…sigh… I moved\n"
	.string "here, but I can't\p"
	.string "sell my BICYCLES.\n"
	.string "Why is that?\p"
	.string "Could you ride a\n"
	.string "BICYCLE and adver-\l"
	.string "tise for me?$"

GoldenrodBikeShopClerkScript_Refused::
	message GoldenrodBikeShopClerkRefusedText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodBikeShopClerkAgreedText:
	.string "Really? Great!\p"
	.string "Give me your name\n"
	.string "and phone number,\p"
	.string "and I'll loan you\n"
	.string "a BICYCLE.$"

GoldenrodBikeShop_BorrowedABicycleText:
	.string "{PLAYER} borrowed a\n"
	.string "BICYCLE.$"

GoldenrodBikeShopClerkFirstRateBikesText:
	.string "My BICYCLES are\n"
	.string "first-rate! You\p"
	.string "can ride them\n"
	.string "anywhere.$"

GoldenrodBikeShopClerkRefusedText:
	.string "…sigh… Oh, for\n"
	.string "the kindness of\l"
	.string "people…$"

GoldenrodBikeShopBicycle_Text_0:
	.string "It's a shiny new\n"
	.string "BICYCLE!$"
