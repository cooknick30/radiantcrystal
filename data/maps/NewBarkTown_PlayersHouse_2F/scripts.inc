NewBarkTown_PlayersHouse_2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PlayersHouse2FInitializeRoomCallback_Callback
	map_script MAP_SCRIPT_ON_LOAD, PlayersHouse2FSetUpTileDecorationsCallback_Callback
	.byte 0


PlayersHouse2FInitializeRoomCallback_Callback::
	special Crystal_ToggleDecorationsVisibility
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_8
	goto_if_set FLAG_INITIALIZED_EVENTS, PlayersHouse2FInitializeRoomCallback_SkipInitialization_Callback
	goto Crystal_Std_InitializeEventsScript

PlayersHouse2FInitializeRoomCallback_SkipInitialization_Callback::
	end

PlayersHouse2FSetUpTileDecorationsCallback_Callback::
	@ Crystal's ToggleMaptileDecorations: the bed, carpet, plant and poster
	@ that are set up, drawn into FireRed's room (src/crystal_decorations.c)
	special Crystal_SetUpRoomDecorations
	end

PlayersHouse2F_PlayersHouseGameConsoleScript::
	lock
	setvar VAR_0x8004, 4
	call Crystal_EventScript_DescribeDecoration
	releaseall
	end

PlayersHouse2F_PlayersHouseDoll1Script::
	lock
	setvar VAR_0x8004, 1
	call Crystal_EventScript_DescribeDecoration
	releaseall
	end

PlayersHouse2F_PlayersHouseDoll2Script::
	lock
	setvar VAR_0x8004, 2
	call Crystal_EventScript_DescribeDecoration
	releaseall
	end

PlayersHouse2F_PlayersHouseBigDollScript::
	lock
	setvar VAR_0x8004, 3
	call Crystal_EventScript_DescribeDecoration
	releaseall
	end

PlayersHouse2F_PlayersHousePCScript::
	lockall
	call Crystal_EventScript_PlayersHousePC
	compare VAR_RESULT, FALSE
	goto_if_ne PlayersHouse2F_PlayersHousePCScript_Warp
	closemessage
	releaseall
	end

PlayersHouse2F_PlayersHousePCScript_Warp::
	special Crystal_ReloadMapAtPlayerPosition
	waitstate

PlayersHouse2F_PlayersHouseRadioScript::
	lockall
	goto_if_set FLAG_GOT_A_POKEMON_FROM_ELM, PlayersHouse2F_PlayersHouseRadioScript_NormalRadio
	goto_if_set FLAG_LISTENED_TO_INITIAL_RADIO, PlayersHouse2F_PlayersHouseRadioScript_AbbreviatedRadio
	@ TODO: playmusic MUSIC_POKEMON_TALK
	message PlayersHouse2F_PlayersRadioText1
	waitmessage
	delay 90
	message PlayersHouse2F_PlayersRadioText2
	waitmessage
	delay 90
	message PlayersHouse2F_PlayersRadioText3
	waitmessage
	delay 90
	fadeoutbgm 0
	message PlayersHouse2F_PlayersRadioText4
	waitmessage
	delay 90
	closemessage
	setflag FLAG_LISTENED_TO_INITIAL_RADIO
	releaseall
	end

PlayersHouse2F_PlayersHouseRadioScript_NormalRadio::
	goto Crystal_Std_Radio1Script

PlayersHouse2F_PlayersHouseRadioScript_AbbreviatedRadio::
	message PlayersHouse2F_PlayersRadioText4
	waitmessage
	delay 90
	closemessage
	releaseall
	end





PlayersHouse2F_PlayersHouseBookshelfScript::
	lockall
	goto Crystal_Std_PictureBookshelfScript

PlayersHouse2F_PlayersHousePosterScript::
	lockall
	goto_if_set FLAG_PLAYERS_ROOM_POSTER, PlayersHouse2F_PlayersHousePosterScript_Script
	releaseall
	end

PlayersHouse2F_PlayersHousePosterScript_Script::
	setvar VAR_0x8004, 0
	call Crystal_EventScript_DescribeDecoration
	releaseall
	end
