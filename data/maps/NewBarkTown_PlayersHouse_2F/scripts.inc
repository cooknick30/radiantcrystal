NewBarkTown_PlayersHouse_2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PlayersHouse2FInitializeRoomCallback_Callback
	map_script MAP_SCRIPT_ON_LOAD, PlayersHouse2FSetUpTileDecorationsCallback_Callback
	.byte 0


PlayersHouse2FInitializeRoomCallback_Callback::
	@ TODO: special ToggleDecorationsVisibility
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_8
	goto_if_set FLAG_INITIALIZED_EVENTS, PlayersHouse2FInitializeRoomCallback_SkipInitialization_Callback
	goto Crystal_Std_InitializeEventsScript

PlayersHouse2FInitializeRoomCallback_SkipInitialization_Callback::
	end

PlayersHouse2FSetUpTileDecorationsCallback_Callback::
	@ TODO: special ToggleMaptileDecorations
	end

PlayersHouse2F_PlayersHouseGameConsoleScript::
	lock
	@ TODO: describedecoration DECODESC_CONSOLE
	goto PlayersHouse2F_PlayersHousePosterScript

PlayersHouse2F_PlayersHousePosterScript::
	@ TODO: conditional_event EVENT_PLAYERS_ROOM_POSTER, .Script
	goto PlayersHouse2F_PlayersHousePosterScript_Script

PlayersHouse2F_PlayersHousePosterScript_Script::
	@ TODO: describedecoration DECODESC_POSTER
	goto PlayersHouse2F_PlayersHouseRadioScript

PlayersHouse2F_PlayersHouseRadioScript::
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

PlayersHouse2F_PlayersRadioText1:
	.string "PROF.OAK'S POKéMON\n"
	.string "TALK! Please tune\l"
	.string "in next time!$"

PlayersHouse2F_PlayersRadioText2:
	.string "POKéMON CHANNEL!$"

PlayersHouse2F_PlayersRadioText3:
	.string "This is DJ MARY,\n"
	.string "your co-host!$"

PlayersHouse2F_PlayersRadioText4:
	.string "POKéMON!\n"
	.string "POKéMON CHANNEL…$"

PlayersHouse2F_PlayersHouseDoll1Script::
	lock
	@ TODO: describedecoration DECODESC_LEFT_DOLL
	goto PlayersHouse2F_PlayersHouseDoll2Script

PlayersHouse2F_PlayersHouseDoll2Script::
	@ TODO: describedecoration DECODESC_RIGHT_DOLL
	goto PlayersHouse2F_PlayersHouseBigDollScript

PlayersHouse2F_PlayersHouseBigDollScript::
	@ TODO: describedecoration DECODESC_BIG_DOLL
	goto PlayersHouse2F_PlayersHouseGameConsoleScript

PlayersHouse2F_PlayersHousePCScript::
	lockall
	@ TODO: special PlayersHousePC
	compare VAR_RESULT, FALSE
	goto_if_ne PlayersHouse2F_PlayersHousePCScript_Warp
	closemessage
	releaseall
	end

PlayersHouse2F_PlayersHousePCScript_Warp::
	@ TODO: warp NONE, 0, 0 (map not converted yet)
	releaseall
	end

PlayersHouse2F_PlayersHouseBookshelfScript::
	lockall
	goto Crystal_Std_PictureBookshelfScript
