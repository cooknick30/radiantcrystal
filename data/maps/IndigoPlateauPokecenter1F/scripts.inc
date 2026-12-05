IndigoPlateauPokecenter1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, IndigoPlateauPokecenter1FPrepareElite4Callback_Callback
	.byte 0


IndigoPlateauPokecenter1FCooltrainerMScript::
	msgbox IndigoPlateauPokecenter1FCooltrainerMScript_Text_0, MSGBOX_NPC
	return


IndigoPlateauPokecenter1FPrepareElite4Callback_Callback::
	setvar VAR_SCENE_WILLS_ROOM, SCENE_WILLSROOM_LOCK_DOOR
	setvar VAR_SCENE_KOGAS_ROOM, SCENE_KOGASROOM_LOCK_DOOR
	setvar VAR_SCENE_BRUNOS_ROOM, SCENE_BRUNOSROOM_LOCK_DOOR
	setvar VAR_SCENE_KARENS_ROOM, SCENE_KARENSROOM_LOCK_DOOR
	setvar VAR_SCENE_LANCES_ROOM, SCENE_LANCESROOM_LOCK_DOOR
	setvar VAR_SCENE_HALL_OF_FAME, SCENE_HALLOFFAME_ENTER
	clearflag FLAG_WILLS_ROOM_ENTRANCE_CLOSED
	clearflag FLAG_WILLS_ROOM_EXIT_OPEN
	clearflag FLAG_KOGAS_ROOM_ENTRANCE_CLOSED
	clearflag FLAG_KOGAS_ROOM_EXIT_OPEN
	clearflag FLAG_BRUNOS_ROOM_ENTRANCE_CLOSED
	clearflag FLAG_BRUNOS_ROOM_EXIT_OPEN
	clearflag FLAG_KARENS_ROOM_ENTRANCE_CLOSED
	clearflag FLAG_KARENS_ROOM_EXIT_OPEN
	clearflag FLAG_LANCES_ROOM_ENTRANCE_CLOSED
	clearflag FLAG_LANCES_ROOM_EXIT_OPEN
	clearflag FLAG_BEAT_ELITE_4_WILL
	clearflag FLAG_BEAT_ELITE_4_KOGA
	clearflag FLAG_BEAT_ELITE_4_BRUNO
	clearflag FLAG_BEAT_ELITE_4_KAREN
	clearflag FLAG_BEAT_CHAMPION_LANCE
	setflag FLAG_LANCES_ROOM_OAK_AND_MARY
	end

IndigoPlateauPokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript

	.align 2
IndigoPlateauPokecenter1F_MartIndigoPlateau:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_MAX_POTION
	.2byte ITEM_FULL_RESTORE
	.2byte ITEM_REVIVE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_NONE

IndigoPlateauPokecenter1FClerkScript::
	lock
	message gText_HowMayIHelpYou
	waitmessage
	pokemart IndigoPlateauPokecenter1F_MartIndigoPlateau
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

IndigoPlateauPokecenter1F_ObjectEvent::
	lock
	faceplayer
	message IndigoPlateauPokecenter1F_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

IndigoPlateauPokecenter1F_ObjectEventText:
	.string "Object event$"

IndigoPlateauPokecenter1F_TeleportGuyScript::
	lock
	faceplayer
	message IndigoPlateauPokecenter1F_TeleportGuyText1
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq IndigoPlateauPokecenter1F_TeleportGuyScript_No
	message IndigoPlateauPokecenter1F_TeleportGuyYesText
	waitmessage
	waitbuttonpress
	closemessage
	playse SE_WARP_IN
	fadescreen FADE_TO_WHITE
	waitse
	warp MAP_NEW_BARK_TOWN, 255, 13, 6
	waitstate
	releaseall
	end

IndigoPlateauPokecenter1F_TeleportGuyText1:
	.string "Ah! You're chal-\n"
	.string "lenging the ELITE\p"
	.string "FOUR? Are you sure\n"
	.string "you're ready?\p"
	.string "If you need to\n"
	.string "train some more,\p"
	.string "my ABRA can help\n"
	.string "you.\p"
	.string "It can TELEPORT\n"
	.string "you home.\p"
	.string "Would you like to\n"
	.string "go home now?$"

