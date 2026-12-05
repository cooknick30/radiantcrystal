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

EcruteakItemfinderHouse_EcruteakItemfinderAdventureText:
	.string "Ah. You're on an\n"
	.string "adventure with\l"
	.string "your POKéMON?\p"
	.string "Well, what's an\n"
	.string "adventure without\l"
	.string "treasure hunting?\p"
	.string "Am I right, or am\n"
	.string "I right?$"

EcruteakItemfinderHouse_EcruteakItemfinderGuy_no::
	message EcruteakItemfinderHouse_EcruteakItemfinderToEachHisOwnText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

EcruteakItemfinderHouse_EcruteakItemfinderTrueSpiritText:
	.string "Good! You under-\n"
	.string "stand the true\p"
	.string "spirit of adven-\n"
	.string "ture.\p"
	.string "I like that! Take\n"
	.string "this with you.$"

EcruteakItemfinderHouse_ItemfinderExplanationText:
	.string "There are many\n"
	.string "items lying about\p"
	.string "that aren't ob-\n"
	.string "vious.\p"
	.string "Use ITEMFINDER to\n"
	.string "check if there is\p"
	.string "an item on the\n"
	.string "ground near you.\p"
	.string "It doesn't show\n"
	.string "the exact spot,\p"
	.string "so you'll have to\n"
	.string "look yourself.\p"
	.string "Oh yeah--I heard\n"
	.string "there are items\p"
	.string "in ECRUTEAK's\n"
	.string "BURNED TOWER.$"

EcruteakItemfinderHouse_EcruteakItemfinderToEachHisOwnText:
	.string "Oh… To each his\n"
	.string "own, I suppose…$"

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

EcruteakItemfinderHouse_EcruteakHistoryBookText:
	.string "HISTORY OF\n"
	.string "ECRUTEAK\p"
	.string "Want to read it?$"

EcruteakItemfinderHouse_EcruteakHistoryBook_ReadBook::
	message EcruteakItemfinderHouse_EcruteakTwoTowersText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_ne EcruteakItemfinderHouse_EcruteakHistoryBook_KeepReading
	closemessage
	releaseall
	end

EcruteakItemfinderHouse_EcruteakTwoTowersText:
	.string "In ECRUTEAK, there\n"
	.string "were two towers.\p"
	.string "Each tower was the\n"
	.string "roost of powerful\l"
	.string "flying POKéMON.\p"
	.string "But one of the\n"
	.string "towers burned to\l"
	.string "the ground.\p"
	.string "The two POKéMON\n"
	.string "haven't been seen\l"
	.string "since…\p"
	.string "Keep reading?$"

EcruteakItemfinderHouse_EcruteakHistoryBook_KeepReading::
	message EcruteakItemfinderHouse_EcruteakThreeMonText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

EcruteakItemfinderHouse_EcruteakThreeMonText:
	.string "ECRUTEAK was also\n"
	.string "home to three\p"
	.string "POKéMON that raced\n"
	.string "around the town.\p"
	.string "They were said to\n"
	.string "have been born of\p"
	.string "water, lightning\n"
	.string "and fire.\p"
	.string "But they could not\n"
	.string "contain their\l"
	.string "excessive power.\p"
	.string "So they say the\n"
	.string "three ran like the\p"
	.string "wind off into the\n"
	.string "grassland.$"

EcruteakItemfinderHouse_ItemFinderHouseRadio::
	lockall
	goto Crystal_Std_Radio2Script
