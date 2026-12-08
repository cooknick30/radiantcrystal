NewBarkTown_PlayersHouse_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PlayersHouse1F_TimeOfDayObjects_Callback
	.byte 0


PlayersHouse1FStoveScript::
	msgbox PlayersHouse1F_Text_PlayersHouse1FStoveText, MSGBOX_SIGN
	return


PlayersHouse1FSinkScript::
	msgbox PlayersHouse1F_Text_PlayersHouse1FSinkText, MSGBOX_SIGN
	return


PlayersHouse1FFridgeScript::
	msgbox PlayersHouse1F_Text_PlayersHouse1FFridgeText, MSGBOX_SIGN
	return


PlayersHouse1FTVScript::
	msgbox PlayersHouse1F_Text_PlayersHouse1FTVText, MSGBOX_SIGN
	return


PlayersHouse1F_MomScript::
	lock
	faceplayer
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2
	copyvar VAR_RESULT, VAR_SCENE_PLAYERS_HOUSE_1F
	compare VAR_RESULT, FALSE
	goto_if_eq PlayersHouse1F_MeetMomTalkedScript
	goto_if_set FLAG_FIRST_TIME_BANKING_WITH_MOM, PlayersHouse1F_MomScript_FirstTimeBanking
	goto_if_set FLAG_TALKED_TO_MOM_AFTER_MYSTERY_EGG_QUEST, PlayersHouse1F_MomScript_BankOfMom
	goto_if_set FLAG_GAVE_MYSTERY_EGG_TO_ELM, PlayersHouse1F_MomScript_GaveMysteryEgg
	goto_if_set FLAG_GOT_A_POKEMON_FROM_ELM, PlayersHouse1F_MomScript_GotAPokemon
	message PlayersHouse1F_HurryUpElmIsWaitingText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

PlayersHouse1F_MeetMomTalkedScript::
	playbgm MUS_MOMS_THEME, FALSE
	goto PlayersHouse1F_MeetMomScript

PlayersHouse1F_MomScript_FirstTimeBanking::
	message PlayersHouse1F_ImBehindYouText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

PlayersHouse1F_MomScript_BankOfMom::
	setflag FLAG_TALKED_TO_MOM_AFTER_MYSTERY_EGG_QUEST
	call NewBarkTown_PlayersHouse_1F_EventScript_MomBank
	closemessage
	releaseall
	end
	waitbuttonpress
	closemessage
	releaseall
	end

PlayersHouse1F_MomScript_GaveMysteryEgg::
	setflag FLAG_FIRST_TIME_BANKING_WITH_MOM
	goto PlayersHouse1F_MomScript_BankOfMom

PlayersHouse1F_MomScript_GotAPokemon::
	message PlayersHouse1F_SoWhatWasProfElmsErrandText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


PlayersHouse1F_MeetMomScript::
	message PlayersHouse1F_ElmsLookingForYouText
	waitmessage
	waitbuttonpress
	bufferstring 1, PlayersHouse1F_PokegearName
	call PlayersHouse1FReceiveItemStd_Call
	setflag FLAG_SYS_POKEGEAR_GET
	setflag FLAG_ENGINE_PHONE_CARD
	setflag FLAG_PHONE_CARD_MOM
	setvar VAR_SCENE_PLAYERS_HOUSE_1F, SCENE_PLAYERSHOUSE1F_NOOP
	setflag FLAG_PLAYERS_HOUSE_MOM_1
	clearflag FLAG_PLAYERS_HOUSE_MOM_2
	message PlayersHouse1F_MomGivesPokegearText
	waitmessage
	waitbuttonpress
	goto PlayersHouse1F_MeetMomScript_SetDayOfWeek





PlayersHouse1FReceiveItemStd_Call::
	goto Crystal_Std_ReceiveItemScript_Call


PlayersHouse1F_MeetMomScript_SetDayOfWeek::
	message PlayersHouse1F_IsItDSTText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq PlayersHouse1F_MeetMomScript_WrongDay
	message Crystal_Text_DSTOn
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq PlayersHouse1F_MeetMomScript_SetDayOfWeek
	goto PlayersHouse1F_MeetMomScript_DayOfWeekDone


PlayersHouse1F_MeetMomScript_WrongDay::
	message Crystal_Text_DSTOff
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq PlayersHouse1F_MeetMomScript_SetDayOfWeek
	goto PlayersHouse1F_MeetMomScript_DayOfWeekDone

PlayersHouse1F_MeetMomScript_DayOfWeekDone::
	message PlayersHouse1F_ComeHomeForDSTText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq PlayersHouse1F_MeetMomScript_ExplainPhone
	goto PlayersHouse1F_MeetMomScript_KnowPhone


PlayersHouse1F_MeetMomScript_ExplainPhone::
	message PlayersHouse1F_DontKnowTheInstructionsText
	waitmessage
	waitbuttonpress
	goto PlayersHouse1F_MeetMomScript_FinishPhone

PlayersHouse1F_MeetMomScript_KnowPhone::
	message PlayersHouse1F_KnowTheInstructionsText
	waitmessage
	waitbuttonpress
	goto PlayersHouse1F_MeetMomScript_FinishPhone


