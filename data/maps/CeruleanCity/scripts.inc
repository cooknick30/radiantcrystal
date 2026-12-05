CeruleanCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CeruleanCityFlypointCallback_Callback
	.byte 0


CeruleanCitySuperNerdScript::
	msgbox CeruleanCitySuperNerdScript_Text_0, MSGBOX_NPC
	return


CeruleanCitySign::
	msgbox CeruleanCitySign_Text_0, MSGBOX_SIGN
	return


CeruleanGymSign::
	msgbox CeruleanGymSign_Text_0, MSGBOX_SIGN
	return


CeruleanBikeShopSign::
	msgbox CeruleanBikeShopSign_Text_0, MSGBOX_SIGN
	return


CeruleanPoliceSign::
	msgbox CeruleanPoliceSign_Text_0, MSGBOX_SIGN
	return


CeruleanCapeSign::
	msgbox CeruleanCapeSign_Text_0, MSGBOX_SIGN
	return


CeruleanLockedDoor::
	msgbox CeruleanLockedDoor_Text_0, MSGBOX_SIGN
	return


CeruleanCityPokecenterSign::
	msgbox CeruleanCityPokecenterSign_Text_0, MSGBOX_SIGN
	return


CeruleanCityMartSign::
	msgbox CeruleanCityMartSign_Text_0, MSGBOX_SIGN
	return


CeruleanCityFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_CERULEAN
	end

CeruleanCityCooltrainerMScript::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_MACHINE_PART, CeruleanCityCooltrainerMScript_ReturnedMachinePart
	message CeruleanCityCooltrainerMText1
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeruleanCityCooltrainerMScript_ReturnedMachinePart::
	message CeruleanCityCooltrainerMText2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeruleanCityCooltrainerMText1:
	.string "KANTO's POWER\n"
	.string "PLANT?\p"
	.string "It's near the end\n"
	.string "of ROUTE 9, the\p"
	.string "road that heads\n"
	.string "east from here.\p"
	.string "I think there was\n"
	.string "an accident of\l"
	.string "some sort there.$"

CeruleanCityCooltrainerMText2:
	.string "You're collecting\n"
	.string "every single kind\l"
	.string "of POKéMON?\p"
	.string "That must be quite\n"
	.string "a challenge, but\l"
	.string "it sounds fun too.$"

CeruleanCitySlowbro::
	lock
	message CeruleanCitySlowbroText
	waitmessage
	playmoncry SPECIES_SLOWBRO, 0
	waitbuttonpress
	closemessage
	releaseall
	end

CeruleanCitySlowbroText:
	.string "SLOWBRO: Yarah?$"

CeruleanCityCooltrainerFScript::
	lock
	faceplayer
	message CeruleanCityCooltrainerFText1
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 4, DIR_WEST
	message CeruleanCityCooltrainerFText2
	waitmessage
	waitbuttonpress
	closemessage
	message CeruleanCitySlowbroText
	waitmessage
	playmoncry SPECIES_SLOWBRO, 0
	waitbuttonpress
	closemessage
	message CeruleanCityCooltrainerFText3
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeruleanCityCooltrainerFText1:
	.string "My SLOWBRO and I\n"
	.string "make an awesome\l"
	.string "combination!$"

CeruleanCityCooltrainerFText2:
	.string "SLOWBRO, show me\n"
	.string "your CONFUSION!$"

CeruleanCityCooltrainerFText3:
	.string "…$"

CeruleanCityFisherScript::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_MACHINE_PART, CeruleanCityFisherScript_ReturnedMachinePart
	goto_if_set FLAG_MET_ROCKET_GRUNT_AT_CERULEAN_GYM, CeruleanCityFisherScript_MetCeruleanRocket
	goto CeruleanCityFisherScript_ReturnedMachinePart

CeruleanCityFisherScript_ReturnedMachinePart::
	message CeruleanCityFisherText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeruleanCityFisherScript_MetCeruleanRocket::
	message CeruleanCityFisherRocketTipText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeruleanCityFisherText:
	.string "I'm a huge fan of\n"
	.string "CERULEAN GYM's\l"
	.string "MISTY.$"

CeruleanCityFisherRocketTipText:
	.string "I saw this shady\n"
	.string "guy go off toward\l"
	.string "CERULEAN's CAPE.$"

CeruleanCityYoungsterScript::
	lock
	faceplayer
	message CeruleanCityYoungsterText1
	waitmessage
	waitbuttonpress
	closemessage
	goto_if_unset FLAG_FOUND_BERSERK_GENE_IN_CERULEAN_CITY, CeruleanCityYoungsterScript_BerserkGenePingsItemfinder
	releaseall
	end

CeruleanCityYoungsterText1:
	.string "There used to be a\n"
	.string "cave here that had\p"
	.string "horribly powerful\n"
	.string "POKéMON in it.$"

CeruleanCityYoungsterScript_BerserkGenePingsItemfinder::
	waitse
	playse SE_SELECT
	waitse
	playse SE_SHOP
	waitse
	playse SE_SELECT
	waitse
	playse SE_SHOP
	waitse
	playse SE_SELECT
	waitse
	playse SE_SHOP
	waitse
	playse SE_SELECT
	waitse
	playse SE_SHOP
	waitse
	applymovement 6, Crystal_Movement_EmoteShock
	waitmovement 0
	turnobject 6, DIR_WEST
	message CeruleanCityYoungsterText2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeruleanCityYoungsterText2:
	.string "Ayuh?\p"
	.string "My ITEMFINDER is\n"
	.string "responding…$"

CeruleanCityHiddenBerserkGene::
	lockall
	@ TODO: hiddenitem BERSERK_GENE, EVENT_FOUND_BERSERK_GENE_IN_CERULEAN_CITY

CeruleanCitySuperNerdScript_Text_0:
	.string "The CAPE in the\n"
	.string "north is a good\p"
	.string "place for dates.\n"
	.string "Girls like it!$"

CeruleanCitySign_Text_0:
	.string "CERULEAN CITY\p"
	.string "A Mysterious Blue\n"
	.string "Aura Surrounds It$"

CeruleanGymSign_Text_0:
	.string "CERULEAN CITY\n"
	.string "POKéMON GYM\l"
	.string "LEADER: MISTY\p"
	.string "The Tomboyish\n"
	.string "Mermaid$"

CeruleanBikeShopSign_Text_0:
	.string "There's a notice\n"
	.string "here…\p"
	.string "The BIKE SHOP has\n"
	.string "moved to GOLDENROD\l"
	.string "CITY in JOHTO…$"

CeruleanPoliceSign_Text_0:
	.string "There's a notice\n"
	.string "here…\p"
	.string "Stamp out thievery\n"
	.string "and make the city\p"
	.string "a friendlier, more\n"
	.string "cheerful place!\p"
	.string "CERULEAN POLICE$"

CeruleanCapeSign_Text_0:
	.string "CERULEAN CAPE\n"
	.string "AHEAD$"

CeruleanLockedDoor_Text_0:
	.string "It's locked…$"

CeruleanCityPokecenterSign_Text_0:
	.string "Heal Your POKéMON!\n"
	.string "POKéMON CENTER$"

CeruleanCityMartSign_Text_0:
	.string "For All Your\n"
	.string "POKéMON Needs\p"
	.string "POKéMON MART$"
