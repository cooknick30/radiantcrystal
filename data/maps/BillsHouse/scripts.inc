BillsHouse_MapScripts::
	.byte 0


BillsHouse_BillsGrandpa::
	lock
	faceplayer
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, BillsHouse_BillsGrandpa_JustShowedSomething
	goto_if_set FLAG_GOT_THUNDERSTONE_FROM_BILLS_GRANDPA, BillsHouse_BillsGrandpa_GotThunderstone
	goto_if_set FLAG_MET_BILLS_GRANDPA, BillsHouse_BillsGrandpa_MetGrandpa
	message BillsHouse_BillsGrandpaIntroText
	waitmessage
	waitbuttonpress
	setflag FLAG_MET_BILLS_GRANDPA
	goto BillsHouse_BillsGrandpa_MetGrandpa

BillsHouse_BillsGrandpa_JustShowedSomething::
	message BillsHouse_BillsGrandpaComeAgainText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BillsHouse_BillsGrandpa_GotThunderstone::
	message BillsHouse_BillsGrandpaShownAllThePokemonText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BillsHouse_BillsGrandpa_MetGrandpa::
	goto_if_set FLAG_SHOWED_PICHU_TO_BILLS_GRANDPA, BillsHouse_BillsGrandpa_ShowedPichu
	goto_if_set FLAG_SHOWED_GROWLITHE_VULPIX_TO_BILLS_GRANDPA, BillsHouse_BillsGrandpa_ShowedGrowlitheVulpix
	goto_if_set FLAG_SHOWED_STARYU_TO_BILLS_GRANDPA, BillsHouse_BillsGrandpa_ShowedStaryu
	goto_if_set FLAG_SHOWED_ODDISH_TO_BILLS_GRANDPA, BillsHouse_BillsGrandpa_ShowedOddish
	goto_if_set FLAG_SHOWED_LICKITUNG_TO_BILLS_GRANDPA, BillsHouse_BillsGrandpa_ShowedLickitung
	message BillsHouse_BillsGrandpaLickitungText
	waitmessage
	waitbuttonpress
	message BillsHouse_BillsGrandpaAskToSeeMonText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq BillsHouse_BillsGrandpa_SaidNo
	call BillsHouse_BillsGrandpa_ExcitedToSee_Call
	@ TODO: special BillsGrandfather
	compare VAR_RESULT, FALSE
	goto_if_eq BillsHouse_BillsGrandpa_SaidNo
	compare VAR_RESULT, 108
	goto_if_ne BillsHouse_BillsGrandpa_WrongPokemon
	call BillsHouse_BillsGrandpa_CorrectPokemon_Call
	setflag FLAG_SHOWED_LICKITUNG_TO_BILLS_GRANDPA
	goto BillsHouse_BillsGrandpa_ShowedLickitung

BillsHouse_BillsGrandpaIntroText:
	.string "Hm? You know BILL?\n"
	.string "He's my grandson.\p"
	.string "He's in JOHTO. He\n"
	.string "does something\p"
	.string "with PCs, so I'm\n"
	.string "house-sitting.$"

BillsHouse_BillsGrandpaComeAgainText:
	.string "Come visit again\n"
	.string "sometime.$"

BillsHouse_BillsGrandpaShownAllThePokemonText:
	.string "Thanks for showing\n"
	.string "me so many cute\l"
	.string "POKéMON.\p"
	.string "I really enjoyed\n"
	.string "myself. I'm glad\p"
	.string "I've lived such a\n"
	.string "long life.$"

BillsHouse_BillsGrandpa_ShowedPichu::
	call BillsHouse_BillsGrandpa_ReceiveItem_Call
	giveitem ITEM_THUNDER_STONE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq BillsHouse_BillsGrandpa_BagFull
	setflag FLAG_GOT_THUNDERSTONE_FROM_BILLS_GRANDPA
	closemessage
	releaseall
	end

BillsHouse_BillsGrandpa_ShowedGrowlitheVulpix::
	goto_if_set FLAG_GOT_FIRE_STONE_FROM_BILLS_GRANDPA, BillsHouse_BillsGrandpa_GotFireStone
	call BillsHouse_BillsGrandpa_ReceiveItem_Call
	giveitem ITEM_FIRE_STONE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq BillsHouse_BillsGrandpa_BagFull
	setflag FLAG_GOT_FIRE_STONE_FROM_BILLS_GRANDPA
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1
	closemessage
	releaseall
	end

BillsHouse_BillsGrandpa_ShowedStaryu::
	goto_if_set FLAG_GOT_WATER_STONE_FROM_BILLS_GRANDPA, BillsHouse_BillsGrandpa_GotWaterStone
	call BillsHouse_BillsGrandpa_ReceiveItem_Call
	giveitem ITEM_WATER_STONE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq BillsHouse_BillsGrandpa_BagFull
	setflag FLAG_GOT_WATER_STONE_FROM_BILLS_GRANDPA
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1
	closemessage
	releaseall
	end

