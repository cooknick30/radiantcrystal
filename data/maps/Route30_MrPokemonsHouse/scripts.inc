Route30_MrPokemonsHouse_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route30_MrPokemonsHouse_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

Route30_MrPokemonsHouse_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_MR_POKEMONS_HOUSE, SCENE_MRPOKEMONSHOUSE_MEET_MR_POKEMON, MrPokemonsHouseMeetMrPokemonScene
	.2byte 0


MrPokemonsHouse_ForeignMagazines::
	msgbox MrPokemonsHouse_Text_MrPokemonsHouse_ForeignMagazinesText, MSGBOX_SIGN
	return


MrPokemonsHouse_BrokenComputer::
	msgbox MrPokemonsHouse_Text_MrPokemonsHouse_BrokenComputerText, MSGBOX_SIGN
	return


MrPokemonsHouse_StrangeCoins::
	msgbox MrPokemonsHouse_Text_MrPokemonsHouse_StrangeCoinsText, MSGBOX_SIGN
	return


MrPokemonsHouseMeetMrPokemonScene::
	lockall
	goto MrPokemonsHouseMrPokemonEventScript

MrPokemonsHouseMrPokemonEventScript::
	applymovement 1, Crystal_Movement_EmoteShock
	waitmovement 0
	turnobject 1, DIR_SOUTH
	message MrPokemonsHouse_MrPokemonIntroText1
	waitmessage
	waitbuttonpress
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, MrPokemonsHouse_PlayerWalksToMrPokemon
	waitmovement 0
	message MrPokemonsHouse_MrPokemonIntroText2
	waitmessage
	waitbuttonpress
	waitse
	additem ITEM_MYSTERY_EGG, 1
	message MrPokemonsHouse_GotEggText
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	setvar VAR_0x8000, ITEM_MYSTERY_EGG
	call Crystal_EventScript_ItemNotify
	setflag FLAG_GOT_MYSTERY_EGG_FROM_MR_POKEMON
	setrespawn HEAL_LOCATION_CHERRYGROVE_CITY
	message MrPokemonsHouse_MrPokemonIntroText3
	waitmessage
	waitbuttonpress
	turnobject 1, DIR_EAST
	message MrPokemonsHouse_MrPokemonIntroText4
	waitmessage
	waitbuttonpress
	turnobject 1, DIR_SOUTH
	turnobject 2, DIR_WEST
	message MrPokemonsHouse_MrPokemonIntroText5
	waitmessage
	waitbuttonpress
	closemessage
	goto MrPokemonsHouse_OakScript


MrPokemonsHouse_PlayerWalksToMrPokemon:
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	face_up
	step_end






MrPokemonsHouse_OakScript::
	playbgm MUS_OAKS_THEME, FALSE
	applymovement 2, MrPokemonsHouse_OakWalksToPlayer
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	message MrPokemonsHouse_OakText1
	waitmessage
	waitbuttonpress
	waitse
	message MrPokemonsHouse_GetDexText
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	setflag FLAG_SYS_POKEDEX_GET
	message MrPokemonsHouse_OakText2
	waitmessage
	waitbuttonpress
	closemessage
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	applymovement 2, MrPokemonsHouse_OakExits
	waitmovement 0
	playse SE_EXIT
	removeobject 2
	waitse
	fadedefaultbgm
	delay 30
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	message MrPokemonsHouse_MrPokemonHealText
	waitmessage
	waitbuttonpress
	closemessage
	fadescreen FADE_TO_BLACK
	playbgm MUS_HEAL, FALSE
	special HealPlayerParty
	delay 120
	fadescreen FADE_FROM_BLACK
	fadedefaultbgm
	message MrPokemonsHouse_MrPokemonText_ImDependingOnYou
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_RIVAL_NEW_BARK_TOWN
	setflag FLAG_PLAYERS_HOUSE_1F_NEIGHBOR
	clearflag FLAG_PLAYERS_NEIGHBORS_HOUSE_NEIGHBOR
	setvar VAR_SCENE_MR_POKEMONS_HOUSE, SCENE_MRPOKEMONSHOUSE_NOOP
	setvar VAR_SCENE_CHERRYGROVE_CITY, SCENE_CHERRYGROVECITY_MEET_RIVAL
	setvar VAR_SCENE_ELMS_LAB, SCENE_ELMSLAB_MEET_OFFICER
	setflag FLAG_FORCED_CALL_ELM_STOLEN_MON
	clearflag FLAG_COP_IN_ELMS_LAB
	compare VAR_STARTER_MON, 1
	goto_if_eq MrPokemonsHouse_OakScript_RivalTakesChikorita
	compare VAR_STARTER_MON, 0
	goto_if_eq MrPokemonsHouse_OakScript_RivalTakesCyndaquil
	setflag FLAG_TOTODILE_POKEBALL_IN_ELMS_LAB
	releaseall
	end

MrPokemonsHouse_OakWalksToPlayer:
	walk_down
	walk_left
	walk_left
	step_end




MrPokemonsHouse_OakExits:
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_down
	face_down
	delay_2
	step_end



MrPokemonsHouse_OakScript_RivalTakesChikorita::
	setflag FLAG_CHIKORITA_POKEBALL_IN_ELMS_LAB
	releaseall
	end

MrPokemonsHouse_OakScript_RivalTakesCyndaquil::
	setflag FLAG_CYNDAQUIL_POKEBALL_IN_ELMS_LAB
	releaseall
	end

MrPokemonsHouse_MrPokemonScript::
	lock
	faceplayer
	checkitem ITEM_RED_SCALE, 1
	compare VAR_RESULT, FALSE
	goto_if_ne MrPokemonsHouse_MrPokemonScript_RedScale
	goto_if_set FLAG_GAVE_MYSTERY_EGG_TO_ELM, MrPokemonsHouse_MrPokemonScript_AlwaysNewDiscoveries
	message MrPokemonsHouse_MrPokemonText_ImDependingOnYou
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

MrPokemonsHouse_MrPokemonScript_RedScale::
	message MrPokemonsHouse_MrPokemonText_GimmeTheScale
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq MrPokemonsHouse_MrPokemonScript_refused
	giveitem ITEM_EXP_SHARE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq MrPokemonsHouse_MrPokemonScript_full
	removeitem ITEM_RED_SCALE, 1
	goto MrPokemonsHouse_MrPokemonScript_AlwaysNewDiscoveries

MrPokemonsHouse_MrPokemonScript_AlwaysNewDiscoveries::
	message MrPokemonsHouse_MrPokemonText_AlwaysNewDiscoveries
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


MrPokemonsHouse_MrPokemonScript_refused::
	message MrPokemonsHouse_MrPokemonText_Disappointed
	waitmessage
	waitbuttonpress
	goto MrPokemonsHouse_MrPokemonScript_full

MrPokemonsHouse_MrPokemonScript_full::
	closemessage
	releaseall
	end



MrPokemonsHouse_ObjectEvent::
	lock
	faceplayer
	message MrPokemonsHouse_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
