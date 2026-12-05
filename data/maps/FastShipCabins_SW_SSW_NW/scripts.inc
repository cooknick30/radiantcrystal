FastShipCabins_SW_SSW_NW_MapScripts::
	.byte 0


FastShipCabins_SW_SSW_NW_TrainerFirebreatherLyle::
	trainerbattle_single TRAINER_FIREBREATHER_LYLE, FastShipCabins_SW_SSW_NW_FirebreatherLyleSeenText, FastShipCabins_SW_SSW_NW_FirebreatherLyleBeatenText
	goto FastShipCabins_SW_SSW_NW_TrainerFirebreatherLyle_Script

FastShipCabins_SW_SSW_NW_FirebreatherLyleSeenText:
	.string "I'm going to KANTO\n"
	.string "to put on fire-\l"
	.string "breathing shows!$"

FastShipCabins_SW_SSW_NW_FirebreatherLyleBeatenText:
	.string "Fizzle… The\n"
	.string "flame's tiny…$"

FastShipCabins_SW_SSW_NW_TrainerFirebreatherLyle_Script::
	message FastShipCabins_SW_SSW_NW_FirebreatherLyleAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipCabins_SW_SSW_NW_FirebreatherLyleAfterBattleText:
	.string "I guess fire is\n"
	.string "weak on the sea.\p"
	.string "It doesn't matter?\n"
	.string "Really?$"

FastShipCabins_SW_SSW_NW_TrainerBugCatcherKen::
	trainerbattle_single TRAINER_BUG_CATCHER_KEN, FastShipCabins_SW_SSW_NW_BugCatcherKenSeenText, FastShipCabins_SW_SSW_NW_BugCatcherKenBeatenText
	goto FastShipCabins_SW_SSW_NW_TrainerBugCatcherKen_Script

FastShipCabins_SW_SSW_NW_BugCatcherKenSeenText:
	.string "I'm visiting my\n"
	.string "grandma to catch\l"
	.string "me some bugs!$"

FastShipCabins_SW_SSW_NW_BugCatcherKenBeatenText:
	.string "Ooh, wow.\n"
	.string "You're tough!$"

FastShipCabins_SW_SSW_NW_TrainerBugCatcherKen_Script::
	message FastShipCabins_SW_SSW_NW_BugCatcherKenAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipCabins_SW_SSW_NW_BugCatcherKenAfterBattleText:
	.string "You can find lots\n"
	.string "of POKéMON in the\l"
	.string "trees of JOHTO!$"

FastShipCabins_SW_SSW_NW_TrainerBeautyCassie::
	trainerbattle_single TRAINER_BEAUTY_CASSIE, FastShipCabins_SW_SSW_NW_BeautyCassieSeenText, FastShipCabins_SW_SSW_NW_BeautyCassieBeatenText
	goto FastShipCabins_SW_SSW_NW_TrainerBeautyCassie_Script

FastShipCabins_SW_SSW_NW_BeautyCassieSeenText:
	.string "I'm trying to\n"
	.string "forget my woes.\l"
	.string "Let's battle!$"

FastShipCabins_SW_SSW_NW_BeautyCassieBeatenText:
	.string "My heart weeps…$"

FastShipCabins_SW_SSW_NW_TrainerBeautyCassie_Script::
	message FastShipCabins_SW_SSW_NW_BeautyCassieAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipCabins_SW_SSW_NW_BeautyCassieAfterBattleText:
	.string "A voyage is best\n"
	.string "for getting over\l"
	.string "a broken heart.\p"
	.string "But a FAST SHIP\n"
	.string "trip is too short\l"
	.string "for grieving.$"

FastShipCabins_SW_SSW_NW_TrainerGuitaristClyde::
	trainerbattle_single TRAINER_GUITARIST_CLYDE, FastShipCabins_SW_SSW_NW_GuitaristClydeSeenText, FastShipCabins_SW_SSW_NW_GuitaristClydeBeatenText
	goto FastShipCabins_SW_SSW_NW_TrainerGuitaristClyde_Script

FastShipCabins_SW_SSW_NW_GuitaristClydeSeenText:
	.string "I'm going to audi-\n"
	.string "tion my songs at\p"
	.string "GOLDENROD's RADIO\n"
	.string "STATION.$"

