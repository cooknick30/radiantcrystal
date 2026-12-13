HallOfFame_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, HallOfFame_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

HallOfFame_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_HALL_OF_FAME, SCENE_HALLOFFAME_ENTER, HallOfFameEnterScene
	.2byte 0


HallOfFameEnterScene::
	lockall
	goto HallOfFameEnterScript

HallOfFameEnterScript::
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, OBJ_EVENT_ID_PLAYER
	special Crystal_StartFollow
	applymovement 1, HallOfFame_WalkUpWithLance
	waitmovement 0
	special Crystal_StopFollow
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	message HallOfFame_LanceText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 1, DIR_NORTH
	applymovement OBJ_EVENT_ID_PLAYER, HallOfFame_SlowlyApproachMachine
	waitmovement 0
	setvar VAR_SCENE_HALL_OF_FAME, SCENE_HALLOFFAME_NOOP
	delay 30
	setvar VAR_RESULT, 2
	@ TODO: special HealMachineAnim
	setflag FLAG_BEAT_ELITE_FOUR
	@ Crystal sets FLAG_TELEPORT_GUY here and the man who teleports you home leaves
	@ the Plateau's Center for good. Radiant Crystal keeps him (Nick's choice).
	setflag FLAG_RIVAL_SPROUT_TOWER
	clearflag FLAG_RED_IN_MT_SILVER
	setflag FLAG_OLIVINE_PORT_SPRITES_BEFORE_HALL_OF_FAME
	clearflag FLAG_OLIVINE_PORT_SPRITES_AFTER_HALL_OF_FAME
	setvar VAR_SCENE_SPROUT_TOWER_3F, SCENE_SPROUTTOWER3F_NOOP
	special HealPlayerParty
	goto_if_set FLAG_GOT_SS_TICKET_FROM_ELM, HallOfFameEnterScript_SkipPhoneCall
	setflag FLAG_FORCED_CALL_ELM_SS_TICKET
	goto HallOfFameEnterScript_SkipPhoneCall

HallOfFame_WalkUpWithLance:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	face_left
	step_end


HallOfFame_SlowlyApproachMachine:
	walk_slow_up
	step_end

HallOfFameEnterScript_SkipPhoneCall::
	dofieldeffect FLDEFF_HALL_OF_FAME_RECORD
	waitfieldeffect FLDEFF_HALL_OF_FAME_RECORD
	delay 40
	setrespawn HEAL_LOCATION_NEW_BARK_TOWN
	fadescreenspeed FADE_TO_BLACK, 24
	special GameClear
	waitstate
	releaseall
	end

HallOfFame_ObjectEvent::
	lock
	faceplayer
	message HallOfFame_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
