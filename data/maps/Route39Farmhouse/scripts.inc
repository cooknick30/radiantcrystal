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
	closemessage
	hidemoneybox
	releaseall
	end

Route39Farmhouse_FarmerMText_SickCow:
	.string "My MILTANK ain't\n"
	.string "givin' me milk\l"
	.string "n'more.\p"
	.string "This here FARM's\n"
	.string "got famous milk.\p"
	.string "Most everyone\n"
	.string "wants a drink.\p"
	.string "It'll give me lots\n"
	.string "o' milk if'n I\p"
	.string "feed it lots o'\n"
	.string "BERRIES, I reckon.$"

Route39Farmhouse_FarmerMScript_Milking::
	message Route39Farmhouse_FarmerMText_Milking
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route39Farmhouse_FarmerMText_BuyMilk:
	.string "How'd you like my\n"
	.string "MOOMOO MILK?\p"
	.string "It's my pride and\n"
	.string "joy, there.\p"
	.string "Give it to POKéMON\n"
	.string "to restore HP!\p"
	.string "I'll give it to ya\n"
	.string "fer just ¥500.$"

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

Route39Farmhouse_FarmerMText_GotMilk:
	.string "Here ya go!\n"
	.string "Drink up'n enjoy!$"

Route39Farmhouse_FarmerMText_Milking:
	.string "I best go do my\n"
	.string "milkin'.$"

Route39Farmhouse_FarmerMText_NoSale:
	.string "You don't want it?\n"
	.string "Come again, hear?$"

Route39Farmhouse_FarmerMText_NoMoney:
	.string "Sorry, there.\n"
	.string "No cash, no sale!$"

Route39Farmhouse_FarmerMText_NoRoom:
	.string "I reckon yer\n"
	.string "PACK's full.$"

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
	@ TODO: verbosegiveitem TM_SNORE
	setvar VAR_RESULT, FALSE
	compare VAR_RESULT, FALSE
	goto_if_eq Route39Farmhouse_FarmerFScript_NoRoomForSnore
	setflag FLAG_GOT_TM13_SNORE_FROM_MOOMOO_FARM
	goto Route39Farmhouse_FarmerFScript_GotSnore

Route39Farmhouse_FarmerFText_InTrouble:
	.string "Our milk even goes\n"
	.string "out to KANTO.\p"
	.string "So if our own\n"
	.string "MILTANK won't give\p"
	.string "us any milk, we're\n"
	.string "in trouble.$"

Route39Farmhouse_FarmerFText_SnoreSpeech:
	.string "That there's\n"
	.string "SNORE.\p"
	.string "It's a rare move\n"
	.string "that only works\p"
	.string "while the POKéMON\n"
	.string "is asleep.\p"
	.string "You best think how\n"
	.string "you ought to use\l"
	.string "it, hon.$"

Route39Farmhouse_FarmerFScript_NoRoomForSnore::
	closemessage
	releaseall
	end

Route39Farmhouse_FarmerFText_HealedMiltank:
	.string "You fixed our\n"
	.string "MILTANK, hon. Now\p"
	.string "it gives MOOMOO\n"
	.string "MILK again.\p"
	.string "Here's somethin'\n"
	.string "fer your trouble.$"

Route39Farmhouse_FarmhouseBookshelf::
	lockall
	goto Crystal_Std_PictureBookshelfScript
