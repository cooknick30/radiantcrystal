RadioTower_3F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, RadioTower3FCardKeyShutterCallback_Callback
	.byte 0


RadioTower3FSuperNerdScript::
	msgbox RadioTower3FSuperNerdScript_Text_0, MSGBOX_NPC
	return


RadioTower3FPersonnelSign::
	msgbox RadioTower3FPersonnelSign_Text_0, MSGBOX_SIGN
	return


RadioTower3FPokemonMusicSign::
	msgbox RadioTower3FPokemonMusicSign_Text_0, MSGBOX_SIGN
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

RadioTower3FGymGuideText_Rockets:
	.string "To trainers, POKé-\n"
	.string "MON are their\l"
	.string "beloved partners.\p"
	.string "It's terrible how\n"
	.string "TEAM ROCKET is\p"
	.string "trying to control\n"
	.string "POKéMON.$"

RadioTower3FGymGuideText:
	.string "We run 24 hours a\n"
	.string "day to broadcast\p"
	.string "entertaining pro-\n"
	.string "grams.\p"
	.string "I'll do my best to\n"
	.string "run around the\l"
	.string "clock too!$"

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

RadioTower3FCooltrainerFPleaseSaveDirectorText:
	.string "The TEAM ROCKET\n"
	.string "boss has locked\l"
	.string "himself in.\p"
	.string "But the DIRECTOR\n"
	.string "can open it.\p"
	.string "He's up on the\n"
	.string "fifth floor.\p"
	.string "Please save him!$"

RadioTower3FCooltrainerFYouWereMarvelousText:
	.string "You were simply\n"
	.string "marvelous!$"

RadioTower3FCooltrainerFScript_NoRoom::
	closemessage
	releaseall
	end

RadioTower3FCooltrainerFYoureMyHeroText:
	.string "Thank you!\n"
	.string "You're my hero!\p"
	.string "This is a token of\n"
	.string "my appreciation.$"

RadioTower3FCooltrainerFItsSunnyDayText:
	.string "It's SUNNY DAY.\n"
	.string "It powers up fire-\l"
	.string "type moves for a\l"
	.string "while.$"

RadioTower3FCooltrainerFIsDirectorSafeText:
	.string "Is the DIRECTOR\n"
	.string "safe?$"

RadioTower3F_TrainerGruntM7::
	trainerbattle_single TRAINER_GRUNT_M_7, RadioTower3F_GruntM7SeenText, RadioTower3F_GruntM7BeatenText
	goto RadioTower3F_TrainerGruntM7_Script

RadioTower3F_GruntM7SeenText:
	.string "I've been given\n"
	.string "strict orders.\p"
	.string "I'm to crush any-\n"
	.string "one who challenges\l"
	.string "TEAM ROCKET!$"

RadioTower3F_GruntM7BeatenText:
	.string "What?!$"

RadioTower3F_TrainerGruntM7_Script::
	message RadioTower3F_GruntM7AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower3F_GruntM7AfterBattleText:
	.string "I failed in my\n"
	.string "duties…\p"
	.string "I'll be docked pay\n"
	.string "for this…$"

RadioTower3F_TrainerGruntM8::
	trainerbattle_single TRAINER_GRUNT_M_8, RadioTower3F_GruntM8SeenText, RadioTower3F_GruntM8BeatenText
	goto RadioTower3F_TrainerGruntM8_Script

RadioTower3F_GruntM8SeenText:
	.string "It feels great\n"
	.string "ordering POKéMON\l"
	.string "to commit crimes.$"

RadioTower3F_GruntM8BeatenText:
	.string "You're kidding!$"

RadioTower3F_TrainerGruntM8_Script::
	message RadioTower3F_GruntM8AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower3F_GruntM8AfterBattleText:
	.string "I feel lousy over\n"
	.string "losing!\p"
	.string "Darn it! I hate\n"
	.string "useless POKéMON!$"

RadioTower3F_TrainerGruntM9::
	trainerbattle_single TRAINER_GRUNT_M_9, RadioTower3F_GruntM9SeenText, RadioTower3F_GruntM9BeatenText
	goto RadioTower3F_TrainerGruntM9_Script

RadioTower3F_GruntM9SeenText:
	.string "Why did the shut-\n"
	.string "ter open? Did you\p"
	.string "have something to\n"
	.string "do with this?$"

RadioTower3F_GruntM9BeatenText:
	.string "I'm done for!$"

RadioTower3F_TrainerGruntM9_Script::
	message RadioTower3F_GruntM9AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower3F_GruntM9AfterBattleText:
	.string "What?! You made it\n"
	.string "past our men in\l"
	.string "the UNDERGROUND?\p"
	.string "How could you?$"

RadioTower3F_TrainerScientistMarc::
	trainerbattle_single TRAINER_SCIENTIST_MARC, RadioTower3F_ScientistMarcSeenText, RadioTower3F_ScientistMarcBeatenText
	goto RadioTower3F_TrainerScientistMarc_Script

RadioTower3F_ScientistMarcSeenText:
	.string "An unknown child\n"
	.string "wandering here?\p"
	.string "Who are you?$"

RadioTower3F_ScientistMarcBeatenText:
	.string "Tch! I took you\n"
	.string "too lightly!$"

RadioTower3F_TrainerScientistMarc_Script::
	message RadioTower3F_ScientistMarcAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower3F_ScientistMarcAfterBattleText:
	.string "Bwahahaha…\p"
	.string "I can transmit as\n"
	.string "strong a signal as\l"
	.string "I need from here.$"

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

RadioTower3FCardKeySlotText:
	.string "It's the CARD KEY\n"
	.string "slot.$"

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

RadioTower3F_InsertedTheCardKeyText:
	.string "{PLAYER} inserted\n"
	.string "the CARD KEY.$"

RadioTower3FSuperNerdScript_Text_0:
	.string "We have recordings\n"
	.string "of the cries of\p"
	.string "all POKéMON that\n"
	.string "have been found.\p"
	.string "We must have about\n"
	.string "200 kinds.$"

RadioTower3FPersonnelSign_Text_0:
	.string "3F PERSONNEL$"

RadioTower3FPokemonMusicSign_Text_0:
	.string "POKéMON MUSIC with\n"
	.string "Host DJ BEN$"
