GoldenrodCity_BikeShop_MapScripts::
	.byte 0


GoldenrodBikeShopBicycle::
	msgbox GoldenrodBikeShop_Text_GoldenrodBikeShopBicycleText, MSGBOX_SIGN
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
	setvar VAR_0x8000, ITEM_BICYCLE
	call Crystal_EventScript_ItemNotify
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


GoldenrodBikeShopClerkScript_Refused::
	message GoldenrodBikeShopClerkRefusedText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
