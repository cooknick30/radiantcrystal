RuinsOfAlph_KabutoChamber_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, RuinsOfAlphKabutoChamber_SceneGuardResume
	map_script MAP_SCRIPT_ON_LOAD, RuinsOfAlphKabutoChamberHiddenDoorsCallback_Callback
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RuinsOfAlph_KabutoChamber_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

RuinsOfAlph_KabutoChamber_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_TEMP_F, 1, RuinsOfAlphKabutoChamberCheckWallScene_Guarded
	.2byte 0


RuinsOfAlphKabutoChamberReceptionistScript::
	msgbox RuinsOfAlphKabutoChamber_Text_RuinsOfAlphKabutoChamberReceptionistText, MSGBOX_NPC
	return


RuinsOfAlphKabutoChamberAncientReplica::
	msgbox RuinsOfAlphKabutoChamber_Text_RuinsOfAlphKabutoChamberAncientReplicaText, MSGBOX_SIGN
	return


RuinsOfAlphKabutoChamberDescriptionSign::
	msgbox RuinsOfAlphKabutoChamber_Text_RuinsOfAlphKabutoChamberDescriptionText, MSGBOX_SIGN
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

RuinsOfAlphKabutoChamberCheckWallScene_Guard::
	compare VAR_SCENE_RUINS_OF_ALPH_KABUTO_CHAMBER, SCENE_RUINSOFALPHKABUTOCHAMBER_CHECK_WALL
	goto_if_ne RuinsOfAlphKabutoChamberCheckWallScene_Guard_Done
	goto_if_set FLAG_WALL_OPENED_IN_KABUTO_CHAMBER, RuinsOfAlphKabutoChamberCheckWallScene_Guard_On
RuinsOfAlphKabutoChamberCheckWallScene_Guard_Done:
	return
RuinsOfAlphKabutoChamberCheckWallScene_Guard_On:
	setvar VAR_TEMP_F, 1
	return

RuinsOfAlphKabutoChamberCheckWallScene_Guarded::
	setvar VAR_TEMP_F, 0
	goto RuinsOfAlphKabutoChamberCheckWallScene

RuinsOfAlphKabutoChamber_SceneGuardResume::
	call RuinsOfAlphKabutoChamberCheckWallScene_Guard
	return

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
	specialvar VAR_RESULT, Crystal_GetUnownCount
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





RuinsOfAlphKabutoChamberPuzzle::
	lockall
	setvar VAR_RESULT, 0
	special Crystal_UnownPuzzle
	waitstate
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
	call Crystal_EventScript_WarpCheck
	releaseall
	end

RuinsOfAlphKabutoChamberSkyfallTopMovement:
	fly_up
	step_end

RuinsOfAlphKabutoChamberWallPatternLeft::
	lockall
	message RuinsOfAlphKabutoChamberWallPatternLeftText
	waitmessage
	setvar VAR_RESULT, 0
	call Crystal_EventScript_DisplayUnownWords
	closemessage
	releaseall
	end


RuinsOfAlphKabutoChamberWallPatternRight::
	lockall
	goto_if_set FLAG_WALL_OPENED_IN_KABUTO_CHAMBER, RuinsOfAlphKabutoChamberWallPatternRight_WallOpen
	message RuinsOfAlphKabutoChamberWallPatternRightText
	waitmessage
	setvar VAR_RESULT, 0
	call Crystal_EventScript_DisplayUnownWords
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
