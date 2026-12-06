RuinsOfAlph_HoOhChamber_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, RuinsOfAlphHoOhChamber_SceneGuardResume
	map_script MAP_SCRIPT_ON_LOAD, RuinsOfAlphHoOhChamberHiddenDoorsCallback_Callback
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RuinsOfAlph_HoOhChamber_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

RuinsOfAlph_HoOhChamber_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_TEMP_F, 1, RuinsOfAlphHoOhChamberCheckWallScene_Guarded
	.2byte 0


RuinsOfAlphHoOhChamberAncientReplica::
	msgbox RuinsOfAlphHoOhChamber_Text_RuinsOfAlphHoOhChamberAncientReplicaText, MSGBOX_SIGN
	return


RuinsOfAlphHoOhChamberDescriptionSign::
	msgbox RuinsOfAlphHoOhChamber_Text_RuinsOfAlphHoOhChamberDescriptionText, MSGBOX_SIGN
	return


RuinsOfAlphHoOhChamberCheckWallScene::
	lockall
	special Crystal_HoOhChamber
	goto_if_set FLAG_WALL_OPENED_IN_HO_OH_CHAMBER, RuinsOfAlphHoOhChamberCheckWallScene_OpenWall
	releaseall
	end

RuinsOfAlphHoOhChamberCheckWallScene_OpenWall::
	goto RuinsOfAlphHoOhChamberWallOpenScript

RuinsOfAlphHoOhChamberWallOpenScript::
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
	setvar VAR_SCENE_RUINS_OF_ALPH_HO_OH_CHAMBER, SCENE_RUINSOFALPHHOOHCHAMBER_NOOP
	closemessage
	releaseall
	end

RuinsOfAlphHoOhChamberCheckWallScene_Guard::
	special Crystal_HoOhChamber
	compare VAR_SCENE_RUINS_OF_ALPH_HO_OH_CHAMBER, SCENE_RUINSOFALPHHOOHCHAMBER_CHECK_WALL
	goto_if_ne RuinsOfAlphHoOhChamberCheckWallScene_Guard_Done
	goto_if_set FLAG_WALL_OPENED_IN_HO_OH_CHAMBER, RuinsOfAlphHoOhChamberCheckWallScene_Guard_On
RuinsOfAlphHoOhChamberCheckWallScene_Guard_Done:
	return
RuinsOfAlphHoOhChamberCheckWallScene_Guard_On:
	setvar VAR_TEMP_F, 1
	return

RuinsOfAlphHoOhChamberCheckWallScene_Guarded::
	setvar VAR_TEMP_F, 0
	goto RuinsOfAlphHoOhChamberCheckWallScene

RuinsOfAlphHoOhChamber_SceneGuardResume::
	call RuinsOfAlphHoOhChamberCheckWallScene_Guard
	return

RuinsOfAlphHoOhChamberHiddenDoorsCallback_Callback::
	goto_if_set FLAG_WALL_OPENED_IN_HO_OH_CHAMBER, RuinsOfAlphHoOhChamberHiddenDoorsCallback_WallOpen_Callback
	setmetatile 4, 0, 680, TRUE
	setmetatile 5, 0, 657, TRUE
	setmetatile 4, 1, 649, FALSE
	setmetatile 5, 1, 649, FALSE
	goto RuinsOfAlphHoOhChamberHiddenDoorsCallback_WallOpen_Callback

RuinsOfAlphHoOhChamberHiddenDoorsCallback_WallOpen_Callback::
	goto_if_unset FLAG_SOLVED_HO_OH_PUZZLE, RuinsOfAlphHoOhChamberHiddenDoorsCallback_FloorClosed_Callback
	end

RuinsOfAlphHoOhChamberHiddenDoorsCallback_FloorClosed_Callback::
	setmetatile 2, 2, 641, TRUE
	setmetatile 3, 2, 642, TRUE
	setmetatile 2, 3, 643, TRUE
	setmetatile 3, 3, 644, FALSE
	setmetatile 4, 2, 645, TRUE
	setmetatile 5, 2, 641, TRUE
	setmetatile 4, 3, 646, FALSE
	setmetatile 5, 3, 643, TRUE
	end

RuinsOfAlphHoOhChamberPuzzle::
	lockall
	setvar VAR_RESULT, 3
	special Crystal_UnownPuzzle
	waitstate
	closemessage
	compare VAR_RESULT, FALSE
	goto_if_ne RuinsOfAlphHoOhChamberPuzzle_PuzzleComplete
	releaseall
	end

RuinsOfAlphHoOhChamberPuzzle_PuzzleComplete::
	setflag FLAG_RUINS_OF_ALPH_INNER_CHAMBER_TOURISTS
	setflag FLAG_SOLVED_HO_OH_PUZZLE
	setflag FLAG_ENGINE_UNLOCKED_UNOWNS_X_TO_Z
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
	applymovement OBJ_EVENT_ID_PLAYER, RuinsOfAlphHoOhChamberSkyfallTopMovement
	waitmovement 0
	playse SE_M_TELEPORT
	waitse
	delay 40
	call Crystal_EventScript_WarpCheck
	releaseall
	end

RuinsOfAlphHoOhChamberSkyfallTopMovement:
	fly_up
	step_end

RuinsOfAlphHoOhChamberWallPatternLeft::
	lockall
	message RuinsOfAlphHoOhChamberWallPatternLeftText
	waitmessage
	setvar VAR_RESULT, 3
	call Crystal_EventScript_DisplayUnownWords
	closemessage
	releaseall
	end


RuinsOfAlphHoOhChamberWallPatternRight::
	lockall
	goto_if_set FLAG_WALL_OPENED_IN_HO_OH_CHAMBER, RuinsOfAlphHoOhChamberWallPatternRight_WallOpen
	message RuinsOfAlphHoOhChamberWallPatternRightText
	waitmessage
	setvar VAR_RESULT, 3
	call Crystal_EventScript_DisplayUnownWords
	closemessage
	releaseall
	end

RuinsOfAlphHoOhChamberWallPatternRight_WallOpen::
	message RuinsOfAlphHoOhChamberWallHoleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
