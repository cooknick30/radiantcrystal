RadioTower_4F_MapScripts::
	.byte 0


RadioTower4FFisherScript::
	msgbox RadioTower4FFisherScript_Text_0, MSGBOX_NPC
	return


RadioTower4FProductionSign::
	msgbox RadioTower4FProductionSign_Text_0, MSGBOX_SIGN
	return


RadioTower4FStudio2Sign::
	msgbox RadioTower4FStudio2Sign_Text_0, MSGBOX_SIGN
	return


RadioTower4FDJMaryScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_PINK_BOW_FROM_MARY, RadioTower4FDJMaryScript_GotPinkBow
	goto_if_set FLAG_CLEARED_RADIO_TOWER, RadioTower4FDJMaryScript_ClearedRockets
	message RadioTower4FDJMaryText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower4FDJMaryScript_GotPinkBow::
	message RadioTower4FDJMaryText_After
	waitmessage
	waitbuttonpress
	goto RadioTower4FDJMaryScript_NoRoom

RadioTower4FDJMaryScript_ClearedRockets::
	message RadioTower4FDJMaryText_ClearedRockets
	waitmessage
	waitbuttonpress
	giveitem ITEM_PINK_BOW, 1
	compare VAR_RESULT, FALSE
	goto_if_eq RadioTower4FDJMaryScript_NoRoom
	message RadioTower4FDJMaryText_GivePinkBow
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_GOT_PINK_BOW_FROM_MARY
	releaseall
	end

RadioTower4FDJMaryText:
	.string "MARY: Why? Why do\n"
	.string "I have to suffer\l"
	.string "through this?\p"
	.string "MEOWTH, help me!$"

RadioTower4FDJMaryText_After:
	.string "MARY: Please tune\n"
	.string "into me on PROF.\p"
	.string "OAK'S POKéMON TALK\n"
	.string "show.$"

RadioTower4FDJMaryScript_NoRoom::
	closemessage
	releaseall
	end

RadioTower4FDJMaryText_ClearedRockets:
	.string "MARY: Oh! You're\n"
	.string "my little savior!\p"
	.string "Will you take this\n"
	.string "as my thanks?$"

RadioTower4FDJMaryText_GivePinkBow:
	.string "MARY: It's just\n"
	.string "right for POKéMON\p"
	.string "that know normal-\n"
	.string "type moves.$"

RadioTower4F_RadioTowerMeowth::
	lock
	message RadioTower4F_RadioTowerMeowthText
	waitmessage
	playmoncry SPECIES_MEOWTH, 0
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower4F_RadioTowerMeowthText:
	.string "MEOWTH: Meowth…$"

RadioTower4F_TrainerGruntM10::
	trainerbattle_single TRAINER_GRUNT_M_10, RadioTower4F_GruntM10SeenText, RadioTower4F_GruntM10BeatenText
	goto RadioTower4F_TrainerGruntM10_Script

RadioTower4F_GruntM10SeenText:
	.string "You plan to rescue\n"
	.string "the DIRECTOR?\p"
	.string "That won't be pos-\n"
	.string "sible because I'm\l"
	.string "going to beat you!$"

RadioTower4F_GruntM10BeatenText:
	.string "No! Unbelievable!$"

RadioTower4F_TrainerGruntM10_Script::
	message RadioTower4F_GruntM10AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower4F_GruntM10AfterBattleText:
	.string "I don't believe\n"
	.string "it! I was beaten!$"

RadioTower4F_TrainerExecutivem2::
	trainerbattle_single TRAINER_EXECUTIVE_M_2, RadioTower4F_Executivem2SeenText, RadioTower4F_Executivem2BeatenText
	goto RadioTower4F_TrainerExecutivem2_Script

RadioTower4F_Executivem2SeenText:
	.string "Stop! I'm known as\n"
	.string "the TEAM ROCKET\l"
	.string "fortress!\p"
	.string "You're not taking\n"
	.string "another step!$"

RadioTower4F_Executivem2BeatenText:
	.string "The fortress came\n"
	.string "down!$"

RadioTower4F_TrainerExecutivem2_Script::
	message RadioTower4F_Executivem2AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower4F_Executivem2AfterBattleText:
	.string "You've earned my\n"
	.string "respect, so here's\l"
	.string "some advice.\p"
	.string "It's not too late.\n"
	.string "You can still turn\l"
	.string "back.$"

RadioTower4F_TrainerGruntF4::
	trainerbattle_single TRAINER_GRUNT_F_4, RadioTower4F_GruntF4SeenText, RadioTower4F_GruntF4BeatenText
	goto RadioTower4F_TrainerGruntF4_Script

RadioTower4F_GruntF4SeenText:
	.string "Don't I think\n"
	.string "POKéMON are cute?\p"
	.string "I'll think my\n"
	.string "POKéMON are cute--\p"
	.string "after they beat\n"
	.string "yours!$"

RadioTower4F_GruntF4BeatenText:
	.string "Oh, no! They're so\n"
	.string "useless!$"

RadioTower4F_TrainerGruntF4_Script::
	message RadioTower4F_GruntF4AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower4F_GruntF4AfterBattleText:
	.string "I love my\n"
	.string "beautiful self!\p"
	.string "Who cares about\n"
	.string "POKéMON?$"

RadioTower4F_TrainerScientistRich::
	trainerbattle_single TRAINER_SCIENTIST_RICH, RadioTower4F_ScientistRichSeenText, RadioTower4F_ScientistRichBeatenText
	goto RadioTower4F_TrainerScientistRich_Script

RadioTower4F_ScientistRichSeenText:
	.string "Most excellent.\p"
	.string "This RADIO TOWER\n"
	.string "will fulfill our\l"
	.string "grand design.$"

RadioTower4F_ScientistRichBeatenText:
	.string "Hmmm…\p"
	.string "All grand plans\n"
	.string "come with snags.$"

RadioTower4F_TrainerScientistRich_Script::
	message RadioTower4F_ScientistRichAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower4F_ScientistRichAfterBattleText:
	.string "Do you honestly\n"
	.string "believe you can\l"
	.string "stop TEAM ROCKET?$"

RadioTower4FFisherScript_Text_0:
	.string "I listened to the\n"
	.string "radio while I was\l"
	.string "at the RUINS.\p"
	.string "I heard a strange\n"
	.string "broadcast there.$"

RadioTower4FProductionSign_Text_0:
	.string "4F PRODUCTION$"

RadioTower4FStudio2Sign_Text_0:
	.string "4F STUDIO 2$"
