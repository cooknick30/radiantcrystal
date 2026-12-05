RuinsOfAlph_ResearchCenter_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RuinsOfAlphResearchCenterScientistCallback_Callback
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RuinsOfAlph_ResearchCenter_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

RuinsOfAlph_ResearchCenter_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_RUINS_OF_ALPH_RESEARCH_CENTER, SCENE_RUINSOFALPHRESEARCHCENTER_GET_UNOWN_DEX, RuinsOfAlphResearchCenterGetUnownDexScene
	.2byte 0


RuinsOfAlphResearchCenterBookshelf::
	msgbox RuinsOfAlphResearchCenterBookshelf_Text_0, MSGBOX_SIGN
	return


RuinsOfAlphResearchCenterGetUnownDexScene::
	lockall
	goto RuinsOfAlphResearchCenterGetUnownDexScript

RuinsOfAlphResearchCenterGetUnownDexScript::
	applymovement 3, RuinsOfAlphResearchCenterApproachesComputerMovement
	waitmovement 0
	playse SE_PC_ON
	delay 120
	playse SE_SELECT
	delay 60
	playse SE_SELECT
	delay 60
	playse SE_SHOP
	delay 60
	turnobject 3, DIR_SOUTH
	message RuinsOfAlphResearchCenterModifiedDexText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 3, RuinsOfAlphResearchCenterApproachesPlayerMovement
	waitmovement 0
	message RuinsOfAlphResearchCenterDexUpgradedText
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	setflag FLAG_ENGINE_UNOWN_DEX
	message RuinsOfAlphResearchCenterScientist3Text
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 3, RuinsOfAlphResearchCenterLeavesPlayerMovement
	waitmovement 0
	setvar VAR_SCENE_RUINS_OF_ALPH_RESEARCH_CENTER, SCENE_RUINSOFALPHRESEARCHCENTER_NOOP
	fadedefaultbgm
	releaseall
	end

RuinsOfAlphResearchCenterApproachesComputerMovement:
	walk_up
	walk_up
	walk_left
	face_up
	step_end

RuinsOfAlphResearchCenterModifiedDexText:
	.string "Done!\p"
	.string "I modified your\n"
	.string "POKéDEX.\p"
	.string "I added an\n"
	.string "optional POKéDEX\p"
	.string "to store UNOWN\n"
	.string "data.\p"
	.string "It records them in\n"
	.string "the sequence that\l"
	.string "they were caught.$"

RuinsOfAlphResearchCenterApproachesPlayerMovement:
	walk_down
	step_end

RuinsOfAlphResearchCenterDexUpgradedText:
	.string "{PLAYER}'s POKéDEX\n"
	.string "was upgraded.$"

RuinsOfAlphResearchCenterScientist3Text:
	.string "The UNOWN you\n"
	.string "catch will all be\l"
	.string "recorded.\p"
	.string "Check to see how\n"
	.string "many kinds exist.$"

RuinsOfAlphResearchCenterLeavesPlayerMovement:
	walk_up
	step_end

RuinsOfAlphResearchCenterScientistCallback_Callback::
	copyvar VAR_RESULT, VAR_SCENE_RUINS_OF_ALPH_RESEARCH_CENTER
	compare VAR_RESULT, SCENE_RUINSOFALPHRESEARCHCENTER_GET_UNOWN_DEX
	goto_if_eq RuinsOfAlphResearchCenterScientistCallback_ShowScientist_Callback
	end

RuinsOfAlphResearchCenterScientistCallback_ShowScientist_Callback::
	setobjectxyperm 3, 3, 7
	clearflag FLAG_RUINS_OF_ALPH_RESEARCH_CENTER_SCIENTIST
	end

RuinsOfAlphResearchCenterScientist1Script::
	lock
	faceplayer
	@ TODO: readvar VAR_UNOWNCOUNT
	compare VAR_RESULT, 26
	goto_if_eq RuinsOfAlphResearchCenterScientist1Script_GotAllUnown
	goto_if_set FLAG_ENGINE_UNOWN_DEX, RuinsOfAlphResearchCenterScientist1Script_GotUnownDex
	goto_if_set FLAG_MADE_UNOWN_APPEAR_IN_RUINS, RuinsOfAlphResearchCenterScientist1Script_UnownAppeared
	message RuinsOfAlphResearchCenterScientist1Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RuinsOfAlphResearchCenterScientist1Script_GotAllUnown::
	message RuinsOfAlphResearchCenterScientist1Text_GotAllUnown
	waitmessage
	waitbuttonpress
	closemessage
	clearflag FLAG_RUINS_OF_ALPH_OUTSIDE_TOURIST_YOUNGSTERS
	releaseall
	end

RuinsOfAlphResearchCenterScientist1Script_GotUnownDex::
	message RuinsOfAlphResearchCenterScientist1Text_GotUnownDex
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RuinsOfAlphResearchCenterScientist1Script_UnownAppeared::
	message RuinsOfAlphResearchCenterScientist1Text_UnownAppeared
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RuinsOfAlphResearchCenterScientist1Text:
	.string "The RUINS are\n"
	.string "about 1500 years\l"
	.string "old.\p"
	.string "But it's not known\n"
	.string "why they were\l"
	.string "built--or by whom.$"

RuinsOfAlphResearchCenterScientist1Text_GotAllUnown:
	.string "Our investigation,\n"
	.string "with your help, is\p"
	.string "giving us insight\n"
	.string "into the RUINS.\p"
	.string "The RUINS appear\n"
	.string "to have been built\p"
	.string "as a habitat for\n"
	.string "POKéMON.$"

