RuinsOfAlph_KabutoChamber_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, RuinsOfAlphKabutoChamberHiddenDoorsCallback_Callback
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RuinsOfAlph_KabutoChamber_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

RuinsOfAlph_KabutoChamber_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_RUINS_OF_ALPH_KABUTO_CHAMBER, SCENE_RUINSOFALPHKABUTOCHAMBER_CHECK_WALL, RuinsOfAlphKabutoChamberCheckWallScene
	.2byte 0


RuinsOfAlphKabutoChamberReceptionistScript::
	msgbox RuinsOfAlphKabutoChamberReceptionistScript_Text_0, MSGBOX_NPC
	return


RuinsOfAlphKabutoChamberAncientReplica::
	msgbox RuinsOfAlphKabutoChamberAncientReplica_Text_0, MSGBOX_SIGN
	return


RuinsOfAlphKabutoChamberDescriptionSign::
	msgbox RuinsOfAlphKabutoChamberDescriptionSign_Text_0, MSGBOX_SIGN
	return


RuinsOfAlphKabutoChamberCheckWallScene::
	lockall
	goto_if_set FLAG_WALL_OPENED_IN_KABUTO_CHAMBER, RuinsOfAlphKabutoChamberCheckWallScene_OpenWall
	releaseall
	end

RuinsOfAlphKabutoChamberCheckWallScene_OpenWall::
	goto RuinsOfAlphKabutoChamberWallOpenScript

RuinsOfAlphKabutoChamberWallOpenScript::
	delay 60
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 7
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	delay 60
	playse SE_M_STRENGTH
	setmetatile 4, 0, 681, FALSE
	setmetatile 5, 0, 657, TRUE
	setmetatile 4, 1, 649, FALSE
	setmetatile 5, 1, 649, FALSE
	special DrawWholeMapView
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 12
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	setvar VAR_SCENE_RUINS_OF_ALPH_KABUTO_CHAMBER, SCENE_RUINSOFALPHKABUTOCHAMBER_NOOP
	closemessage
	releaseall
	end

RuinsOfAlphKabutoChamberHiddenDoorsCallback_Callback::
	goto_if_set FLAG_WALL_OPENED_IN_KABUTO_CHAMBER, RuinsOfAlphKabutoChamberHiddenDoorsCallback_WallOpen_Callback
	setmetatile 4, 0, 680, TRUE
	setmetatile 5, 0, 657, TRUE
	setmetatile 4, 1, 649, FALSE
	setmetatile 5, 1, 649, FALSE
	goto RuinsOfAlphKabutoChamberHiddenDoorsCallback_WallOpen_Callback

RuinsOfAlphKabutoChamberHiddenDoorsCallback_WallOpen_Callback::
	goto_if_unset FLAG_SOLVED_KABUTO_PUZZLE, RuinsOfAlphKabutoChamberHiddenDoorsCallback_FloorClosed_Callback
	end

RuinsOfAlphKabutoChamberHiddenDoorsCallback_FloorClosed_Callback::
	setmetatile 2, 2, 641, TRUE
	setmetatile 3, 2, 642, TRUE
	setmetatile 2, 3, 643, TRUE
	setmetatile 3, 3, 644, FALSE
	setmetatile 4, 2, 645, TRUE
	setmetatile 5, 2, 641, TRUE
	setmetatile 4, 3, 646, FALSE
	setmetatile 5, 3, 643, TRUE
	end

RuinsOfAlphKabutoChamberScientistScript::
	lock
	faceplayer
	@ TODO: readvar VAR_UNOWNCOUNT
	compare VAR_RESULT, 26
	goto_if_eq RuinsOfAlphKabutoChamberScientistScript_AllUnownCaught
	goto_if_set FLAG_WALL_OPENED_IN_KABUTO_CHAMBER, RuinsOfAlphKabutoChamberScientistScript_WallOpen
	goto_if_unset FLAG_SOLVED_KABUTO_PUZZLE, RuinsOfAlphKabutoChamberScientistScript_PuzzleIncomplete
	message RuinsOfAlphKabutoChamberScientistTremorText
	waitmessage
	waitbuttonpress
	goto RuinsOfAlphKabutoChamberScientistScript_PuzzleIncomplete

RuinsOfAlphKabutoChamberScientistScript_AllUnownCaught::
	message RuinsOfAlphKabutoChamber_RuinsOfAlphResearchCenterScientist1Text_GotAllUnown
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RuinsOfAlphKabutoChamberScientistScript_WallOpen::
	message RuinsOfAlphKabutoChamberScientistHoleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RuinsOfAlphKabutoChamberScientistScript_PuzzleIncomplete::
	message RuinsOfAlphKabutoChamberScientistCrypticText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 2, DIR_NORTH
	releaseall
	end

RuinsOfAlphKabutoChamberScientistTremorText:
	.string "That tremor was\n"
	.string "pretty scary!\p"
	.string "But I'm more\n"
	.string "concerned about\l"
	.string "this wall here…$"