FastShipCabins_SW_SSW_NW_GuitaristClydeBeatenText:
	.string "Yowza!\n"
	.string "Total distortion!$"

FastShipCabins_SW_SSW_NW_TrainerGuitaristClyde_Script::
	@ TODO(link): special CheckMobileAdapterStatusSpecial
	compare VAR_RESULT, FALSE
	goto_if_ne FastShipCabins_SW_SSW_NW_TrainerGuitaristClyde_mobile
	message FastShipCabins_SW_SSW_NW_GuitaristClydeAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipCabins_SW_SSW_NW_TrainerGuitaristClyde_mobile::
	message FastShipCabins_SW_SSW_NW_GuitaristClydeAfterBattleMobileText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipCabins_SW_SSW_NW_GuitaristClydeAfterBattleText:
	.string "Speaking of the\n"
	.string "RADIO STATION,\p"
	.string "what's this week's\n"
	.string "lucky number?$"

FastShipCabins_SW_SSW_NW_GuitaristClydeAfterBattleMobileText:
	.string "I was going to\n"
	.string "make my debut at\l"
	.string "the BATTLE TOWER…\p"
	.string "I should go back\n"
	.string "to VERMILION and\l"
	.string "redo my training…$"

FastShipCabins_SW_SSW_NW_FastShipBed::
	lockall
	message FastShipCabins_SW_SSW_NW_FastShipBedText1
	waitmessage
	waitbuttonpress
	closemessage
	fadescreen FADE_TO_BLACK
	@ TODO: special StubbedTrainerRankings_Healings
	special HealPlayerParty
	playbgm MUS_HEAL, FALSE
	delay 120
	fadedefaultbgm
	fadescreen FADE_FROM_BLACK
	message FastShipCabins_SW_SSW_NW_FastShipBedText2
	waitmessage
	waitbuttonpress
	closemessage
	goto_if_set FLAG_FAST_SHIP_HAS_ARRIVED, FastShipCabins_SW_SSW_NW_FastShipBed_AlreadyArrived
	goto_if_set FLAG_FAST_SHIP_FOUND_GIRL, FastShipCabins_SW_SSW_NW_FastShipBed_CanArrive
	goto_if_set FLAG_FAST_SHIP_FIRST_TIME, FastShipCabins_SW_SSW_NW_FastShipBed_CanArrive
	goto FastShipCabins_SW_SSW_NW_FastShipBed_AlreadyArrived

FastShipCabins_SW_SSW_NW_FastShipBedText1:
	.string "A comfy bed!\n"
	.string "Time to sleep…$"

FastShipCabins_SW_SSW_NW_FastShipBedText2:
	.string "Ah, refreshed and\n"
	.string "restored!$"

FastShipCabins_SW_SSW_NW_FastShipBed_AlreadyArrived::
	releaseall
	end

FastShipCabins_SW_SSW_NW_FastShipBed_CanArrive::
	playse SE_DING_DONG
	delay 60
	goto_if_set FLAG_FAST_SHIP_DESTINATION_OLIVINE, FastShipCabins_SW_SSW_NW_FastShipBed_ArrivedOlivine
	message FastShipCabins_SW_SSW_NW_FastShipArrivedVermilionText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_FAST_SHIP_HAS_ARRIVED
	releaseall
	end

FastShipCabins_SW_SSW_NW_FastShipBed_ArrivedOlivine::
	message FastShipCabins_SW_SSW_NW_FastShipArrivedOlivineText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_FAST_SHIP_HAS_ARRIVED
	releaseall
	end

FastShipCabins_SW_SSW_NW_FastShipArrivedVermilionText:
	.string "FAST SHIP S.S.AQUA\n"
	.string "has arrived in\l"
	.string "VERMILION CITY.$"

FastShipCabins_SW_SSW_NW_FastShipArrivedOlivineText:
	.string "FAST SHIP S.S.AQUA\n"
	.string "has arrived in\l"
	.string "OLIVINE CITY.$"

FastShipCabins_SW_SSW_NW_FastShipCabinsNorthwestCabinTrashcan::
	lockall
	goto Crystal_Std_TrashCanScript
