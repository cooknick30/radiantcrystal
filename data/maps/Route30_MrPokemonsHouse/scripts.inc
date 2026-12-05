Route30_MrPokemonsHouse_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route30_MrPokemonsHouse_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

Route30_MrPokemonsHouse_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_MR_POKEMONS_HOUSE, SCENE_MRPOKEMONSHOUSE_MEET_MR_POKEMON, MrPokemonsHouseMeetMrPokemonScene
	.2byte 0


MrPokemonsHouse_ForeignMagazines::
	msgbox MrPokemonsHouse_ForeignMagazines_Text_0, MSGBOX_SIGN
	return


MrPokemonsHouse_BrokenComputer::
	msgbox MrPokemonsHouse_BrokenComputer_Text_0, MSGBOX_SIGN
	return


MrPokemonsHouse_StrangeCoins::
	msgbox MrPokemonsHouse_StrangeCoins_Text_0, MSGBOX_SIGN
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
	setflag FLAG_GOT_MYSTERY_EGG_FROM_MR_POKEMON
	@ TODO: blackoutmod CHERRYGROVE_CITY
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

MrPokemonsHouse_MrPokemonIntroText1:
	.string "Hello, hello! You\n"
	.string "must be {PLAYER}.\p"
	.string "PROF.ELM said that\n"
	.string "you would visit.$"

MrPokemonsHouse_PlayerWalksToMrPokemon:
	walk_right
	walk_up
	step_end

MrPokemonsHouse_MrPokemonIntroText2:
	.string "This is what I\n"
	.string "want PROF.ELM to\l"
	.string "examine.$"

MrPokemonsHouse_GotEggText:
	.string "{PLAYER} received\n"
	.string "MYSTERY EGG.$"

MrPokemonsHouse_MrPokemonIntroText3:
	.string "I know a couple\n"
	.string "who run a POKéMON\l"
	.string "DAY-CARE service.\p"
	.string "They gave me that\n"
	.string "EGG.\p"
	.string "I was intrigued,\n"
	.string "so I sent mail to\l"
	.string "PROF.ELM.\p"
	.string "For POKéMON evolu-\n"
	.string "tion, PROF.ELM is\l"
	.string "the authority.$"

MrPokemonsHouse_MrPokemonIntroText4:
	.string "Even PROF.OAK here\n"
	.string "recognizes that.$"

MrPokemonsHouse_MrPokemonIntroText5:
	.string "If my assumption\n"
	.string "is correct, PROF.\l"
	.string "ELM will know it.$"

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
	@ TODO: special FadeOutToBlack
	playbgm MUS_HEAL, FALSE
	@ TODO: special StubbedTrainerRankings_Healings
	special HealPlayerParty
	delay 120
	@ TODO: special FadeInFromBlack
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
	@ TODO: specialphonecall SPECIALCALL_ROBBED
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

MrPokemonsHouse_OakText1:
	.string "OAK: Aha! So\n"
	.string "you're {PLAYER}!\p"
	.string "I'm OAK! A POKéMON\n"
	.string "researcher.\p"
	.string "I was just visit-\n"
	.string "ing my old friend\l"
	.string "MR.POKéMON.\p"
	.string "I heard you were\n"
	.string "running an errand\p"
	.string "for PROF.ELM, so I\n"
	.string "waited here.\p"
	.string "Oh! What's this?\n"
	.string "A rare POKéMON!\p"
	.string "Let's see…\p"
	.string "Hm, I see!\p"
	.string "I understand why\n"
	.string "PROF.ELM gave you\p"
	.string "a POKéMON for this\n"
	.string "errand.\p"
	.string "To researchers\n"
	.string "like PROF.ELM and\p"
	.string "I, POKéMON are our\n"
	.string "friends.\p"
	.string "He saw that you\n"
	.string "would treat your\p"
	.string "POKéMON with love\n"
	.string "and care.\p"
	.string "…Ah!\p"
	.string "You seem to be\n"
	.string "dependable.\p"
	.string "How would you like\n"
	.string "to help me out?\p"
	.string "See? This is the\n"
	.string "latest version of\l"
	.string "POKéDEX.\p"
	.string "It automatically\n"
	.string "records data on\p"
	.string "POKéMON you've\n"
	.string "seen or caught.\p"
	.string "It's a hi-tech\n"
	.string "encyclopedia!$"

MrPokemonsHouse_GetDexText:
	.string "{PLAYER} received\n"
	.string "POKéDEX!$"

MrPokemonsHouse_OakText2:
	.string "Go meet many kinds\n"
	.string "of POKéMON and\p"
	.string "complete that\n"
	.string "POKéDEX!\p"
	.string "But I've stayed\n"
	.string "too long.\p"
	.string "I have to get to\n"
	.string "GOLDENROD for my\l"
	.string "usual radio show.\p"
	.string "{PLAYER}, I'm\n"
	.string "counting on you!$"

MrPokemonsHouse_OakExits:
	walk_down
	walk_left
	face_down
	delay_2
	step_end

MrPokemonsHouse_MrPokemonHealText:
	.string "You are returning\n"
	.string "to PROF.ELM?\p"
	.string "Here. Your POKéMON\n"
	.string "should have some\l"
	.string "rest.$"

MrPokemonsHouse_MrPokemonText_ImDependingOnYou:
	.string "I'm depending on\n"
	.string "you!$"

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

MrPokemonsHouse_MrPokemonText_GimmeTheScale:
	.string "Hm? That SCALE!\n"
	.string "What's that?\l"
	.string "A red GYARADOS?\p"
	.string "That's rare! \n"
	.string "I, I want it…\p"
	.string "{PLAYER}, would you\n"
	.string "care to trade it?\p"
	.string "I can offer this\n"
	.string "EXP.SHARE I got\l"
	.string "from PROF.OAK.$"

MrPokemonsHouse_MrPokemonScript_refused::
	message MrPokemonsHouse_MrPokemonText_Disappointed
	waitmessage
	waitbuttonpress
	goto MrPokemonsHouse_MrPokemonScript_full

MrPokemonsHouse_MrPokemonScript_full::
	closemessage
	releaseall
	end

MrPokemonsHouse_MrPokemonText_AlwaysNewDiscoveries:
	.string "Life is delight-\n"
	.string "ful! Always, new\p"
	.string "discoveries to be\n"
	.string "made!$"

MrPokemonsHouse_MrPokemonText_Disappointed:
	.string "That's disappoint-\n"
	.string "ing. That happens\l"
	.string "to be very rare.$"

MrPokemonsHouse_ObjectEvent::
	lock
	faceplayer
	message MrPokemonsHouse_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

MrPokemonsHouse_ObjectEventText:
	.string "Object event$"

MrPokemonsHouse_ForeignMagazines_Text_0:
	.string "It's packed with\n"
	.string "foreign magazines.\p"
	.string "Can't even read\n"
	.string "their titles…$"

MrPokemonsHouse_BrokenComputer_Text_0:
	.string "It's a big com-\n"
	.string "puter. Hmm. It's\l"
	.string "broken.$"

MrPokemonsHouse_StrangeCoins_Text_0:
	.string "A whole pile of\n"
	.string "strange coins!\p"
	.string "Maybe they're from\n"
	.string "another country…$"
