Route8_MapScripts::
	.byte 0


Route8UndergroundPathSign::
	msgbox Route8UndergroundPathSign_Text_0, MSGBOX_SIGN
	return


Route8LockedDoor::
	msgbox Route8LockedDoor_Text_0, MSGBOX_SIGN
	return


Route8_TrainerBikerDwayne::
	trainerbattle_single TRAINER_BIKER_DWAYNE, Route8_BikerDwayneSeenText, Route8_BikerDwayneBeatenText
	goto Route8_TrainerBikerDwayne_Script

Route8_BikerDwayneSeenText:
	.string "We're the KANTO\n"
	.string "POKéMON FEDERATION\l"
	.string "trainer group.\p"
	.string "We'll drive you\n"
	.string "under our wheels!$"

Route8_BikerDwayneBeatenText:
	.string "S-sorry!$"

Route8_TrainerBikerDwayne_Script::
	message Route8_BikerDwayneAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route8_BikerDwayneAfterBattleText:
	.string "The KANTO POKéMON\n"
	.string "FEDERATION will\l"
	.string "never fall!$"

Route8_TrainerBikerHarris::
	trainerbattle_single TRAINER_BIKER_HARRIS, Route8_BikerHarrisSeenText, Route8_BikerHarrisBeatenText
	goto Route8_TrainerBikerHarris_Script

Route8_BikerHarrisSeenText:
	.string "The cops shut down\n"
	.string "our UNDERGROUND\p"
	.string "PATH! That really\n"
	.string "fries me!$"

Route8_BikerHarrisBeatenText:
	.string "F-forgive me!$"

Route8_TrainerBikerHarris_Script::
	message Route8_BikerHarrisAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route8_BikerHarrisAfterBattleText:
	.string "Wiped out by some\n"
	.string "punk from JOHTO…$"

Route8_TrainerBikerZeke::
	trainerbattle_single TRAINER_BIKER_ZEKE, Route8_BikerZekeSeenText, Route8_BikerZekeBeatenText
	goto Route8_TrainerBikerZeke_Script

Route8_BikerZekeSeenText:
	.string "We're the KANTO\n"
	.string "POKéMON FEDERA-\l"
	.string "TION!\l"
	.string "Right on!$"

Route8_BikerZekeBeatenText:
	.string "Yikes! Sorry!$"

Route8_TrainerBikerZeke_Script::
	message Route8_BikerZekeAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route8_BikerZekeAfterBattleText:
	.string "We'll try not to\n"
	.string "disturb anyone\l"
	.string "from now on…$"

Route8_TrainerSupernerdSam::
	trainerbattle_single TRAINER_SUPER_NERD_SAM, Route8_SupernerdSamSeenText, Route8_SupernerdSamBeatenText
	goto Route8_TrainerSupernerdSam_Script

Route8_SupernerdSamSeenText:
	.string "How does the MAG-\n"
	.string "NET TRAIN work?$"

Route8_SupernerdSamBeatenText:
	.string "I just want to see\n"
	.string "the MAGNET TRAIN…$"

Route8_TrainerSupernerdSam_Script::
	message Route8_SupernerdSamAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route8_SupernerdSamAfterBattleText:
	.string "The power of mag-\n"
	.string "nets is awesome!$"

Route8_TrainerSupernerdTom::
	trainerbattle_single TRAINER_SUPER_NERD_TOM, Route8_SupernerdTomSeenText, Route8_SupernerdTomBeatenText
	goto Route8_TrainerSupernerdTom_Script

Route8_SupernerdTomSeenText:
	.string "Hm… You've got\n"
	.string "many GYM BADGES.$"

Route8_SupernerdTomBeatenText:
	.string "Just as I thought…\n"
	.string "You're tough!$"

Route8_TrainerSupernerdTom_Script::
	message Route8_SupernerdTomAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route8_SupernerdTomAfterBattleText:
	.string "GYM BADGES give\n"
	.string "you advantages in\l"
	.string "battles.$"

Route8UndergroundPathSign_Text_0:
	.string "The flyer's torn.\p"
	.string "It's impossible to\n"
	.string "read…$"

Route8LockedDoor_Text_0:
	.string "It's locked…$"
