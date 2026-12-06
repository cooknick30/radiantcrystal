RuinsOfAlph_AerodactylChamber_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, RuinsOfAlphAerodactylChamber_SceneGuardResume
	map_script MAP_SCRIPT_ON_LOAD, RuinsOfAlphAerodactylChamberHiddenDoorsCallback_Callback
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RuinsOfAlph_AerodactylChamber_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

RuinsOfAlph_AerodactylChamber_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_TEMP_F, 1, RuinsOfAlphAerodactylChamberCheckWallScene_Guarded
	.2byte 0


RuinsOfAlphAerodactylChamberAncientReplica::
	msgbox RuinsOfAlphAerodactylChamber_Text_RuinsOfAlphAerodactylChamberAncientReplicaText, MSGBOX_SIGN
	return


RuinsOfAlphAerodactylChamberDescriptionSign::
	msgbox RuinsOfAlphAerodactylChamber_Text_RuinsOfAlphAerodactylChamberDescriptionText, MSGBOX_SIGN
	return


RuinsOfAlphAerodactylChamberCheckWallScene::
	lockall
	goto_if_set FLAG_WALL_OPENED_IN_AERODACTYL_CHAMBER, RuinsOfAlphAerodactylChamberCheckWallScene_OpenWall
	releaseall
	end

RuinsOfAlphAerodactylChamberCheckWallScene_OpenWall::
	goto RuinsOfAlphAerodactylChamberWallOpenScript

RuinsOfAlphAerodactylChamberWallOpenScript::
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
	setvar VAR_SCENE_RUINS_OF_ALPH_AERODACTYL_CHAMBER, SCENE_RUINSOFALPHAERODACTYLCHAMBER_NOOP
	closemessage
	releaseall
	end

RuinsOfAlphAerodactylChamberCheckWallScene_Guard::
	compare VAR_SCENE_RUINS_OF_ALPH_AERODACTYL_CHAMBER, SCENE_RUINSOFALPHAERODACTYLCHAMBER_CHECK_WALL
	goto_if_ne RuinsOfAlphAerodactylChamberCheckWallScene_Guard_Done
	goto_if_set FLAG_WALL_OPENED_IN_AERODACTYL_CHAMBER, RuinsOfAlphAerodactylChamberCheckWallScene_Guard_On
RuinsOfAlphAerodactylChamberCheckWallScene_Guard_Done:
	return
RuinsOfAlphAerodactylChamberCheckWallScene_Guard_On:
	setvar VAR_TEMP_F, 1
	return

RuinsOfAlphAerodactylChamberCheckWallScene_Guarded::
	setvar VAR_TEMP_F, 0
	goto RuinsOfAlphAerodactylChamberCheckWallScene

RuinsOfAlphAerodactylChamber_SceneGuardResume::
	call RuinsOfAlphAerodactylChamberCheckWallScene_Guard
	return

RuinsOfAlphAerodactylChamberHiddenDoorsCallback_Callback::
	goto_if_set FLAG_WALL_OPENED_IN_AERODACTYL_CHAMBER, RuinsOfAlphAerodactylChamberHiddenDoorsCallback_WallOpen_Callback
	setmetatile 4, 0, 680, TRUE
	setmetatile 5, 0, 657, TRUE
	setmetatile 4, 1, 649, FALSE
	setmetatile 5, 1, 649, FALSE
	goto RuinsOfAlphAerodactylChamberHiddenDoorsCallback_WallOpen_Callback

RuinsOfAlphAerodactylChamberHiddenDoorsCallback_WallOpen_Callback::
	goto_if_unset FLAG_SOLVED_AERODACTYL_PUZZLE, RuinsOfAlphAerodactylChamberHiddenDoorsCallback_FloorClosed_Callback
	end

RuinsOfAlphAerodactylChamberHiddenDoorsCallback_FloorClosed_Callback::
	setmetatile 2, 2, 641, TRUE
	setmetatile 3, 2, 642, TRUE
	setmetatile 2, 3, 643, TRUE
	setmetatile 3, 3, 644, FALSE
	setmetatile 4, 2, 645, TRUE
	setmetatile 5, 2, 641, TRUE
	setmetatile 4, 3, 646, FALSE
	setmetatile 5, 3, 643, TRUE
	end

RuinsOfAlphAerodactylChamberPuzzle::
	lockall
	setvar VAR_RESULT, 2
	special Crystal_UnownPuzzle
	waitstate
	closemessage
	compare VAR_RESULT, FALSE
	goto_if_ne RuinsOfAlphAerodactylChamberPuzzle_PuzzleComplete
	releaseall
	end

RuinsOfAlphAerodactylChamberPuzzle_PuzzleComplete::
	setflag FLAG_RUINS_OF_ALPH_INNER_CHAMBER_TOURISTS
	setflag FLAG_SOLVED_AERODACTYL_PUZZLE
	setflag FLAG_ENGINE_UNLOCKED_UNOWNS_S_TO_W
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
	applymovement OBJ_EVENT_ID_PLAYER, RuinsOfAlphAerodactylChamberSkyfallTopMovement
	waitmovement 0
	playse SE_M_TELEPORT
	waitse
	delay 40
	call Crystal_EventScript_WarpCheck
	releaseall
	end

RuinsOfAlphAerodactylChamberSkyfallTopMovement:
	fly_up
	step_end

RuinsOfAlphAerodactylChamberWallPatternLeft::
	lockall
	message RuinsOfAlphAerodactylChamberWallPatternLeftText
	waitmessage
	setvar VAR_RESULT, 1
	call Crystal_EventScript_DisplayUnownWords
	closemessage
	releaseall
	end


RuinsOfAlphAerodactylChamberWallPatternRight::
	lockall
	goto_if_set FLAG_WALL_OPENED_IN_AERODACTYL_CHAMBER, RuinsOfAlphAerodactylChamberWallPatternRight_WallOpen
	message RuinsOfAlphAerodactylChamberWallPatternRightText
	waitmessage
	setvar VAR_RESULT, 1
	call Crystal_EventScript_DisplayUnownWords
	closemessage
	releaseall
	end

RuinsOfAlphAerodactylChamberWallPatternRight_WallOpen::
	message RuinsOfAlphAerodactylChamberWallHoleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