BillsHouse_BillsGrandpa_ShowedOddish::
	goto_if_set FLAG_GOT_LEAF_STONE_FROM_BILLS_GRANDPA, BillsHouse_BillsGrandpa_GotLeafStone
	call BillsHouse_BillsGrandpa_ReceiveItem_Call
	giveitem ITEM_LEAF_STONE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq BillsHouse_BillsGrandpa_BagFull
	setflag FLAG_GOT_LEAF_STONE_FROM_BILLS_GRANDPA
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1
	closemessage
	releaseall
	end

BillsHouse_BillsGrandpa_ShowedLickitung::
	goto_if_set FLAG_GOT_EVERSTONE_FROM_BILLS_GRANDPA, BillsHouse_BillsGrandpa_GotEverstone
	call BillsHouse_BillsGrandpa_ReceiveItem_Call
	giveitem ITEM_EVERSTONE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq BillsHouse_BillsGrandpa_BagFull
	setflag FLAG_GOT_EVERSTONE_FROM_BILLS_GRANDPA
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1
	closemessage
	releaseall
	end

BillsHouse_BillsGrandpaLickitungText:
	.string "My grandson BILL\n"
	.string "told me about a\p"
	.string "POKéMON that has a\n"
	.string "long tongue.$"

BillsHouse_BillsGrandpaAskToSeeMonText:
	.string "If you have that\n"
	.string "POKéMON, may I see\l"
	.string "it, please?$"

BillsHouse_BillsGrandpa_SaidNo::
	message BillsHouse_BillsGrandpaYouDontHaveItTextText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BillsHouse_BillsGrandpa_ExcitedToSee_Call::
	message BillsHouse_BillsGrandpaExcitedToSeeText
	waitmessage
	waitbuttonpress
	return

BillsHouse_BillsGrandpa_WrongPokemon::
	message BillsHouse_BillsGrandpaWrongPokemonText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BillsHouse_BillsGrandpa_CorrectPokemon_Call::
	message BillsHouse_BillsGrandpaShownPokemonText
	waitmessage
	waitbuttonpress
	return

BillsHouse_BillsGrandpa_ReceiveItem_Call::
	message BillsHouse_BillsGrandpaTokenOfAppreciationText
	waitmessage
	waitbuttonpress
	return

BillsHouse_BillsGrandpa_BagFull::
	closemessage
	releaseall
	end

BillsHouse_BillsGrandpa_GotFireStone::
	message BillsHouse_BillsGrandpaPichuText
	waitmessage
	waitbuttonpress
	message BillsHouse_BillsGrandpaAskToSeeMonText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq BillsHouse_BillsGrandpa_SaidNo
	call BillsHouse_BillsGrandpa_ExcitedToSee_Call
	@ TODO: special BillsGrandfather
	compare VAR_RESULT, FALSE
	goto_if_eq BillsHouse_BillsGrandpa_SaidNo
	compare VAR_RESULT, 172
	goto_if_ne BillsHouse_BillsGrandpa_WrongPokemon
	call BillsHouse_BillsGrandpa_CorrectPokemon_Call
	setflag FLAG_SHOWED_PICHU_TO_BILLS_GRANDPA
	goto BillsHouse_BillsGrandpa_ShowedPichu

BillsHouse_BillsGrandpa_GotWaterStone::
	@ TODO: checkver
	goto_if_set FLAG_GOT_WATER_STONE_FROM_BILLS_GRANDPA, BillsHouse_BillsGrandpa_AskVulpix
	message BillsHouse_BillsGrandpaGrowlitheText
	waitmessage
	waitbuttonpress
	message BillsHouse_BillsGrandpaAskToSeeMonText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq BillsHouse_BillsGrandpa_SaidNo
	call BillsHouse_BillsGrandpa_ExcitedToSee_Call
	@ TODO: special BillsGrandfather
	compare VAR_RESULT, FALSE
	goto_if_eq BillsHouse_BillsGrandpa_SaidNo
	compare VAR_RESULT, 58
	goto_if_ne BillsHouse_BillsGrandpa_WrongPokemon
	call BillsHouse_BillsGrandpa_CorrectPokemon_Call
	setflag FLAG_SHOWED_GROWLITHE_VULPIX_TO_BILLS_GRANDPA
	goto BillsHouse_BillsGrandpa_ShowedGrowlitheVulpix

