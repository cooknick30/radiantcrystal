GoldenrodCity_DeptStore_Rooftop_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, GoldenrodDeptStoreRoofCheckSaleChangeBlockCallback_Callback
	map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodDeptStoreRoofCheckSaleChangeClerkCallback_Callback
	.byte 0


GoldenrodDeptStoreRoofPokefanFScript::
	msgbox GoldenrodDeptStoreRoofPokefanFScript_Text_0, MSGBOX_NPC
	return


GoldenrodDeptStoreRoofTwinScript::
	msgbox GoldenrodDeptStoreRoofTwinScript_Text_0, MSGBOX_NPC
	return


GoldenrodDeptStoreRoofPokefanMScript::
	msgbox GoldenrodDeptStoreRoofPokefanMScript_Text_0, MSGBOX_NPC
	return


GoldenrodDeptStoreRoofTeacherScript::
	msgbox GoldenrodDeptStoreRoofTeacherScript_Text_0, MSGBOX_NPC
	return


GoldenrodDeptStoreRoofBugCatcherScript::
	msgbox GoldenrodDeptStoreRoofBugCatcherScript_Text_0, MSGBOX_NPC
	return


Binoculars1::
	msgbox Binoculars1_Text_0, MSGBOX_SIGN
	return


Binoculars2::
	msgbox Binoculars2_Text_0, MSGBOX_SIGN
	return


Binoculars3::
	msgbox Binoculars3_Text_0, MSGBOX_SIGN
	return


PokeDollVendingMachine::
	msgbox PokeDollVendingMachine_Text_0, MSGBOX_SIGN
	return


GoldenrodDeptStoreRoofCheckSaleChangeBlockCallback_Callback::
	goto_if_set FLAG_ENGINE_GOLDENROD_DEPT_STORE_SALE_IS_ON, GoldenrodDeptStoreRoofCheckSaleChangeBlockCallback_SaleIsOn_Callback
	end

GoldenrodDeptStoreRoofCheckSaleChangeBlockCallback_SaleIsOn_Callback::
	setmetatile 0, 2, 720, TRUE
	setmetatile 1, 2, 721, TRUE
	setmetatile 0, 3, 722, TRUE
	setmetatile 1, 3, 723, TRUE
	setmetatile 0, 4, 660, FALSE
	setmetatile 1, 4, 661, TRUE
	setmetatile 0, 5, 662, TRUE
	setmetatile 1, 5, 663, TRUE
	end

GoldenrodDeptStoreRoofCheckSaleChangeClerkCallback_Callback::
	goto_if_set FLAG_ENGINE_GOLDENROD_DEPT_STORE_SALE_IS_ON, GoldenrodDeptStoreRoofCheckSaleChangeClerkCallback_ChangeClerk_Callback
	setflag FLAG_GOLDENROD_SALE_OFF
	clearflag FLAG_GOLDENROD_SALE_ON
	end

GoldenrodDeptStoreRoofCheckSaleChangeClerkCallback_ChangeClerk_Callback::
	clearflag FLAG_GOLDENROD_SALE_OFF
	setflag FLAG_GOLDENROD_SALE_ON
	end

GoldenrodDeptStoreRoofClerkScript::
	lock
	@ TODO: pokemart MARTTYPE_ROOFTOP, 0
	closemessage
	releaseall
	end

GoldenrodDeptStoreRoofFisherScript::
	lock
	faceplayer
	message GoldenrodDeptStoreRoofFisherText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 3, DIR_NORTH
	releaseall
	end

GoldenrodDeptStoreRoofFisherText:
	.string "Pardon? Who says\n"
	.string "an adult can't get\l"
	.string "into this?\p"
	.string "I'm going to be\n"
	.string "back every day to\p"
	.string "collect all the\n"
	.string "dolls!$"

GoldenrodDeptStoreRoofSuperNerdScript::
	lock
	message GoldenrodDeptStoreRoofSuperNerdOhWowText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 5, DIR_NORTH
	message GoldenrodDeptStoreRoofSuperNerdQuitBotheringMeText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 5, DIR_EAST
	releaseall
	end

GoldenrodDeptStoreRoofSuperNerdOhWowText:
	.string "Oh, wow!$"

GoldenrodDeptStoreRoofSuperNerdQuitBotheringMeText:
	.string "Will you quit\n"
	.string "bothering me?$"

GoldenrodDeptStoreRoofPokefanFScript_Text_0:
	.string "Whew, I'm tired.\p"
	.string "I sometimes come\n"
	.string "up to the rooftop\p"
	.string "to take a break\n"
	.string "from shopping.$"

GoldenrodDeptStoreRoofTwinScript_Text_0:
	.string "They have bargain\n"
	.string "sales here every\l"
	.string "so often.$"

GoldenrodDeptStoreRoofPokefanMScript_Text_0:
	.string "There's something\n"
	.string "I really want, but\p"
	.string "I don't have the\n"
	.string "necessary cash…\p"
	.string "Maybe I'll sell\n"
	.string "off the BERRIES\l"
	.string "I've collected…$"

GoldenrodDeptStoreRoofTeacherScript_Text_0:
	.string "Oh, everything is\n"
	.string "so cheap!\p"
	.string "I bought so much,\n"
	.string "my PACK's crammed!$"

GoldenrodDeptStoreRoofBugCatcherScript_Text_0:
	.string "My POKéMON always\n"
	.string "get paralyzed or\p"
	.string "poisoned when the\n"
	.string "chips are down…\p"
	.string "So I came to buy\n"
	.string "some FULL HEAL.\p"
	.string "I wonder if\n"
	.string "there's any left?$"

Binoculars1_Text_0:
	.string "These binoculars\n"
	.string "let me see far\p"
	.string "away. Maybe I can\n"
	.string "see my own house.\p"
	.string "Is it the one with\n"
	.string "the green roof?$"

Binoculars2_Text_0:
	.string "Hey! Some trainers\n"
	.string "are battling on\l"
	.string "the road!\p"
	.string "A POKéMON fired a\n"
	.string "flurry of leaves!\p"
	.string "That makes me feel\n"
	.string "like battling\l"
	.string "right now!$"

Binoculars3_Text_0:
	.string "A FISHER caught a\n"
	.string "lot of MAGIKARP…\p"
	.string "They're SPLASHing\n"
	.string "at the same time!\p"
	.string "Look at the water\n"
	.string "going everywhere!$"

PokeDollVendingMachine_Text_0:
	.string "A vending machine\n"
	.string "for POKéMON dolls?\p"
	.string "Insert money, then\n"
	.string "turn the crank…\p"
	.string "But it's almost\n"
	.string "empty…$"
