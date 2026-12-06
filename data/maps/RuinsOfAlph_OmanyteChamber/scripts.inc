RuinsOfAlph_OmanyteChamber_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, RuinsOfAlphOmanyteChamber_SceneGuardResume
	map_script MAP_SCRIPT_ON_LOAD, RuinsOfAlphOmanyteChamberHiddenDoorsCallback_Callback
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RuinsOfAlph_OmanyteChamber_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

RuinsOfAlph_OmanyteChamber_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_TEMP_F, 1, RuinsOfAlphOmanyteChamberCheckWallScene_Guarded
	.2byte 0


RuinsOfAlphOmanyteChamberAncientReplica::
	msgbox RuinsOfAlphOmanyteChamber_Text_RuinsOfAlphOmanyteChamberAncientReplicaText, MSGBOX_SIGN
	return


RuinsOfAlphOmanyteChamberDescriptionSign::
	msgbox RuinsOfAlphOmanyteChamber_Text_RuinsOfAlphOmanyteChamberDescriptionText, MSGBOX_SIGN
	return


RuinsOfAlphOmanyteChamberCheckWallScene::
	lockall
	special Crystal_OmanyteChamber
	goto_if_set FLAG_WALL_OPENED_IN_OMANYTE_CHAMBER, RuinsOfAlphOmanyteChamberCheckWallScene_OpenWall
	releaseall
	end

RuinsOfAlphOmanyteChamberCheckWallScene_OpenWall::
	goto RuinsOfAlphOmanyteChamberWallOpenScript

RuinsOfAlphOmanyteChamberWallOpenScript::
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
	setvar VAR_SCENE_RUINS_OF_ALPH_OMANYTE_CHAMBER, SCENE_RUINSOFALPHOMANYTECHAMBER_NOOP
	closemessage
	releaseall
	end

RuinsOfAlphOmanyteChamberCheckWallScene_Guard::
	special Crystal_OmanyteChamber
	compare VAR_SCENE_RUINS_OF_ALPH_OMANYTE_CHAMBER, SCENE_RUINSOFALPHOMANYTECHAMBER_CHECK_WALL
	goto_if_ne RuinsOfAlphOmanyteChamberCheckWallScene_Guard_Done
	goto_if_set FLAG_WALL_OPENED_IN_OMANYTE_CHAMBER, RuinsOfAlphOmanyteChamberCheckWallScene_Guard_On
RuinsOfAlphOmanyteChamberCheckWallScene_Guard_Done:
	return
RuinsOfAlphOmanyteChamberCheckWallScene_Guard_On:
	setvar VAR_TEMP_F, 1
	return

RuinsOfAlphOmanyteChamberCheckWallScene_Guarded::
	setvar VAR_TEMP_F, 0
	goto RuinsOfAlphOmanyteChamberCheckWallScene

RuinsOfAlphOmanyteChamber_SceneGuardResume::
	call RuinsOfAlphOmanyteChamberCheckWallScene_Guard
	return

RuinsOfAlphOmanyteChamberHiddenDoorsCallback_Callback::
	goto_if_set FLAG_WALL_OPENED_IN_OMANYTE_CHAMBER, RuinsOfAlphOmanyteChamberHiddenDoorsCallback_WallOpen_Callback
	setmetatile 4, 0, 680, TRUE
	setmetatile 5, 0, 657, TRUE
	setmetatile 4, 1, 649, FALSE
	setmetatile 5, 1, 649, FALSE
	goto RuinsOfAlphOmanyteChamberHiddenDoorsCallback_WallOpen_Callback

RuinsOfAlphOmanyteChamberHiddenDoorsCallback_WallOpen_Callback::
	goto_if_unset FLAG_SOLVED_OMANYTE_PUZZLE, RuinsOfAlphOmanyteChamberHiddenDoorsCallback_FloorClosed_Callback
	end

RuinsOfAlphOmanyteChamberHiddenDoorsCallback_FloorClosed_Callback::
	setmetatile 2, 2, 641, TRUE
	setmetatile 3, 2, 642, TRUE
	setmetatile 2, 3, 643, TRUE
	setmetatile 3, 3, 644, FALSE
	setmetatile 4, 2, 645, TRUE
	setmetatile 5, 2, 641, TRUE
	setmetatile 4, 3, 646, FALSE
	setmetatile 5, 3, 643, TRUE
	end

RuinsOfAlphOmanyteChamberPuzzle::
	lockall
	setvar VAR_RESULT, 1
	special Crystal_UnownPuzzle
	waitstate
	closemessage
	compare VAR_RESULT, FALSE
	goto_if_ne RuinsOfAlphOmanyteChamberPuzzle_PuzzleComplete
	releaseall
	end

RuinsOfAlphOmanyteChamberPuzzle_PuzzleComplete::
	setflag FLAG_RUINS_OF_ALPH_INNER_CHAMBER_TOURISTS
	setflag FLAG_SOLVED_OMANYTE_PUZZLE
	setflag FLAG_ENGINE_UNLOCKED_UNOWNS_L_TO_R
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
	applymovement OBJ_EVENT_ID_PLAYER, RuinsOfAlphOmanyteChamberSkyfallTopMovement
	waitmovement 0
	playse SE_M_TELEPORT
	waitse
	delay 40
	call Crystal_EventScript_WarpCheck
	releaseall
	end

RuinsOfAlphOmanyteChamberSkyfallTopMovement:
	fly_up
	step_end

RuinsOfAlphOmanyteChamberWallPatternLeft::
	lockall
	message RuinsOfAlphOmanyteChamberWallPatternLeftText
	waitmessage
	setvar VAR_RESULT, 2
	call Crystal_EventScript_DisplayUnownWords
	closemessage
	releaseall
	end


RuinsOfAlphOmanyteChamberWallPatternRight::
	lockall
	goto_if_set FLAG_WALL_OPENED_IN_OMANYTE_CHAMBER, RuinsOfAlphOmanyteChamberWallPatternRight_WallOpen
	message RuinsOfAlphOmanyteChamberWallPatternRightText
	waitmessage
	setvar VAR_RESULT, 2
	call Crystal_EventScript_DisplayUnownWords
	closemessage
	releaseall
	end

RuinsOfAlphOmanyteChamberWallPatternRight_WallOpen::
	message RuinsOfAlphOmanyteChamberWallHoleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
