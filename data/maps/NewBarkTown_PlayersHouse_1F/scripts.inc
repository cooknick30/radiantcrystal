NewBarkTown_PlayersHouse_1F_MapScripts::
	.byte 0


PlayersHouse1FStoveScript::
	msgbox PlayersHouse1FStoveScript_Text_0, MSGBOX_SIGN
	return


PlayersHouse1FSinkScript::
	msgbox PlayersHouse1FSinkScript_Text_0, MSGBOX_SIGN
	return


PlayersHouse1FFridgeScript::
	msgbox PlayersHouse1FFridgeScript_Text_0, MSGBOX_SIGN
	return


PlayersHouse1FTVScript::
	msgbox PlayersHouse1FTVScript_Text_0, MSGBOX_SIGN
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
	@ TODO: special BankOfMom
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

PlayersHouse1F_HurryUpElmIsWaitingText:
	.string "PROF.ELM is wait-\n"
	.string "ing for you.\p"
	.string "Hurry up, baby!$"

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

PlayersHouse1F_ImBehindYouText:
	.string "{PLAYER}, do it!\p"
	.string "I'm behind you all\n"
	.string "the way!$"

PlayersHouse1F_SoWhatWasProfElmsErrandText:
	.string "So, what was PROF.\n"
	.string "ELM's errand?\p"
	.string "…\p"
	.string "That does sound\n"
	.string "challenging.\p"
	.string "But, you should be\n"
	.string "proud that people\l"
	.string "rely on you.$"

PlayersHouse1F_ElmsLookingForYouText:
	.string "Oh, {PLAYER}…! Our\n"
	.string "neighbor, PROF.\p"
	.string "ELM, was looking\n"
	.string "for you.\p"
	.string "He said he wanted\n"
	.string "you to do some-\l"
	.string "thing for him.\p"
	.string "Oh! I almost for-\n"
	.string "got! Your POKéMON\p"
	.string "GEAR is back from\n"
	.string "the repair shop.\p"
	.string "Here you go!$"

PlayersHouse1F_PokegearName:
	.string "POKéGEAR$"

PlayersHouse1FReceiveItemStd_Call::
	goto Crystal_Std_ReceiveItemScript_Call

PlayersHouse1F_MomGivesPokegearText:
	.string "POKéMON GEAR, or\n"
	.string "just POKéGEAR.\p"
	.string "It's essential if\n"
	.string "you want to be a\l"
	.string "good trainer.\p"
	.string "Oh, the day of the\n"
	.string "week isn't set.\p"
	.string "You mustn't forget\n"
	.string "that!$"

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

PlayersHouse1F_IsItDSTText:
	.string "Is it Daylight\n"
	.string "Saving Time now?$"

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

PlayersHouse1F_ComeHomeForDSTText:
	.string "Come home to\n"
	.string "adjust your clock\p"
	.string "for Daylight\n"
	.string "Saving Time.\p"
	.string "By the way, do you\n"
	.string "know how to use\l"
	.string "the PHONE?$"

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

PlayersHouse1F_DontKnowTheInstructionsText:
	.string "I'll read the\n"
	.string "instructions.\p"
	.string "Turn the POKéGEAR\n"
	.string "on and select the\l"
	.string "PHONE icon.$"

PlayersHouse1F_MeetMomScript_FinishPhone::
	message PlayersHouse1F_InstructionsNextText
	waitmessage
	waitbuttonpress
	closemessage
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, PlayersHouse1F_MeetMomScript_FromRight
	goto_if_unset FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2, PlayersHouse1F_MeetMomScript_FromLeft
	goto PlayersHouse1F_MeetMomScript_Finish

PlayersHouse1F_KnowTheInstructionsText:
	.string "Don't you just\n"
	.string "turn the POKéGEAR\p"
	.string "on and select the\n"
	.string "PHONE icon?$"

PlayersHouse1F_InstructionsNextText:
	.string "Phone numbers are\n"
	.string "stored in memory.\p"
	.string "Just choose a name\n"
	.string "you want to call.\p"
	.string "Gee, isn't that\n"
	.string "convenient?$"

PlayersHouse1F_MeetMomScript_FromRight::
	applymovement 1, PlayersHouse1F_MomTurnsBackMovement
	waitmovement 0
	goto PlayersHouse1F_MeetMomScript_Finish

PlayersHouse1F_MeetMomScript_FromLeft::
	applymovement 1, PlayersHouse1F_MomWalksBackMovement
	waitmovement 0
	goto PlayersHouse1F_MeetMomScript_Finish

PlayersHouse1F_MeetMomScript_Finish::
	fadedefaultbgm
	turnobject 1, DIR_WEST
	releaseall
	end

PlayersHouse1F_MomTurnsBackMovement:
	face_left
	step_end

PlayersHouse1F_MomWalksBackMovement:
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

PlayersHouse1F_NeighborMornIntroText:
	.string "Good morning,\n"
	.string "{PLAYER}!\p"
	.string "I'm visiting!$"

PlayersHouse1F_NeighborScript_Main::
	message PlayersHouse1F_NeighborText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 5, DIR_EAST
	releaseall
	end

PlayersHouse1F_NeighborDayIntroText:
	.string "Hello, {PLAYER}!\n"
	.string "I'm visiting!$"

PlayersHouse1F_NeighborNiteIntroText:
	.string "Good evening,\n"
	.string "{PLAYER}!\p"
	.string "I'm visiting!$"

PlayersHouse1F_NeighborText:
	.string "{PLAYER}, have you\n"
	.string "heard?\p"
	.string "My daughter is\n"
	.string "adamant about\p"
	.string "becoming PROF.\n"
	.string "ELM's assistant.\p"
	.string "She really loves\n"
	.string "POKéMON!$"

PlayersHouse1F_MeetMomLeftScript::
	lockall
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1
	goto PlayersHouse1F_MeetMomRightScript

PlayersHouse1F_MeetMomRightScript::
	playbgm MUS_MOMS_THEME, FALSE
	applymovement 1, Crystal_Movement_EmoteShock
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	goto_if_unset FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, PlayersHouse1F_MeetMomRightScript_OnRight
	applymovement 1, PlayersHouse1F_MomTurnsTowardPlayerMovement
	waitmovement 0
	goto PlayersHouse1F_MeetMomScript

PlayersHouse1F_MeetMomRightScript_OnRight::
	applymovement 1, PlayersHouse1F_MomWalksToPlayerMovement
	waitmovement 0
	goto PlayersHouse1F_MeetMomScript

PlayersHouse1F_MomTurnsTowardPlayerMovement:
	face_right
	step_end

PlayersHouse1F_MomWalksToPlayerMovement:
	walk_slow_right
	step_end

PlayersHouse1FStoveScript_Text_0:
	.string "Mom's specialty!\p"
	.string "CINNABAR VOLCANO\n"
	.string "BURGER!$"

PlayersHouse1FSinkScript_Text_0:
	.string "The sink is spot-\n"
	.string "less. Mom likes it\l"
	.string "clean.$"

PlayersHouse1FFridgeScript_Text_0:
	.string "Let's see what's\n"
	.string "in the fridge…\p"
	.string "FRESH WATER and\n"
	.string "tasty LEMONADE!$"

PlayersHouse1FTVScript_Text_0:
	.string "There's a movie on\n"
	.string "TV: Stars dot the\p"
	.string "sky as two boys\n"
	.string "ride on a train…\p"
	.string "I'd better get\n"
	.string "rolling too!$"
