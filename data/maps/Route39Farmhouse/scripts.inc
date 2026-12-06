Route39Farmhouse_MapScripts::
	.byte 0


Route39Farmhouse_PokefanM_DairyFarmer::
	lock
	faceplayer
	goto_if_set FLAG_HEALED_MOOMOO, Route39Farmhouse_FarmerMScript_SellMilk
	message Route39Farmhouse_FarmerMText_SickCow
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_TALKED_TO_FARMER_ABOUT_MOOMOO
	releaseall
	end

Route39Farmhouse_FarmerMScript_SellMilk::
	checkitem ITEM_MOOMOO_MILK, 1
	compare VAR_RESULT, FALSE
	goto_if_ne Route39Farmhouse_FarmerMScript_Milking
	message Route39Farmhouse_FarmerMText_BuyMilk
	waitmessage
	showmoneybox 0, 0, 0
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq Route39Farmhouse_FarmerMScript_NoSale
	checkmoney 500, 0
	compare VAR_RESULT, FALSE
	goto_if_eq Route39Farmhouse_FarmerMScript_NoMoney
	additem ITEM_MOOMOO_MILK, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route39Farmhouse_FarmerMScript_NoRoom
	removemoney 500, 0
	updatemoneybox 0, 0
	showmoneybox 0, 0, 0
	waitse
	playse SE_SHOP
	message Route39Farmhouse_FarmerMText_GotMilk
	waitmessage
	waitbuttonpress
	setvar VAR_0x8000, ITEM_MOOMOO_MILK
	call Crystal_EventScript_ItemNotify
	closemessage
	hidemoneybox
	releaseall
	end


Route39Farmhouse_FarmerMScript_Milking::
	message Route39Farmhouse_FarmerMText_Milking
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route39Farmhouse_FarmerMScript_NoSale::
	message Route39Farmhouse_FarmerMText_NoSale
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route39Farmhouse_FarmerMScript_NoMoney::
	message Route39Farmhouse_FarmerMText_NoMoney
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route39Farmhouse_FarmerMScript_NoRoom::
	message Route39Farmhouse_FarmerMText_NoRoom
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end






Route39Farmhouse_PokefanF_SnoreFarmer::
	lock
	faceplayer
	goto_if_set FLAG_GOT_TM13_SNORE_FROM_MOOMOO_FARM, Route39Farmhouse_FarmerFScript_GotSnore
	goto_if_set FLAG_HEALED_MOOMOO, Route39Farmhouse_FarmerFScript_GiveSnore
	message Route39Farmhouse_FarmerFText_InTrouble
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route39Farmhouse_FarmerFScript_GotSnore::
	message Route39Farmhouse_FarmerFText_SnoreSpeech
	waitmessage
	waitbuttonpress
	goto Route39Farmhouse_FarmerFScript_NoRoomForSnore

Route39Farmhouse_FarmerFScript_GiveSnore::
	message Route39Farmhouse_FarmerFText_HealedMiltank
	waitmessage
	waitbuttonpress
	giveitem ITEM_TM13_SNORE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route39Farmhouse_FarmerFScript_NoRoomForSnore
	setflag FLAG_GOT_TM13_SNORE_FROM_MOOMOO_FARM
	goto Route39Farmhouse_FarmerFScript_GotSnore



Route39Farmhouse_FarmerFScript_NoRoomForSnore::
	closemessage
	releaseall
	end


Route39Farmhouse_FarmhouseBookshelf::
	lockall
	goto Crystal_Std_PictureBookshelfScript