RuinsOfAlphKabutoChamber_RuinsOfAlphResearchCenterScientist1Text_GotAllUnown:
	.string "Our investigation,\n"
	.string "with your help, is\p"
	.string "giving us insight\n"
	.string "into the RUINS.\p"
	.string "The RUINS appear\n"
	.string "to have been built\p"
	.string "as a habitat for\n"
	.string "POKéMON.$"

RuinsOfAlphKabutoChamberScientistHoleText:
	.string "Ah! Here's another\n"
	.string "huge hole!\p"
	.string "It's big enough to\n"
	.string "go through!$"

RuinsOfAlphKabutoChamberScientistCrypticText:
	.string "Recently, strange,\n"
	.string "cryptic patterns\l"
	.string "have appeared.\p"
	.string "It's odd. They\n"
	.string "weren't here a\l"
	.string "little while ago…\p"
	.string "You should take a\n"
	.string "look at the walls.$"

RuinsOfAlphKabutoChamberPuzzle::
	lockall
	setvar VAR_RESULT, 0
	@ TODO: special UnownPuzzle
	closemessage
	compare VAR_RESULT, FALSE
	goto_if_ne RuinsOfAlphKabutoChamberPuzzle_PuzzleComplete
	releaseall
	end

RuinsOfAlphKabutoChamberPuzzle_PuzzleComplete::
	setflag FLAG_RUINS_OF_ALPH_INNER_CHAMBER_TOURISTS
	setflag FLAG_SOLVED_KABUTO_PUZZLE
	setflag FLAG_ENGINE_UNLOCKED_UNOWNS_A_TO_K
	setflag FLAG_RUINS_OF_ALPH_KABUTO_CHAMBER_RECEPTIONIST
	setvar VAR_SCENE_RUINS_OF_ALPH_INNER_CHAMBER, SCENE_RUINSOFALPHINNERCHAMBER_STRANGE_PRESENCE
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 7
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	setmetatile 2, 2, 641, TRUE
	setmetatile 3, 2, 642, TRUE
	setmetatile 2, 3, 643, TRUE
	setmetatile 3, 3, 667, FALSE
	setmetatile 4, 2, 645, TRUE
	setmetatile 5, 2, 641, TRUE
	setmetatile 4, 3, 667, FALSE
	setmetatile 5, 3, 643, TRUE
	special DrawWholeMapView
	playse SE_M_STRENGTH
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 20
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	applymovement OBJ_EVENT_ID_PLAYER, RuinsOfAlphKabutoChamberSkyfallTopMovement
	waitmovement 0
	playse SE_M_TELEPORT
	waitse
	delay 40
	releaseall
	end

RuinsOfAlphKabutoChamberSkyfallTopMovement:
	@ TODO: skyfall_top
	step_end

RuinsOfAlphKabutoChamberWallPatternLeft::
	lockall
	message RuinsOfAlphKabutoChamberWallPatternLeftText
	waitmessage
	setvar VAR_RESULT, 0
	@ TODO: special DisplayUnownWords
	closemessage
	releaseall
	end

RuinsOfAlphKabutoChamberWallPatternLeftText:
	.string "Patterns appeared\n"
	.string "on the walls…$"

RuinsOfAlphKabutoChamberWallPatternRight::
	lockall
	goto_if_set FLAG_WALL_OPENED_IN_KABUTO_CHAMBER, RuinsOfAlphKabutoChamberWallPatternRight_WallOpen
	message RuinsOfAlphKabutoChamberWallPatternRightText
	waitmessage
	setvar VAR_RESULT, 0
	@ TODO: special DisplayUnownWords
	closemessage
	releaseall
	end

RuinsOfAlphKabutoChamberWallPatternRight_WallOpen::
	message RuinsOfAlphKabutoChamberWallHoleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RuinsOfAlphKabutoChamberWallPatternRightText:
	.string "Patterns appeared\n"
	.string "on the walls…$"

RuinsOfAlphKabutoChamberWallHoleText:
	.string "There's a big hole\n"
	.string "in the wall!$"

RuinsOfAlphKabutoChamberReceptionistScript_Text_0:
	.string "Welcome to this\n"
	.string "chamber.\p"
	.string "There are sliding\n"
	.string "panels that depict\p"
	.string "a POKéMON drawn by\n"
	.string "the ancients.\p"
	.string "Slide the panels\n"
	.string "around to form the\l"
	.string "picture.\p"
	.string "To the right is a\n"
	.string "description of the\l"
	.string "POKéMON.\p"
	.string "Scientists in the\n"
	.string "back are examining\p"
	.string "some newly found\n"
	.string "patterns.$"

RuinsOfAlphKabutoChamberAncientReplica_Text_0:
	.string "It's a replica of\n"
	.string "an ancient POKé-\l"
	.string "MON.$"

RuinsOfAlphKabutoChamberDescriptionSign_Text_0:
	.string "A POKéMON that hid\n"
	.string "on the sea floor.\p"
	.string "Eyes on its back\n"
	.string "scanned the area.$"
