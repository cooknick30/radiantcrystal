RadioTower_3F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, RadioTower3FCardKeyShutterCallback_Callback
	.byte 0


RadioTower3FSuperNerdScript::
	msgbox RadioTower3F_Text_RadioTower3FSuperNerdText, MSGBOX_NPC
	return


RadioTower3FPersonnelSign::
	msgbox RadioTower3F_Text_RadioTower3FPersonnelSignText, MSGBOX_SIGN
	return


RadioTower3FPokemonMusicSign::
	msgbox RadioTower3F_Text_RadioTower3FPokemonMusicSignText, MSGBOX_SIGN
	return


RadioTower3FCardKeyShutterCallback_Callback::
	goto_if_set FLAG_USED_THE_CARD_KEY_IN_THE_RADIO_TOWER, RadioTower3FCardKeyShutterCallback_Change_Callback
	end

RadioTower3FCardKeyShutterCallback_Change_Callback::
	setmetatile 14, 2, 687, TRUE
	setmetatile 15, 2, 642, TRUE
	setmetatile 14, 3, 689, FALSE
	setmetatile 15, 3, 641, FALSE
	setmetatile 14, 4, 641, FALSE
	setmetatile 15, 4, 641, FALSE
	setmetatile 14, 5, 641, FALSE
	setmetatile 15, 5, 641, FALSE
	end

RadioTower3FGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_CLEARED_RADIO_TOWER, RadioTower3FGymGuideScript_NoRockets
	message RadioTower3FGymGuideText_Rockets
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower3FGymGuideScript_NoRockets::
	message RadioTower3FGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



RadioTower3FCooltrainerFScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_SUNNY_DAY_FROM_RADIO_TOWER, RadioTower3FCooltrainerFScript_GotSunnyDay
	goto_if_set FLAG_CLEARED_RADIO_TOWER, RadioTower3FCooltrainerFScript_NoRockets
	goto_if_set FLAG_USED_THE_CARD_KEY_IN_THE_RADIO_TOWER, RadioTower3FCooltrainerFScript_UsedCardKey
	message RadioTower3FCooltrainerFPleaseSaveDirectorText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower3FCooltrainerFScript_GotSunnyDay::
	message RadioTower3FCooltrainerFYouWereMarvelousText
	waitmessage
	waitbuttonpress
	goto RadioTower3FCooltrainerFScript_NoRoom

RadioTower3FCooltrainerFScript_NoRockets::
	message RadioTower3FCooltrainerFYoureMyHeroText
	waitmessage
	waitbuttonpress
	giveitem ITEM_TM11_SUNNY_DAY, 1
	compare VAR_RESULT, FALSE
	goto_if_eq RadioTower3FCooltrainerFScript_NoRoom
	message RadioTower3FCooltrainerFItsSunnyDayText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_GOT_SUNNY_DAY_FROM_RADIO_TOWER
	releaseall
	end

RadioTower3FCooltrainerFScript_UsedCardKey::
	message RadioTower3FCooltrainerFIsDirectorSafeText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



RadioTower3FCooltrainerFScript_NoRoom::
	closemessage
	releaseall
	end




RadioTower3F_TrainerGruntM7::
	trainerbattle_single TRAINER_GRUNT_M_7, RadioTower3F_GruntM7SeenText, RadioTower3F_GruntM7BeatenText
	goto RadioTower3F_TrainerGruntM7_Script



RadioTower3F_TrainerGruntM7_Script::
	message RadioTower3F_GruntM7AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


RadioTower3F_TrainerGruntM8::
	trainerbattle_single TRAINER_GRUNT_M_8, RadioTower3F_GruntM8SeenText, RadioTower3F_GruntM8BeatenText
	goto RadioTower3F_TrainerGruntM8_Script



RadioTower3F_TrainerGruntM8_Script::
	message RadioTower3F_GruntM8AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


RadioTower3F_TrainerGruntM9::
	trainerbattle_single TRAINER_GRUNT_M_9, RadioTower3F_GruntM9SeenText, RadioTower3F_GruntM9BeatenText
	goto RadioTower3F_TrainerGruntM9_Script



RadioTower3F_TrainerGruntM9_Script::
	message RadioTower3F_GruntM9AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


RadioTower3F_TrainerScientistMarc::
	trainerbattle_single TRAINER_SCIENTIST_MARC, RadioTower3F_ScientistMarcSeenText, RadioTower3F_ScientistMarcBeatenText
	goto RadioTower3F_TrainerScientistMarc_Script



RadioTower3F_TrainerScientistMarc_Script::
	message RadioTower3F_ScientistMarcAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


RadioTower3F_CardKeySlotScript::
	lockall
	message RadioTower3FCardKeySlotText
	waitmessage
	waitbuttonpress
	goto_if_set FLAG_USED_THE_CARD_KEY_IN_THE_RADIO_TOWER, RadioTower3F_CardKeySlotScript_UsedCardKey
	checkitem ITEM_CARD_KEY, 1
	compare VAR_RESULT, FALSE
	goto_if_ne RadioTower3F_CardKeySlotScript_HaveCardKey
	goto RadioTower3F_CardKeySlotScript_UsedCardKey


RadioTower3F_CardKeySlotScript_UsedCardKey::
	closemessage
	releaseall
	end

RadioTower3F_CardKeySlotScript_HaveCardKey::
	message RadioTower3F_InsertedTheCardKeyText
	waitmessage
	waitbuttonpress
	setflag FLAG_USED_THE_CARD_KEY_IN_THE_RADIO_TOWER
	playse SE_DOOR
	setmetatile 14, 2, 687, TRUE
	setmetatile 15, 2, 642, TRUE
	setmetatile 14, 3, 689, FALSE
	setmetatile 15, 3, 641, FALSE
	setmetatile 14, 4, 641, FALSE
	setmetatile 15, 4, 641, FALSE
	setmetatile 14, 5, 641, FALSE
	setmetatile 15, 5, 641, FALSE
	special DrawWholeMapView
	closemessage
	waitse
	releaseall
	end
