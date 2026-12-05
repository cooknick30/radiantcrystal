GoldenrodCity_FlowerShop_MapScripts::
	.byte 0


GoldenrodFlowerShop_FlowerShopTeacherScript::
	lock
	goto_if_set FLAG_FOUGHT_SUDOWOODO, GoldenrodFlowerShop_FlowerShopTeacherScript_Lalala
	goto_if_set FLAG_GOT_SQUIRTBOTTLE, GoldenrodFlowerShop_FlowerShopTeacherScript_GotSquirtbottle
	goto_if_unset FLAG_MET_FLORIA, GoldenrodFlowerShop_FlowerShopTeacherScript_HaventMetFloria
	goto_if_unset FLAG_TALKED_TO_FLORIA_AT_FLOWER_SHOP, GoldenrodFlowerShop_FlowerShopTeacherScript_Lalala
	goto_if_unset FLAG_BADGE03_GET, GoldenrodFlowerShop_FlowerShopTeacherScript_NoPlainBadge
	faceplayer
	message GoldenrodFlowerShopTeacherHeresTheSquirtbottleText
	waitmessage
	waitbuttonpress
	giveitem ITEM_SQUIRTBOTTLE, 1
	setflag FLAG_GOT_SQUIRTBOTTLE
	closemessage
	setflag FLAG_FLORIA_AT_SUDOWOODO
	clearflag FLAG_FLORIA_AT_FLOWER_SHOP
	releaseall
	end

GoldenrodFlowerShop_FlowerShopTeacherScript_Lalala::
	turnobject 1, DIR_WEST
	message GoldenrodFlowerShopTeacherLalalaHavePlentyOfWaterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodFlowerShop_FlowerShopTeacherScript_GotSquirtbottle::
	faceplayer
	message GoldenrodFlowerShopTeacherDontDoAnythingDangerousText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodFlowerShop_FlowerShopTeacherScript_HaventMetFloria::
	faceplayer
	message GoldenrodFlowerShopTeacherMySisterWentToSeeWigglyTreeRoute36Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodFlowerShop_FlowerShopTeacherScript_NoPlainBadge::
	faceplayer
	message GoldenrodFlowerShopTeacherAskWantToBorrowWaterBottleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodFlowerShopTeacherHeresTheSquirtbottleText:
	.string "Oh, you're better\n"
	.string "than WHITNEY…\p"
	.string "You'll be OK,\n"
	.string "then. Here's the\l"
	.string "SQUIRTBOTTLE!$"

GoldenrodFlowerShopTeacherLalalaHavePlentyOfWaterText:
	.string "Lalala lalalala.\n"
	.string "Have plenty of\l"
	.string "water, my lovely!$"

GoldenrodFlowerShopTeacherDontDoAnythingDangerousText:
	.string "Don't do anything\n"
	.string "too dangerous!$"

GoldenrodFlowerShopTeacherMySisterWentToSeeWigglyTreeRoute36Text:
	.string "Have you seen that\n"
	.string "wiggly tree that's\p"
	.string "growing on ROUTE\n"
	.string "36?\p"
	.string "My little sister\n"
	.string "got all excited\p"
	.string "and went to see\n"
	.string "it…\p"
	.string "I'm worried… Isn't\n"
	.string "it dangerous?$"

GoldenrodFlowerShopTeacherAskWantToBorrowWaterBottleText:
	.string "Do you want to\n"
	.string "borrow the water\p"
	.string "bottle too?\n"
	.string "I don't want you\p"
	.string "doing anything\n"
	.string "dangerous with it.$"

GoldenrodFlowerShop_FlowerShopFloriaScript::
	lock
	faceplayer
	goto_if_set FLAG_FOUGHT_SUDOWOODO, GoldenrodFlowerShop_FlowerShopFloriaScript_FoughtSudowoodo
	goto_if_set FLAG_GOT_SQUIRTBOTTLE, GoldenrodFlowerShop_FlowerShopFloriaScript_GotSquirtbottle
	message GoldenrodFlowerShopFloriaWonderIfSisWillLendWaterBottleText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_TALKED_TO_FLORIA_AT_FLOWER_SHOP
	setflag FLAG_FLORIA_AT_FLOWER_SHOP
	clearflag FLAG_FLORIA_AT_SUDOWOODO
	releaseall
	end

GoldenrodFlowerShop_FlowerShopFloriaScript_FoughtSudowoodo::
	message GoldenrodFlowerShopFloriaItReallyWasAMonText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodFlowerShop_FlowerShopFloriaScript_GotSquirtbottle::
	message GoldenrodFlowerShopFloriaYouBeatWhitneyText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodFlowerShopFloriaWonderIfSisWillLendWaterBottleText:
	.string "When I told my sis\n"
	.string "about the jiggly\p"
	.string "tree, she told me\n"
	.string "it's dangerous.\p"
	.string "If I beat WHITNEY,\n"
	.string "I wonder if she'll\p"
	.string "lend me her water\n"
	.string "bottle…$"

GoldenrodFlowerShopFloriaItReallyWasAMonText:
	.string "So it really was a\n"
	.string "POKéMON!$"

GoldenrodFlowerShopFloriaYouBeatWhitneyText:
	.string "Wow, you beat\n"
	.string "WHITNEY? Cool!$"