IndigoPlateauPokecenter1F_TeleportGuyScript_No::
	message IndigoPlateauPokecenter1F_TeleportGuyNoText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

IndigoPlateauPokecenter1F_TeleportGuyYesText:
	.string "OK, OK. Picture\n"
	.string "your house in your\l"
	.string "mind…$"

IndigoPlateauPokecenter1F_TeleportGuyNoText:
	.string "OK, OK. The best\n"
	.string "of luck to you!$"

IndigoPlateauPokecenter1F_AbraScript::
	lock
	message IndigoPlateauPokecenter1F_AbraText
	waitmessage
	playmoncry SPECIES_ABRA, 0
	waitbuttonpress
	closemessage
	releaseall
	end

IndigoPlateauPokecenter1F_AbraText:
	.string "ABRA: Aabra…$"

IndigoPlateauPokecenter1F_PlateauRivalBattle1::
	lockall
	goto_if_unset FLAG_BEAT_RIVAL_IN_MT_MOON, IndigoPlateauPokecenter1F_PlateauRivalScriptDone
	goto_if_set FLAG_ENGINE_INDIGO_PLATEAU_RIVAL_FIGHT, IndigoPlateauPokecenter1F_PlateauRivalScriptDone
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 0
	goto_if_eq IndigoPlateauPokecenter1F_PlateauRivalScriptDone
	compare VAR_RESULT, 2
	goto_if_eq IndigoPlateauPokecenter1F_PlateauRivalScriptDone
	compare VAR_RESULT, 4
	goto_if_eq IndigoPlateauPokecenter1F_PlateauRivalScriptDone
	compare VAR_RESULT, 5
	goto_if_eq IndigoPlateauPokecenter1F_PlateauRivalScriptDone
	compare VAR_RESULT, 6
	goto_if_eq IndigoPlateauPokecenter1F_PlateauRivalScriptDone
	setobjectxyperm 4, 17, 9
	clearflag FLAG_INDIGO_PLATEAU_POKECENTER_RIVAL
	addobject 4
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	fadeoutbgm 0
	delay 30
	applymovement 4, IndigoPlateauPokecenter1F_PlateauRivalMovement1
	waitmovement 0
	playbgm MUS_ENCOUNTER_RIVAL, FALSE
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	goto IndigoPlateauPokecenter1F_PlateauRivalBattleCommon

IndigoPlateauPokecenter1F_PlateauRivalScriptDone::
	releaseall
	end

IndigoPlateauPokecenter1F_PlateauRivalMovement1:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	face_left
	step_end

IndigoPlateauPokecenter1F_PlateauRivalBattleCommon::
	message IndigoPlateauPokecenter1F_PlateauRivalText1
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_INDIGO_PLATEAU_POKECENTER_RIVAL
	compare VAR_STARTER_MON, 1
	goto_if_eq IndigoPlateauPokecenter1F_PlateauRivalBattleCommon_Totodile
	compare VAR_STARTER_MON, 0
	goto_if_eq IndigoPlateauPokecenter1F_PlateauRivalBattleCommon_Chikorita
	setvar VAR_LAST_TALKED, 4
	trainerbattle_wintext TRAINER_RIVAL2_2_TOTODILE, 0, IndigoPlateauPokecenter1F_PlateauRivalWinText, IndigoPlateauPokecenter1F_PlateauRivalLoseText
	goto IndigoPlateauPokecenter1F_PlateauRivalPostBattle

IndigoPlateauPokecenter1F_PlateauRivalText1:
	.string "Hold it.\p"
	.string "You're going to\n"
	.string "take the POKéMON\p"
	.string "LEAGUE challenge\n"
	.string "now?\p"
	.string "That's not going\n"
	.string "to happen.\p"
	.string "My super-well-\n"
	.string "trained POKéMON\p"
	.string "are going to pound\n"
	.string "you.\p"
	.string "{PLAYER}!\n"
	.string "I challenge you!$"