PlayersHouse1F_MeetMomScript_FinishPhone::
	message PlayersHouse1F_InstructionsNextText
	waitmessage
	waitbuttonpress
	closemessage
	goto_if_unset FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2, PlayersHouse1F_MeetMomScript_FromLeft
	goto PlayersHouse1F_MeetMomScript_Finish



@ FireRed's room: Mom walks from her chair (8,4) to the square below the
@ foot of the stairs (9,3), where the player stands above her (9,2, the "left"
@ script) or right of her (10,3), and back again. (Crystal: one step from her
@ chair to the player beside the table.)
PlayersHouse1F_MeetMomScript_FromRight::
	goto PlayersHouse1F_MeetMomScript_FromLeft

PlayersHouse1F_MeetMomScript_FromLeft::
	applymovement 1, PlayersHouse1F_MomWalksBackMovement
	waitmovement 0
	goto PlayersHouse1F_MeetMomScript_Finish

PlayersHouse1F_MeetMomScript_Finish::
	fadedefaultbgm
	turnobject 1, DIR_WEST
	releaseall
	end

PlayersHouse1F_MomWalksBackMovement:
	walk_slow_down
	walk_slow_left
	step_end

PlayersHouse1F_NeighborScript::
	lock
	faceplayer
	specialvar VAR_RESULT, Crystal_GetTimeOfDay
	compare VAR_RESULT, TIME_MORNING
	goto_if_eq PlayersHouse1F_NeighborScript_MornScript
	specialvar VAR_RESULT, Crystal_GetTimeOfDay
	compare VAR_RESULT, TIME_DAY
	goto_if_eq PlayersHouse1F_NeighborScript_DayScript
	specialvar VAR_RESULT, Crystal_GetTimeOfDay
	compare VAR_RESULT, TIME_NIGHT
	goto_if_eq PlayersHouse1F_NeighborScript_NiteScript
	goto PlayersHouse1F_NeighborScript_MornScript

PlayersHouse1F_NeighborScript_MornScript::
	message PlayersHouse1F_NeighborMornIntroText
	waitmessage
	waitbuttonpress
	goto PlayersHouse1F_NeighborScript_Main

PlayersHouse1F_NeighborScript_DayScript::
	message PlayersHouse1F_NeighborDayIntroText
	waitmessage
	waitbuttonpress
	goto PlayersHouse1F_NeighborScript_Main

PlayersHouse1F_NeighborScript_NiteScript::
	message PlayersHouse1F_NeighborNiteIntroText
	waitmessage
	waitbuttonpress
	goto PlayersHouse1F_NeighborScript_Main


PlayersHouse1F_NeighborScript_Main::
	message PlayersHouse1F_NeighborText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 5, DIR_EAST
	releaseall
	end




PlayersHouse1F_MeetMomLeftScript::
	lockall
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1
	goto PlayersHouse1F_MeetMomRightScript

PlayersHouse1F_MeetMomRightScript::
	playbgm MUS_MOMS_THEME, FALSE
	applymovement 1, Crystal_Movement_EmoteShock
	waitmovement 0
	goto_if_unset FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, PlayersHouse1F_MeetMomRightScript_OnRight
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	applymovement 1, PlayersHouse1F_MomWalksUpToPlayerMovement
	waitmovement 0
	goto PlayersHouse1F_MeetMomScript

PlayersHouse1F_MeetMomRightScript_OnRight::
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	applymovement 1, PlayersHouse1F_MomWalksToPlayerMovement
	waitmovement 0
	goto PlayersHouse1F_MeetMomScript

PlayersHouse1F_MomWalksUpToPlayerMovement:
	walk_slow_right
	walk_slow_up
	step_end

PlayersHouse1F_MomWalksToPlayerMovement:
	walk_slow_right
	walk_slow_up
	face_right
	step_end

PlayersHouse1F_TimeOfDayObjects::
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_4
	setflag FLAG_TEMP_5
	goto_if_set FLAG_PLAYERS_HOUSE_MOM_2, PlayersHouse1F_TimeOfDayObjects_End
	specialvar VAR_RESULT, Crystal_GetTimeOfDay
	compare VAR_RESULT, TIME_MORNING
	goto_if_eq PlayersHouse1F_TimeOfDayObjects_M
	compare VAR_RESULT, TIME_DAY
	goto_if_eq PlayersHouse1F_TimeOfDayObjects_D
	compare VAR_RESULT, TIME_NIGHT
	goto_if_eq PlayersHouse1F_TimeOfDayObjects_N
	return
PlayersHouse1F_TimeOfDayObjects_M:
	clearflag FLAG_TEMP_3
	return
PlayersHouse1F_TimeOfDayObjects_D:
	clearflag FLAG_TEMP_4
	return
PlayersHouse1F_TimeOfDayObjects_N:
	clearflag FLAG_TEMP_5
	return
PlayersHouse1F_TimeOfDayObjects_End:
	return

PlayersHouse1F_TimeOfDayObjects_Callback::
	call PlayersHouse1F_TimeOfDayObjects
	end
