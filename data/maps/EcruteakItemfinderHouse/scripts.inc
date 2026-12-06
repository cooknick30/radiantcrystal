EcruteakItemfinderHouse_MapScripts::
	.byte 0


EcruteakItemfinderHouse_EcruteakItemfinderGuy::
	lock
	faceplayer
	goto_if_set FLAG_GOT_ITEMFINDER, EcruteakItemfinderHouse_EcruteakItemfinderGuy_itemfinder
	message EcruteakItemfinderHouse_EcruteakItemfinderAdventureText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq EcruteakItemfinderHouse_EcruteakItemfinderGuy_no
	message EcruteakItemfinderHouse_EcruteakItemfinderTrueSpiritText
	waitmessage
	waitbuttonpress
	giveitem ITEM_ITEMFINDER, 1
	setflag FLAG_GOT_ITEMFINDER
	goto EcruteakItemfinderHouse_EcruteakItemfinderGuy_itemfinder

EcruteakItemfinderHouse_EcruteakItemfinderGuy_itemfinder::
	message EcruteakItemfinderHouse_ItemfinderExplanationText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


EcruteakItemfinderHouse_EcruteakItemfinderGuy_no::
	message EcruteakItemfinderHouse_EcruteakItemfinderToEachHisOwnText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end




EcruteakItemfinderHouse_EcruteakHistoryBook::
	lock
	message EcruteakItemfinderHouse_EcruteakHistoryBookText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_ne EcruteakItemfinderHouse_EcruteakHistoryBook_ReadBook
	closemessage
	releaseall
	end


EcruteakItemfinderHouse_EcruteakHistoryBook_ReadBook::
	message EcruteakItemfinderHouse_EcruteakTwoTowersText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_ne EcruteakItemfinderHouse_EcruteakHistoryBook_KeepReading
	closemessage
	releaseall
	end


EcruteakItemfinderHouse_EcruteakHistoryBook_KeepReading::
	message EcruteakItemfinderHouse_EcruteakThreeMonText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


EcruteakItemfinderHouse_ItemFinderHouseRadio::
	lockall
	goto Crystal_Std_Radio2Script