RuinsOfAlphResearchCenterScientist1Text_GotUnownDex:
	.string "I wonder how many\n"
	.string "kinds of POKéMON\l"
	.string "are in the RUINS?$"

RuinsOfAlphResearchCenterScientist1Text_UnownAppeared:
	.string "POKéMON appeared\n"
	.string "in the RUINS?\p"
	.string "That's incredible\n"
	.string "news!\p"
	.string "We'll need to\n"
	.string "investigate this.$"

RuinsOfAlphResearchCenterScientist2Script::
	lock
	faceplayer
	@ TODO: readvar VAR_UNOWNCOUNT
	compare VAR_RESULT, 26
	goto_if_eq RuinsOfAlphResearchCenterScientist2Script_GotAllUnown
	goto_if_set FLAG_MADE_UNOWN_APPEAR_IN_RUINS, RuinsOfAlphResearchCenterScientist2Script_UnownAppeared
	message RuinsOfAlphResearchCenterScientist2Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RuinsOfAlphResearchCenterScientist2Script_GotAllUnown::
	message RuinsOfAlphResearchCenterScientist2Text_GotAllUnown
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RuinsOfAlphResearchCenterScientist2Script_UnownAppeared::
	message RuinsOfAlphResearchCenterScientist2Text_UnownAppeared
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RuinsOfAlphResearchCenterScientist2Text:
	.string "There are odd pat-\n"
	.string "terns drawn on the\p"
	.string "walls of the\n"
	.string "RUINS.\p"
	.string "They must be the\n"
	.string "keys for unravel-\l"
	.string "ing the mystery\l"
	.string "of the RUINS.$"

RuinsOfAlphResearchCenterScientist2Text_GotAllUnown:
	.string "Why did those\n"
	.string "ancient patterns\p"
	.string "appear on the wall\n"
	.string "now?\p"
	.string "The mystery\n"
	.string "deepens…$"

RuinsOfAlphResearchCenterScientist2Text_UnownAppeared:
	.string "The strange POKé-\n"
	.string "MON you saw in the\l"
	.string "RUINS?\p"
	.string "They appear to be\n"
	.string "very much like the\p"
	.string "drawings on the\n"
	.string "walls there.\p"
	.string "Hmm…\p"
	.string "That must mean\n"
	.string "there are many\l"
	.string "kinds of them…$"

RuinsOfAlphResearchCenterScientist3Script::
	lock
	faceplayer
	@ TODO: readvar VAR_UNOWNCOUNT
	compare VAR_RESULT, 26
	goto_if_eq RuinsOfAlphResearchCenterScientist3Script_PrinterAvailable
	message RuinsOfAlphResearchCenterScientist3Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RuinsOfAlphResearchCenterScientist3Script_PrinterAvailable::
	message RuinsOfAlphResearchCenterScientist3_PrinterAvailable
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RuinsOfAlphResearchCenterScientist3_PrinterAvailable:
	.string "You caught all the\n"
	.string "UNOWN variations?\p"
	.string "That's a great\n"
	.string "achievement!\p"
	.string "I've set up the\n"
	.string "printer here for\l"
	.string "handling UNOWN.\p"
	.string "Feel free to use\n"
	.string "it anytime.$"

RuinsOfAlphResearchCenterComputer::
	lockall
	goto_if_set FLAG_RUINS_OF_ALPH_RESEARCH_CENTER_SCIENTIST, RuinsOfAlphResearchCenterComputer_SkipChecking
	@ TODO: readvar VAR_UNOWNCOUNT
	compare VAR_RESULT, 26
	goto_if_eq RuinsOfAlphResearchCenterComputer_GotAllUnown
	goto RuinsOfAlphResearchCenterComputer_SkipChecking

RuinsOfAlphResearchCenterComputer_SkipChecking::
	message RuinsOfAlphResearchCenterComputerText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RuinsOfAlphResearchCenterComputer_GotAllUnown::
	message RuinsOfAlphResearchCenterComputerText_GotAllUnown
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RuinsOfAlphResearchCenterComputerText:
	.string "RUINS OF ALPH\p"
	.string "Exploration\n"
	.string "Year 10$"

RuinsOfAlphResearchCenterComputerText_GotAllUnown:
	.string "Mystery POKéMON\n"
	.string "Name: UNOWN\p"
	.string "A total of 26\n"
	.string "kinds found.$"

RuinsOfAlphResearchCenterPrinter::
	lockall
	goto_if_set FLAG_RUINS_OF_ALPH_RESEARCH_CENTER_SCIENTIST, RuinsOfAlphResearchCenterPrinter_SkipChecking
	@ TODO: readvar VAR_UNOWNCOUNT
	compare VAR_RESULT, 26
	goto_if_eq RuinsOfAlphResearchCenterPrinter_PrinterAvailable
	goto RuinsOfAlphResearchCenterPrinter_SkipChecking

RuinsOfAlphResearchCenterPrinter_SkipChecking::
	message RuinsOfAlphResearchCenterPrinterText_DoesntWork
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RuinsOfAlphResearchCenterPrinter_PrinterAvailable::
	message RuinsOfAlphResearchCenterUnownPrinterText
	waitmessage
	waitbuttonpress
	@ TODO: special UnownPrinter
	closemessage
	releaseall
	end

RuinsOfAlphResearchCenterPrinterText_DoesntWork:
	.string "This doesn't seem\n"
	.string "to work yet.$"

RuinsOfAlphResearchCenterUnownPrinterText:
	.string "UNOWN may be\n"
	.string "printed out.$"

RuinsOfAlphResearchCenterBookshelf_Text_0:
	.string "There are many\n"
	.string "academic books.\p"
	.string "Ancient Ruins…\n"
	.string "Mysteries of the\l"
	.string "Ancients…$"
