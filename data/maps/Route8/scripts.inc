Route8_MapScripts::
	.byte 0


Route8FruitTree::
	setvar VAR_0x8004, 27
	goto Crystal_EventScript_FruitTree
	return


Route8UndergroundPathSign::
	msgbox Route8_Text_Route8UndergroundPathSignText, MSGBOX_SIGN
	return


Route8LockedDoor::
	msgbox Route8_Text_Route8LockedDoorText, MSGBOX_SIGN
	return


Route8_TrainerBikerDwayne::
	trainerbattle_single TRAINER_BIKER_DWAYNE, Route8_BikerDwayneSeenText, Route8_BikerDwayneBeatenText
	goto Route8_TrainerBikerDwayne_Script



Route8_TrainerBikerDwayne_Script::
	message Route8_BikerDwayneAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route8_TrainerBikerHarris::
	trainerbattle_single TRAINER_BIKER_HARRIS, Route8_BikerHarrisSeenText, Route8_BikerHarrisBeatenText
	goto Route8_TrainerBikerHarris_Script



Route8_TrainerBikerHarris_Script::
	message Route8_BikerHarrisAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route8_TrainerBikerZeke::
	trainerbattle_single TRAINER_BIKER_ZEKE, Route8_BikerZekeSeenText, Route8_BikerZekeBeatenText
	goto Route8_TrainerBikerZeke_Script



Route8_TrainerBikerZeke_Script::
	message Route8_BikerZekeAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route8_TrainerSupernerdSam::
	trainerbattle_single TRAINER_SUPER_NERD_SAM, Route8_SupernerdSamSeenText, Route8_SupernerdSamBeatenText
	goto Route8_TrainerSupernerdSam_Script



Route8_TrainerSupernerdSam_Script::
	message Route8_SupernerdSamAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route8_TrainerSupernerdTom::
	trainerbattle_single TRAINER_SUPER_NERD_TOM, Route8_SupernerdTomSeenText, Route8_SupernerdTomBeatenText
	goto Route8_TrainerSupernerdTom_Script



Route8_TrainerSupernerdTom_Script::
	message Route8_SupernerdTomAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
