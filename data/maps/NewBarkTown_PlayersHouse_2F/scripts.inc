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
	special Crystal_BlockBigDollTiles
	compare VAR_CRYSTAL_DECO_BED, 2
	goto_if_ne PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco1
	setmetatile 0, 4, 673, TRUE
	setmetatile 1, 4, 646, FALSE
	setmetatile 0, 5, 674, TRUE
	setmetatile 1, 5, 646, FALSE
PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco1:
	compare VAR_CRYSTAL_DECO_BED, 3
	goto_if_ne PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco2
	setmetatile 0, 4, 675, TRUE
	setmetatile 1, 4, 646, FALSE
	setmetatile 0, 5, 676, TRUE
	setmetatile 1, 5, 646, FALSE
PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco2:
	compare VAR_CRYSTAL_DECO_BED, 4
	goto_if_ne PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco3
	setmetatile 0, 4, 677, TRUE
	setmetatile 1, 4, 646, FALSE
	setmetatile 0, 5, 678, TRUE
	setmetatile 1, 5, 646, FALSE
PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco3:
	compare VAR_CRYSTAL_DECO_BED, 5
	goto_if_ne PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco4
	setmetatile 0, 4, 679, TRUE
	setmetatile 1, 4, 646, FALSE
	setmetatile 0, 5, 680, TRUE
	setmetatile 1, 5, 646, FALSE
PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco4:
	compare VAR_CRYSTAL_DECO_PLANT, 12
	goto_if_ne PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco5
	setmetatile 6, 4, 646, FALSE
	setmetatile 7, 4, 682, TRUE
	setmetatile 6, 5, 646, FALSE
	setmetatile 7, 5, 683, FALSE
PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco5:
	compare VAR_CRYSTAL_DECO_PLANT, 13
	goto_if_ne PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco6
	setmetatile 6, 4, 646, FALSE
	setmetatile 7, 4, 684, TRUE
	setmetatile 6, 5, 646, FALSE
	setmetatile 7, 5, 683, FALSE
PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco6:
	compare VAR_CRYSTAL_DECO_PLANT, 14
	goto_if_ne PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco7
	setmetatile 6, 4, 646, FALSE
	setmetatile 7, 4, 685, TRUE
	setmetatile 6, 5, 646, FALSE
	setmetatile 7, 5, 686, TRUE
PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco7:
	compare VAR_CRYSTAL_DECO_POSTER, 16
	goto_if_ne PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco8
	setmetatile 6, 0, 681, TRUE
	setmetatile 7, 0, 645, FALSE
	setmetatile 6, 1, 646, FALSE
	setmetatile 7, 1, 646, FALSE
PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco8:
	compare VAR_CRYSTAL_DECO_POSTER, 17
	goto_if_ne PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco9
	setmetatile 6, 0, 687, TRUE
	setmetatile 7, 0, 645, FALSE
	setmetatile 6, 1, 646, FALSE
	setmetatile 7, 1, 646, FALSE
PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco9:
	compare VAR_CRYSTAL_DECO_POSTER, 18
	goto_if_ne PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco10
	setmetatile 6, 0, 688, TRUE
	setmetatile 7, 0, 645, FALSE
	setmetatile 6, 1, 646, FALSE
	setmetatile 7, 1, 646, FALSE
PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco10:
	compare VAR_CRYSTAL_DECO_POSTER, 19
	goto_if_ne PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco11
	setmetatile 6, 0, 689, TRUE
	setmetatile 7, 0, 645, FALSE
	setmetatile 6, 1, 646, FALSE
	setmetatile 7, 1, 646, FALSE
PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco11:
	compare VAR_CRYSTAL_DECO_CARPET, 7
	goto_if_ne PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco12
	setmetatile 0, 0, 642, TRUE
	setmetatile 1, 0, 642, TRUE
	setmetatile 0, 1, 655, FALSE
	setmetatile 1, 1, 655, FALSE
	setmetatile 0, 2, 655, FALSE
	setmetatile 1, 2, 655, FALSE
	setmetatile 0, 3, 655, FALSE
	setmetatile 1, 3, 655, FALSE
	setmetatile 2, 2, 656, FALSE
	setmetatile 3, 2, 657, FALSE
	setmetatile 2, 3, 655, FALSE
	setmetatile 3, 3, 655, FALSE
	setmetatile 4, 2, 655, FALSE
	setmetatile 5, 2, 655, FALSE
	setmetatile 4, 3, 655, FALSE
	setmetatile 5, 3, 655, FALSE
PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco12:
	compare VAR_CRYSTAL_DECO_CARPET, 8
	goto_if_ne PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco13
	setmetatile 0, 0, 642, TRUE
	setmetatile 1, 0, 642, TRUE
	setmetatile 0, 1, 658, FALSE
	setmetatile 1, 1, 658, FALSE
	setmetatile 0, 2, 658, FALSE
	setmetatile 1, 2, 658, FALSE
	setmetatile 0, 3, 658, FALSE
	setmetatile 1, 3, 658, FALSE
	setmetatile 2, 2, 659, FALSE
	setmetatile 3, 2, 660, FALSE
	setmetatile 2, 3, 658, FALSE
	setmetatile 3, 3, 658, FALSE
	setmetatile 4, 2, 658, FALSE
	setmetatile 5, 2, 658, FALSE
	setmetatile 4, 3, 658, FALSE
	setmetatile 5, 3, 658, FALSE
PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco13:
	compare VAR_CRYSTAL_DECO_CARPET, 9
	goto_if_ne PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco14
	setmetatile 0, 0, 642, TRUE
	setmetatile 1, 0, 642, TRUE
	setmetatile 0, 1, 661, FALSE
	setmetatile 1, 1, 661, FALSE
	setmetatile 0, 2, 661, FALSE
	setmetatile 1, 2, 661, FALSE
	setmetatile 0, 3, 661, FALSE
	setmetatile 1, 3, 661, FALSE
	setmetatile 2, 2, 662, FALSE
	setmetatile 3, 2, 663, FALSE
	setmetatile 2, 3, 661, FALSE
	setmetatile 3, 3, 661, FALSE
	setmetatile 4, 2, 661, FALSE
	setmetatile 5, 2, 661, FALSE
	setmetatile 4, 3, 661, FALSE
	setmetatile 5, 3, 661, FALSE
PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco14:
	compare VAR_CRYSTAL_DECO_CARPET, 10
	goto_if_ne PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco15
	setmetatile 0, 0, 642, TRUE
	setmetatile 1, 0, 642, TRUE
	setmetatile 0, 1, 664, FALSE
	setmetatile 1, 1, 664, FALSE
	setmetatile 0, 2, 664, FALSE
	setmetatile 1, 2, 664, FALSE
	setmetatile 0, 3, 664, FALSE
	setmetatile 1, 3, 664, FALSE
	setmetatile 2, 2, 665, FALSE
	setmetatile 3, 2, 666, FALSE
	setmetatile 2, 3, 664, FALSE
	setmetatile 3, 3, 664, FALSE
	setmetatile 4, 2, 664, FALSE
	setmetatile 5, 2, 664, FALSE
	setmetatile 4, 3, 664, FALSE
	setmetatile 5, 3, 664, FALSE
PlayersHouse2FSetUpTileDecorationsCallback_Callback_Deco15:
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
