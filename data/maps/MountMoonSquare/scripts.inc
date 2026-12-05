MountMoonSquare_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MountMoonSquare_MAP_SCRIPT_ON_TRANSITION_Chain
	.byte 0


DontLitterSign::
	msgbox DontLitterSign_Text_0, MSGBOX_SIGN
	return


MountMoonSquareDisappearMoonStoneCallback_Callback::
	setflag FLAG_MOUNT_MOON_SQUARE_HIDDEN_MOON_STONE
	end

MountMoonSquareDisappearRockCallback_Callback::
	setflag FLAG_MT_MOON_SQUARE_ROCK
	end

MountMoonSquare_MAP_SCRIPT_ON_TRANSITION_Chain::
	call MountMoonSquareDisappearMoonStoneCallback_Callback_Ret
	goto MountMoonSquareDisappearRockCallback_Callback

MountMoonSquareDisappearMoonStoneCallback_Callback_Ret::
	call MountMoonSquareDisappearMoonStoneCallback_Callback
	return

MountMoonSquare_ObjectEvent::
	lock
	faceplayer
	message MountMoonSquare_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

MountMoonSquare_ObjectEventText:
	.string "Object event$"

MountMoonSquare_MtMoonSquareRock::
	lock
	goto Crystal_Std_SmashRockScript

MountMoonSquare_ClefairyDance::
	lockall
	goto_if_set FLAG_ENGINE_MT_MOON_SQUARE_CLEFAIRY, MountMoonSquare_ClefairyDance_NoDancing
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 1
	goto_if_ne MountMoonSquare_ClefairyDance_NoDancing
	specialvar VAR_RESULT, Crystal_GetTimeOfDay
	compare VAR_RESULT, TIME_NIGHT
	goto_if_ne MountMoonSquare_ClefairyDance_NoDancing
	clearflag FLAG_MT_MOON_SQUARE_CLEFAIRY
	addobject 1
	clearflag FLAG_MT_MOON_SQUARE_CLEFAIRY
	addobject 2
	applymovement OBJ_EVENT_ID_PLAYER, MountMoonSquare_PlayerWalksUpToDancingClefairies
	waitmovement 0
	delay 30
	clearflag FLAG_MT_MOON_SQUARE_ROCK
	addobject 3
	turnobject 1, DIR_EAST
	playmoncry SPECIES_CLEFAIRY, 0
	waitmoncry
	delay 60
	@ TODO: follow MOUNTMOONSQUARE_FAIRY1, MOUNTMOONSQUARE_FAIRY2 (no follow in this engine yet)
	playmoncry SPECIES_CLEFAIRY, 0
	applymovement 1, MountMoonSquare_ClefairyDanceStep1
	waitmovement 0
	playmoncry SPECIES_CLEFAIRY, 0
	applymovement 1, MountMoonSquare_ClefairyDanceStep2
	waitmovement 0
	playmoncry SPECIES_CLEFAIRY, 0
	applymovement 1, MountMoonSquare_ClefairyDanceStep3
	waitmovement 0
	playmoncry SPECIES_CLEFAIRY, 0
	applymovement 1, MountMoonSquare_ClefairyDanceStep4
	waitmovement 0
	playmoncry SPECIES_CLEFAIRY, 0
	applymovement 1, MountMoonSquare_ClefairyDanceStep5
	waitmovement 0
	@ TODO: stopfollow (no follow in this engine yet)
	applymovement 2, MountMoonSquare_ClefairyDanceStep6
	waitmovement 0
	@ TODO: follow MOUNTMOONSQUARE_FAIRY1, MOUNTMOONSQUARE_FAIRY2 (no follow in this engine yet)
	applymovement 1, MountMoonSquare_ClefairyDanceStep7
	waitmovement 0
	@ TODO: stopfollow (no follow in this engine yet)
	turnobject 1, DIR_SOUTH
	delay 20
	applymovement 1, Crystal_Movement_EmoteShock
	waitmovement 0
	turnobject 1, DIR_SOUTH
	playmoncry SPECIES_CLEFAIRY, 0
	delay 30
	@ TODO: follow MOUNTMOONSQUARE_FAIRY1, MOUNTMOONSQUARE_FAIRY2 (no follow in this engine yet)
	applymovement 1, MountMoonSquare_ClefairyFleeMovement
	waitmovement 0
	removeobject 1
	removeobject 2
	@ TODO: stopfollow (no follow in this engine yet)
	clearflag FLAG_MOUNT_MOON_SQUARE_HIDDEN_MOON_STONE
	setflag FLAG_ENGINE_MT_MOON_SQUARE_CLEFAIRY
	releaseall
	end

MountMoonSquare_ClefairyDance_NoDancing::
	releaseall
	end

MountMoonSquare_PlayerWalksUpToDancingClefairies:
	walk_up
	step_end

MountMoonSquare_ClefairyDanceStep1:
	walk_slow_down
	jump_2_down
	step_end

MountMoonSquare_ClefairyDanceStep2:
	jump_2_right
	step_end

MountMoonSquare_ClefairyDanceStep3:
	walk_slow_up
	jump_2_up
	step_end

MountMoonSquare_ClefairyDanceStep4:
	jump_2_left
	step_end

MountMoonSquare_ClefairyDanceStep5:
	walk_slow_down
	jump_2_down
	step_end

MountMoonSquare_ClefairyDanceStep6:
	walk_slow_down
	step_end

MountMoonSquare_ClefairyDanceStep7:
	walk_slow_right
	step_end

MountMoonSquare_ClefairyFleeMovement:
	walk_right
	walk_right
	walk_right
	jump_2_right
	walk_right
	walk_right
	step_end

DontLitterSign_Text_0:
	.string "MT.MOON SQUARE\n"
	.string "DON'T LITTER$"