BillsHouse_BillsGrandpa_GotLeafStone::
	message BillsHouse_BillsGrandpaStaryuText
	waitmessage
	waitbuttonpress
	message BillsHouse_BillsGrandpaAskToSeeMonText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq BillsHouse_BillsGrandpa_SaidNo
	call BillsHouse_BillsGrandpa_ExcitedToSee_Call
	@ TODO: special BillsGrandfather
	compare VAR_RESULT, FALSE
	goto_if_eq BillsHouse_BillsGrandpa_SaidNo
	compare VAR_RESULT, 120
	goto_if_ne BillsHouse_BillsGrandpa_WrongPokemon
	call BillsHouse_BillsGrandpa_CorrectPokemon_Call
	setflag FLAG_SHOWED_STARYU_TO_BILLS_GRANDPA
	goto BillsHouse_BillsGrandpa_ShowedStaryu

BillsHouse_BillsGrandpa_GotEverstone::
	message BillsHouse_BillsGrandpaOddishText
	waitmessage
	waitbuttonpress
	message BillsHouse_BillsGrandpaAskToSeeMonText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq BillsHouse_BillsGrandpa_SaidNo
	call BillsHouse_BillsGrandpa_ExcitedToSee_Call
	@ TODO: special BillsGrandfather
	compare VAR_RESULT, FALSE
	goto_if_eq BillsHouse_BillsGrandpa_SaidNo
	compare VAR_RESULT, 43
	goto_if_ne BillsHouse_BillsGrandpa_WrongPokemon
	call BillsHouse_BillsGrandpa_CorrectPokemon_Call
	setflag FLAG_SHOWED_ODDISH_TO_BILLS_GRANDPA
	goto BillsHouse_BillsGrandpa_ShowedOddish

BillsHouse_BillsGrandpaYouDontHaveItTextText:
	.string "You don't have it?\n"
	.string "That's too bad…$"

BillsHouse_BillsGrandpaExcitedToSeeText:
	.string "You will show me?\n"
	.string "How good of you!$"

BillsHouse_BillsGrandpaWrongPokemonText:
	.string "Hm?\p"
	.string "That's not the\n"
	.string "POKéMON that I was\l"
	.string "told about.$"

BillsHouse_BillsGrandpaShownPokemonText:
	.string "Ah, so that is\n"
	.string "{STR_VAR_1}?\p"
	.string "Isn't it cute!\n"
	.string "That's so kind of\l"
	.string "you.$"

BillsHouse_BillsGrandpaTokenOfAppreciationText:
	.string "Thanks!\p"
	.string "This is a token of\n"
	.string "my appreciation.$"

BillsHouse_BillsGrandpaPichuText:
	.string "Do you know that\n"
	.string "hugely popular\l"
	.string "POKéMON?\p"
	.string "The POKéMON that\n"
	.string "has a yellow body\l"
	.string "and red cheeks.\p"
	.string "I would love to\n"
	.string "see what it looks\p"
	.string "like before it\n"
	.string "evolves.$"

BillsHouse_BillsGrandpa_AskVulpix::
	message BillsHouse_BillsGrandpaVulpixText
	waitmessage
	waitbuttonpress
	message BillsHouse_BillsGrandpaAskToSeeMonText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq BillsHouse_BillsGrandpa_SaidNo
	call BillsHouse_BillsGrandpa_ExcitedToSee_Call
	@ TODO: special BillsGrandfather
	compare VAR_RESULT, FALSE
	goto_if_eq BillsHouse_BillsGrandpa_SaidNo
	compare VAR_RESULT, 37
	goto_if_ne BillsHouse_BillsGrandpa_WrongPokemon
	call BillsHouse_BillsGrandpa_CorrectPokemon_Call
	setflag FLAG_SHOWED_GROWLITHE_VULPIX_TO_BILLS_GRANDPA
	goto BillsHouse_BillsGrandpa_ShowedGrowlitheVulpix

BillsHouse_BillsGrandpaGrowlitheText:
	.string "BILL told me about\n"
	.string "a POKéMON that is\p"
	.string "very loyal to its\n"
	.string "trainer.\p"
	.string "It's supposed to\n"
	.string "ROAR well.$"

BillsHouse_BillsGrandpaStaryuText:
	.string "Do you know of a\n"
	.string "sea POKéMON that\p"
	.string "has a red sphere\n"
	.string "in its body?\p"
	.string "You know, the one\n"
	.string "that's shaped like\l"
	.string "a star?\p"
	.string "I heard that it\n"
	.string "appears at night.\p"
	.string "I would surely\n"
	.string "like to see it.$"

BillsHouse_BillsGrandpaOddishText:
	.string "Ah, my grandson\n"
	.string "mentioned a round,\p"
	.string "green POKéMON that\n"
	.string "has leaves growing\l"
	.string "on its head.$"

BillsHouse_BillsGrandpaVulpixText:
	.string "I heard about a\n"
	.string "cute POKéMON that\l"
	.string "has six tails.\p"
	.string "I would love to\n"
	.string "hug a cute POKéMON\l"
	.string "like that.$"