IndigoPlateauPokecenter1F_PlateauRivalBattleCommon_Totodile::
	setvar VAR_LAST_TALKED, 4
	trainerbattle_wintext TRAINER_RIVAL2_2_CHIKORITA, 0, IndigoPlateauPokecenter1F_PlateauRivalWinText, IndigoPlateauPokecenter1F_PlateauRivalLoseText
	goto IndigoPlateauPokecenter1F_PlateauRivalPostBattle

IndigoPlateauPokecenter1F_PlateauRivalBattleCommon_Chikorita::
	setvar VAR_LAST_TALKED, 4
	trainerbattle_wintext TRAINER_RIVAL2_2_CYNDAQUIL, 0, IndigoPlateauPokecenter1F_PlateauRivalWinText, IndigoPlateauPokecenter1F_PlateauRivalLoseText
	goto IndigoPlateauPokecenter1F_PlateauRivalPostBattle

IndigoPlateauPokecenter1F_PlateauRivalWinText:
	.string "…\p"
	.string "OK--I lost…$"

IndigoPlateauPokecenter1F_PlateauRivalLoseText:
	.string "…\p"
	.string "Whew…\n"
	.string "With my partners,\p"
	.string "I'm going to be\n"
	.string "the CHAMPION!$"

IndigoPlateauPokecenter1F_PlateauRivalPostBattle::
	playbgm MUS_RIVAL_EXIT, FALSE
	message IndigoPlateauPokecenter1F_PlateauRivalText2
	waitmessage
	waitbuttonpress
	closemessage
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	applymovement 4, IndigoPlateauPokecenter1F_PlateauRivalLeavesMovement
	waitmovement 0
	removeobject 4
	setvar VAR_SCENE_INDIGO_PLATEAU_POKECENTER_1F, SCENE_INDIGOPLATEAUPOKECENTER1F_RIVAL_BATTLE
	fadedefaultbgm
	setflag FLAG_ENGINE_INDIGO_PLATEAU_RIVAL_FIGHT
	goto IndigoPlateauPokecenter1F_PlateauRivalScriptDone

IndigoPlateauPokecenter1F_PlateauRivalText2:
	.string "…Darn… I still\n"
	.string "can't win…\p"
	.string "I… I have to think\n"
	.string "more about my\l"
	.string "POKéMON…\p"
	.string "Humph! Try not to\n"
	.string "lose!$"

IndigoPlateauPokecenter1F_PlateauRivalLeavesMovement:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

IndigoPlateauPokecenter1F_PlateauRivalBattle2::
	lockall
	goto_if_unset FLAG_BEAT_RIVAL_IN_MT_MOON, IndigoPlateauPokecenter1F_PlateauRivalScriptDone
	goto_if_set FLAG_ENGINE_INDIGO_PLATEAU_RIVAL_FIGHT, IndigoPlateauPokecenter1F_PlateauRivalScriptDone
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 0
	goto_if_eq IndigoPlateauPokecenter1F_PlateauRivalScriptDone
	compare VAR_RESULT, 2
	goto_if_eq IndigoPlateauPokecenter1F_PlateauRivalScriptDone
	compare VAR_RESULT, 4
	goto_if_eq IndigoPlateauPokecenter1F_PlateauRivalScriptDone
	compare VAR_RESULT, 5
	goto_if_eq IndigoPlateauPokecenter1F_PlateauRivalScriptDone
	compare VAR_RESULT, 6
	goto_if_eq IndigoPlateauPokecenter1F_PlateauRivalScriptDone
	clearflag FLAG_INDIGO_PLATEAU_POKECENTER_RIVAL
	addobject 4
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	fadeoutbgm 0
	delay 30
	applymovement 4, IndigoPlateauPokecenter1F_PlateauRivalMovement2
	waitmovement 0
	playbgm MUS_ENCOUNTER_RIVAL, FALSE
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	goto IndigoPlateauPokecenter1F_PlateauRivalBattleCommon

IndigoPlateauPokecenter1F_PlateauRivalMovement2:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	face_right
	step_end

IndigoPlateauPokecenter1FCooltrainerMScript_Text_0:
	.string "At the POKéMON\n"
	.string "LEAGUE, you'll get\p"
	.string "tested by the\n"
	.string "ELITE FOUR.\p"
	.string "You have to beat\n"
	.string "them all. If you\p"
	.string "lose, you have to\n"
	.string "start all over!$"
