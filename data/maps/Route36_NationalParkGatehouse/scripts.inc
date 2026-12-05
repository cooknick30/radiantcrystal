Route36_NationalParkGatehouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route36NationalParkGate_EngineTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route36_NationalParkGatehouse_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

Route36_NationalParkGatehouse_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_BUG_CATCHING_CONTEST_STATE, 2, Crystal_EventScript_BugContestAfterWarp
	map_script_2 VAR_SCENE_ROUTE_36_NATIONAL_PARK_GATE, SCENE_ROUTE36NATIONALPARKGATE_LEAVE_CONTEST_EARLY, Route36NationalParkGateLeaveContestEarlyScene
	.2byte 0


Route36NationalParkGateLeaveContestEarlyScene::
	lockall
	goto Route36NationalParkGateLeavingContestEarlyScript

Route36NationalParkGateLeavingContestEarlyScript::
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	specialvar VAR_RESULT, Crystal_GetContestMinutes
	addvar VAR_RESULT, 1
	buffernumberstring 0, VAR_RESULT
	message Route36NationalParkGateOfficer1WantToFinishText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq Route36NationalParkGateLeavingContestEarlyScript_GoBackToContest
	message Route36NationalParkGateOfficer1WaitHereForAnnouncementText
	waitmessage
	waitbuttonpress
	closemessage
	fadescreen FADE_TO_BLACK
	call Route36NationalParkGateLeavingContestEarlyScript_CopyContestants_Call
	removeobject 1
	clearflag FLAG_ROUTE_36_NATIONAL_PARK_GATE_OFFICER_NOT_CONTEST_DAY
	addobject 12
	applymovement OBJ_EVENT_ID_PLAYER, Route36NationalParkGatePlayerWaitWithContestantsMovement
	waitmovement 0
	delay 30
	fadescreen FADE_FROM_BLACK
	goto Crystal_Std_BugContestResultsScript

Route36NationalParkGateOfficer1WantToFinishText:
	.string "You still have {STR_VAR_1}\n"
	.string "minute(s) left.\p"
	.string "Do you want to\n"
	.string "finish now?$"

Route36NationalParkGateLeavingContestEarlyScript_GoBackToContest::
	message Route36NationalParkGateOfficer1OkGoFinishText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	playse SE_EXIT
	fadescreen FADE_TO_WHITE
	waitse
	warp MAP_NATIONAL_PARK_BUG_CATCHING_CONTEST, 255, 33, 18
	waitstate
	releaseall
	end

Route36NationalParkGateOfficer1WaitHereForAnnouncementText:
	.string "OK. Please wait\n"
	.string "here for the\p"
	.string "announcement of\n"
	.string "the winners.$"

Route36NationalParkGateLeavingContestEarlyScript_CopyContestants_Call::
	goto_if_set FLAG_BUG_CATCHING_CONTESTANT_1A, Route36NationalParkGateLeavingContestEarlyScript_Not1_Call
	clearflag FLAG_BUG_CATCHING_CONTESTANT_1B
	addobject 2
	goto Route36NationalParkGateLeavingContestEarlyScript_Not1_Call

Route36NationalParkGatePlayerWaitWithContestantsMovement:
	walk_fast_down
	walk_fast_right
	face_up
	step_end

Route36NationalParkGateOfficer1OkGoFinishText:
	.string "OK. Please go back\n"
	.string "outside and finish\l"
	.string "up.$"

Route36NationalParkGateLeavingContestEarlyScript_Not1_Call::
	goto_if_set FLAG_BUG_CATCHING_CONTESTANT_2A, Route36NationalParkGateLeavingContestEarlyScript_Not2_Call
	clearflag FLAG_BUG_CATCHING_CONTESTANT_2B
	addobject 3
	goto Route36NationalParkGateLeavingContestEarlyScript_Not2_Call

Route36NationalParkGateLeavingContestEarlyScript_Not2_Call::
	goto_if_set FLAG_BUG_CATCHING_CONTESTANT_3A, Route36NationalParkGateLeavingContestEarlyScript_Not3_Call
	clearflag FLAG_BUG_CATCHING_CONTESTANT_3B
	addobject 4
	goto Route36NationalParkGateLeavingContestEarlyScript_Not3_Call

Route36NationalParkGateLeavingContestEarlyScript_Not3_Call::
	goto_if_set FLAG_BUG_CATCHING_CONTESTANT_4A, Route36NationalParkGateLeavingContestEarlyScript_Not4_Call
	clearflag FLAG_BUG_CATCHING_CONTESTANT_4B
	addobject 5
	goto Route36NationalParkGateLeavingContestEarlyScript_Not4_Call

Route36NationalParkGateLeavingContestEarlyScript_Not4_Call::
	goto_if_set FLAG_BUG_CATCHING_CONTESTANT_5A, Route36NationalParkGateLeavingContestEarlyScript_Not5_Call
	clearflag FLAG_BUG_CATCHING_CONTESTANT_5B
	addobject 6
	goto Route36NationalParkGateLeavingContestEarlyScript_Not5_Call

Route36NationalParkGateLeavingContestEarlyScript_Not5_Call::
	goto_if_set FLAG_BUG_CATCHING_CONTESTANT_6A, Route36NationalParkGateLeavingContestEarlyScript_Not6_Call
	clearflag FLAG_BUG_CATCHING_CONTESTANT_6B
	addobject 7
	goto Route36NationalParkGateLeavingContestEarlyScript_Not6_Call

Route36NationalParkGateLeavingContestEarlyScript_Not6_Call::
	goto_if_set FLAG_BUG_CATCHING_CONTESTANT_7A, Route36NationalParkGateLeavingContestEarlyScript_Not7_Call
	clearflag FLAG_BUG_CATCHING_CONTESTANT_7B
	addobject 8
	goto Route36NationalParkGateLeavingContestEarlyScript_Not7_Call

Route36NationalParkGateLeavingContestEarlyScript_Not7_Call::
	goto_if_set FLAG_BUG_CATCHING_CONTESTANT_8A, Route36NationalParkGateLeavingContestEarlyScript_Not8_Call
	clearflag FLAG_BUG_CATCHING_CONTESTANT_8B
	addobject 9
	goto Route36NationalParkGateLeavingContestEarlyScript_Not8_Call

Route36NationalParkGateLeavingContestEarlyScript_Not8_Call::
	goto_if_set FLAG_BUG_CATCHING_CONTESTANT_9A, Route36NationalParkGateLeavingContestEarlyScript_Not9_Call
	clearflag FLAG_BUG_CATCHING_CONTESTANT_9B
	addobject 10
	goto Route36NationalParkGateLeavingContestEarlyScript_Not9_Call

Route36NationalParkGateLeavingContestEarlyScript_Not9_Call::
	goto_if_set FLAG_BUG_CATCHING_CONTESTANT_10A, Route36NationalParkGateLeavingContestEarlyScript_Not10_Call
	clearflag FLAG_BUG_CATCHING_CONTESTANT_10B
	addobject 11
	goto Route36NationalParkGateLeavingContestEarlyScript_Not10_Call

Route36NationalParkGateLeavingContestEarlyScript_Not10_Call::
	return

Route36NationalParkGateCheckIfContestRunningCallback_Callback::
	goto_if_set FLAG_ENGINE_BUG_CONTEST_TIMER, Route36NationalParkGateCheckIfContestRunningCallback_BugContestIsRunning_Callback
	setvar VAR_SCENE_ROUTE_36_NATIONAL_PARK_GATE, SCENE_ROUTE36NATIONALPARKGATE_NOOP
	end

Route36NationalParkGateCheckIfContestRunningCallback_BugContestIsRunning_Callback::
	setvar VAR_SCENE_ROUTE_36_NATIONAL_PARK_GATE, SCENE_ROUTE36NATIONALPARKGATE_LEAVE_CONTEST_EARLY
	end

Route36NationalParkGateCheckIfContestAvailableCallback_Callback::
	goto_if_set FLAG_WARPED_FROM_ROUTE_35_NATIONAL_PARK_GATE, Route36NationalParkGateCheckIfContestAvailableCallback_Return_Callback
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 2
	goto_if_eq Route36NationalParkGateCheckIfContestAvailableCallback_SetContestOfficer_Callback
	compare VAR_RESULT, 4
	goto_if_eq Route36NationalParkGateCheckIfContestAvailableCallback_SetContestOfficer_Callback
	compare VAR_RESULT, 6
	goto_if_eq Route36NationalParkGateCheckIfContestAvailableCallback_SetContestOfficer_Callback
	goto_if_set FLAG_ENGINE_BUG_CONTEST_TIMER, Route36NationalParkGateCheckIfContestAvailableCallback_SetContestOfficer_Callback
	setflag FLAG_ROUTE_36_NATIONAL_PARK_GATE_OFFICER_CONTEST_DAY
	clearflag FLAG_ROUTE_36_NATIONAL_PARK_GATE_OFFICER_NOT_CONTEST_DAY
	end

Route36NationalParkGateCheckIfContestAvailableCallback_Return_Callback::
	end

Route36NationalParkGateCheckIfContestAvailableCallback_SetContestOfficer_Callback::
	clearflag FLAG_ROUTE_36_NATIONAL_PARK_GATE_OFFICER_CONTEST_DAY
	setflag FLAG_ROUTE_36_NATIONAL_PARK_GATE_OFFICER_NOT_CONTEST_DAY
	goto Route36NationalParkGateCheckIfContestAvailableCallback_Return_Callback

Route36NationalParkGate_MAP_SCRIPT_ON_TRANSITION_Chain::
	call Route36NationalParkGateCheckIfContestRunningCallback_Callback_Ret
	goto Route36NationalParkGateCheckIfContestAvailableCallback_Callback

Route36NationalParkGateCheckIfContestRunningCallback_Callback_Ret::
	call Route36NationalParkGateCheckIfContestRunningCallback_Callback
	return

Route36NationalParkGate_EngineTransition::
	call Crystal_EventScript_BugContestGateTransition
	goto Route36NationalParkGate_MAP_SCRIPT_ON_TRANSITION_Chain

Route36NationalParkGate_Route36OfficerScriptContest::
	lock
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 0
	goto_if_eq Route36NationalParkGate__ContestNotOn
	compare VAR_RESULT, 1
	goto_if_eq Route36NationalParkGate__ContestNotOn
	compare VAR_RESULT, 3
	goto_if_eq Route36NationalParkGate__ContestNotOn
	compare VAR_RESULT, 5
	goto_if_eq Route36NationalParkGate__ContestNotOn
	faceplayer
	goto_if_set FLAG_ENGINE_DAILY_BUG_CONTEST, Route36NationalParkGate_Route36Officer_ContestHasConcluded
	call Route36NationalParkGate_Route36ParkGate_DayToText_Call
	message Route36NationalParkGateOfficer1AskToParticipateText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq Route36NationalParkGate_Route36OfficerScriptContest_DecidedNotToJoinContest
	getpartysize
	compare VAR_RESULT, 1
	goto_if_gt Route36NationalParkGate_Route36OfficerScriptContest_LeaveMonsWithOfficer
	specialvar VAR_RESULT, Crystal_ContestDropOffMons
	clearflag FLAG_LEFT_MONS_WITH_CONTEST_OFFICER
	goto Route36NationalParkGate_Route36OfficerScriptContest_ResumeStartingContest

Route36NationalParkGate__ContestNotOn::
	faceplayer
	message Route36NationalParkGateOfficer1SomeMonOnlySeenInParkText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_Route36Officer_ContestHasConcluded::
	goto_if_set FLAG_CONTEST_OFFICER_HAS_SUN_STONE, Route36NationalParkGate_Route36Officer_ContestHasConcluded_Sunstone
	goto_if_set FLAG_CONTEST_OFFICER_HAS_EVERSTONE, Route36NationalParkGate_Route36Officer_ContestHasConcluded_Everstone
	goto_if_set FLAG_CONTEST_OFFICER_HAS_GOLD_BERRY, Route36NationalParkGate_Route36Officer_ContestHasConcluded_GoldBerry
	goto_if_set FLAG_CONTEST_OFFICER_HAS_BERRY, Route36NationalParkGate_Route36Officer_ContestHasConcluded_Berry
	message Route36NationalParkGateOfficer1ContestIsOverText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_Route36ParkGate_DayToText_Call::
	goto Crystal_Std_DayToTextScript_Call

Route36NationalParkGateOfficer1AskToParticipateText:
	.string "Today's {STR_VAR_1}.\n"
	.string "That means the\p"
	.string "Bug-Catching Con-\n"
	.string "test is on today.\p"
	.string "The rules are sim-\n"
	.string "ple.\p"
	.string "Using one of your\n"
	.string "POKéMON, catch a\p"
	.string "bug POKéMON to be\n"
	.string "judged.\p"
	.string "Would you like to\n"
	.string "give it a try?$"

Route36NationalParkGate_Route36OfficerScriptContest_DecidedNotToJoinContest::
	message Route36NationalParkGateOfficer1TakePartInFutureText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_Route36OfficerScriptContest_LeaveMonsWithOfficer::
	getpartysize
	compare VAR_RESULT, 6
	goto_if_lt Route36NationalParkGate_Route36OfficerScriptContest_ContinueLeavingMons
	specialvar VAR_RESULT, Crystal_GetBoxSpace
	compare VAR_RESULT, 0
	goto_if_eq Route36NationalParkGate_Route36OfficerScriptContest_BoxFull
	goto Route36NationalParkGate_Route36OfficerScriptContest_ContinueLeavingMons

Route36NationalParkGate_Route36OfficerScriptContest_ResumeStartingContest::
	setflag FLAG_ENGINE_BUG_CONTEST_TIMER
	fadedefaultbgm
	message Route36NationalParkGateOfficer1GiveParkBallsText
	waitmessage
	waitbuttonpress
	waitse
	message Route36NationalParkGatePlayerReceivedParkBallsText
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	message Route36NationalParkGateOfficer1ExplainsRulesText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_ENGINE_BUG_CONTEST_TIMER
	special Crystal_GiveParkBalls
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	playse SE_EXIT
	fadescreen FADE_TO_WHITE
	waitse
	special Crystal_SelectRandomBugContestContestants
	warp MAP_NATIONAL_PARK_BUG_CATCHING_CONTEST, 255, 33, 18
	waitstate
	releaseall
	end

Route36NationalParkGateOfficer1SomeMonOnlySeenInParkText:
	.string "Some POKéMON can\n"
	.string "only be seen in\l"
	.string "the PARK.$"

Route36NationalParkGate_Route36Officer_ContestHasConcluded_Sunstone::
	message Route36NationalParkGateOfficer1HeresThePrizeText
	waitmessage
	waitbuttonpress
	giveitem ITEM_SUN_STONE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route36NationalParkGate_Route36Officer_ContestHasConcluded_BagFull
	clearflag FLAG_CONTEST_OFFICER_HAS_SUN_STONE
	closemessage
	releaseall
	end

Route36NationalParkGate_Route36Officer_ContestHasConcluded_Everstone::
	message Route36NationalParkGateOfficer1HeresThePrizeText
	waitmessage
	waitbuttonpress
	giveitem ITEM_EVERSTONE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route36NationalParkGate_Route36Officer_ContestHasConcluded_BagFull
	clearflag FLAG_CONTEST_OFFICER_HAS_EVERSTONE
	closemessage
	releaseall
	end

Route36NationalParkGate_Route36Officer_ContestHasConcluded_GoldBerry::
	message Route36NationalParkGateOfficer1HeresThePrizeText
	waitmessage
	waitbuttonpress
	giveitem ITEM_GOLD_BERRY, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route36NationalParkGate_Route36Officer_ContestHasConcluded_BagFull
	clearflag FLAG_CONTEST_OFFICER_HAS_GOLD_BERRY
	closemessage
	releaseall
	end

Route36NationalParkGate_Route36Officer_ContestHasConcluded_Berry::
	message Route36NationalParkGateOfficer1HeresThePrizeText
	waitmessage
	waitbuttonpress
	giveitem ITEM_BERRY, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route36NationalParkGate_Route36Officer_ContestHasConcluded_BagFull
	clearflag FLAG_CONTEST_OFFICER_HAS_BERRY
	closemessage
	releaseall
	end

Route36NationalParkGateOfficer1ContestIsOverText:
	.string "Today's Contest is\n"
	.string "over. We hope you\p"
	.string "will participate\n"
	.string "in the future.$"

Route36NationalParkGateOfficer1TakePartInFutureText:
	.string "OK. We hope you'll\n"
	.string "take part in the\l"
	.string "future.$"

Route36NationalParkGate_Route36OfficerScriptContest_ContinueLeavingMons::
	specialvar VAR_RESULT, Crystal_CheckFirstMonIsEgg
	compare VAR_RESULT, 1
	goto_if_eq Route36NationalParkGate_Route36OfficerScriptContest_FirstMonIsEgg
	message Route36NationalParkGateOfficer1AskToUseFirstMonText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq Route36NationalParkGate_Route36OfficerScriptContest_RefusedToLeaveMons
	specialvar VAR_RESULT, Crystal_ContestDropOffMons
	compare VAR_RESULT, FALSE
	goto_if_ne Route36NationalParkGate_Route36OfficerScriptContest_FirstMonIsFainted
	setflag FLAG_LEFT_MONS_WITH_CONTEST_OFFICER
	message Route36NationalParkGateOfficer1WellHoldYourMonText
	waitmessage
	waitbuttonpress
	message Route36NationalParkGatePlayersMonLeftWithHelperText
	waitmessage
	playse SE_SELECT
	waitse
	waitbuttonpress
	goto Route36NationalParkGate_Route36OfficerScriptContest_ResumeStartingContest

Route36NationalParkGate_Route36OfficerScriptContest_BoxFull::
	message Route36NationalParkGateOfficer1MakeRoomText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGateOfficer1GiveParkBallsText:
	.string "Here are the PARK\n"
	.string "BALLS for the\l"
	.string "Contest.$"

Route36NationalParkGatePlayerReceivedParkBallsText:
	.string "{PLAYER} received\n"
	.string "20 PARK BALLS.$"

Route36NationalParkGateOfficer1ExplainsRulesText:
	.string "The person who\n"
	.string "gets the strong-\l"
	.string "est bug POKéMON\l"
	.string "is the winner.\p"
	.string "You have 20\n"
	.string "minutes.\p"
	.string "If you run out of\n"
	.string "PARK BALLS, you're\l"
	.string "done.\p"
	.string "You can keep the\n"
	.string "last POKéMON you\l"
	.string "catch as your own.\p"
	.string "Go out and catch\n"
	.string "the strongest bug\p"
	.string "POKéMON you can\n"
	.string "find!$"

Route36NationalParkGateOfficer1HeresThePrizeText:
	.string "{PLAYER}?\p"
	.string "Here's the prize\n"
	.string "we were holding\l"
	.string "for you.$"

Route36NationalParkGate_Route36Officer_ContestHasConcluded_BagFull::
	message Route36NationalParkGateOfficer1WellHoldPrizeText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_Route36OfficerScriptContest_FirstMonIsEgg::
	message Route36NationalParkGateOfficer1EggAsFirstMonText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGateOfficer1AskToUseFirstMonText:
	.string "Uh-oh…\p"
	.string "You have more than\n"
	.string "one POKéMON.\p"
	.string "You'll have to use\n"
	.string "{STR_VAR_1}, the\p"
	.string "first POKéMON in\n"
	.string "your party.\p"
	.string "Is that OK with\n"
	.string "you?$"

Route36NationalParkGate_Route36OfficerScriptContest_RefusedToLeaveMons::
	message Route36NationalParkGateOfficer1ChooseMonAndComeBackText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_Route36OfficerScriptContest_FirstMonIsFainted::
	message Route36NationalParkGateOfficer1FirstMonCantBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGateOfficer1WellHoldYourMonText:
	.string "Fine, we'll hold\n"
	.string "your other POKéMON\l"
	.string "while you compete.$"

Route36NationalParkGatePlayersMonLeftWithHelperText:
	.string "{PLAYER}'s POKéMON\n"
	.string "were left with the\l"
	.string "CONTEST HELPER.$"

Route36NationalParkGateOfficer1MakeRoomText:
	.string "Uh-oh…\n"
	.string "Both your party\p"
	.string "and your PC BOX\n"
	.string "are full.\p"
	.string "You have no room\n"
	.string "to put the bug\l"
	.string "POKéMON you catch.\p"
	.string "Please make room\n"
	.string "in your party or\p"
	.string "your PC BOX, then\n"
	.string "come see me.$"

Route36NationalParkGateOfficer1WellHoldPrizeText:
	.string "Uh-oh… Your PACK\n"
	.string "is full.\p"
	.string "We'll hold on to\n"
	.string "your prize, but\l"
	.string "only for today.\p"
	.string "Please make room,\n"
	.string "then come see me.$"

Route36NationalParkGateOfficer1EggAsFirstMonText:
	.string "Uh-oh…\n"
	.string "You have an EGG as\p"
	.string "the first POKéMON\n"
	.string "in your party.\p"
	.string "Please switch it\n"
	.string "with the POKéMON\p"
	.string "you want to use,\n"
	.string "then come see me.$"

Route36NationalParkGateOfficer1ChooseMonAndComeBackText:
	.string "Please choose the\n"
	.string "POKéMON to be used\p"
	.string "in the Contest,\n"
	.string "then come see me.$"

Route36NationalParkGateOfficer1FirstMonCantBattleText:
	.string "Uh-oh…\n"
	.string "The first POKéMON\p"
	.string "in your party\n"
	.string "can't battle.\p"
	.string "Please switch it\n"
	.string "with the POKéMON\p"
	.string "you want to use,\n"
	.string "then come see me.$"

Route36NationalParkGate_BugCatchingContestant1BScript::
	lock
	faceplayer
	goto_if_unset FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, Route36NationalParkGate_BugCatchingContestant1BScript_StillCompeting
	message Route36NationalParkGate_BugCatchingContestant1BText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_BugCatchingContestant1BScript_StillCompeting::
	message Route36NationalParkGate_BugCatchingContestant1BStillCompetingText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_BugCatchingContestant1BText:
	.string "DON: Wow, you beat\n"
	.string "me. You're pretty\l"
	.string "good.$"

Route36NationalParkGate_BugCatchingContestant1BStillCompetingText:
	.string "DON: Luck plays a\n"
	.string "big part in this.\p"
	.string "You never know\n"
	.string "what POKéMON will\l"
	.string "appear.$"

Route36NationalParkGate_BugCatchingContestant2BScript::
	lock
	faceplayer
	goto_if_unset FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, Route36NationalParkGate_BugCatchingContestant2BScript_StillCompeting
	message Route36NationalParkGate_BugCatchingContestant2BText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_BugCatchingContestant2BScript_StillCompeting::
	message Route36NationalParkGate_BugCatchingContestant2BStillCompetingText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_BugCatchingContestant2BText:
	.string "ED: I envy you.\n"
	.string "I just couldn't\l"
	.string "do it this time.$"

Route36NationalParkGate_BugCatchingContestant2BStillCompetingText:
	.string "ED: Maybe you win\n"
	.string "with big POKéMON?$"

Route36NationalParkGate_BugCatchingContestant3BScript::
	lock
	faceplayer
	goto_if_unset FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, Route36NationalParkGate_BugCatchingContestant3BScript_StillCompeting
	message Route36NationalParkGate_BugCatchingContestant3BText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_BugCatchingContestant3BScript_StillCompeting::
	message Route36NationalParkGate_BugCatchingContestant3BStillCompetingText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_BugCatchingContestant3BText:
	.string "NICK: Well done!\n"
	.string "I'm going to raise\l"
	.string "my POKéMON better.$"

Route36NationalParkGate_BugCatchingContestant3BStillCompetingText:
	.string "NICK: Maybe you\n"
	.string "get a higher score\p"
	.string "for a POKéMON of\n"
	.string "an unusual color.$"

Route36NationalParkGate_BugCatchingContestant4BScript::
	lock
	faceplayer
	goto_if_unset FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, Route36NationalParkGate_BugCatchingContestant4BScript_StillCompeting
	message Route36NationalParkGate_BugCatchingContestant4BText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_BugCatchingContestant4BScript_StillCompeting::
	message Route36NationalParkGate_BugCatchingContestant4BStillCompetingText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_BugCatchingContestant4BText:
	.string "WILLIAM: You're\n"
	.string "the winner? What\l"
	.string "did you catch?$"

Route36NationalParkGate_BugCatchingContestant4BStillCompetingText:
	.string "WILLIAM: Well, I'm\n"
	.string "satisfied because\p"
	.string "I caught a POKéMON\n"
	.string "that I wanted.$"

Route36NationalParkGate_BugCatchingContestant5BScript::
	lock
	faceplayer
	goto_if_unset FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, Route36NationalParkGate_BugCatchingContestant5BScript_StillCompeting
	message Route36NationalParkGate_BugCatchingContestant5BText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_BugCatchingContestant5BScript_StillCompeting::
	message Route36NationalParkGate_BugCatchingContestant5BStillCompetingText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_BugCatchingContestant5BText:
	.string "BENNY: Congrats!\n"
	.string "You have earned my\l"
	.string "respect!$"

Route36NationalParkGate_BugCatchingContestant5BStillCompetingText:
	.string "BENNY: I caught a\n"
	.string "SCYTHER before,\l"
	.string "but I didn't win.$"

Route36NationalParkGate_BugCatchingContestant6BScript::
	lock
	faceplayer
	goto_if_unset FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, Route36NationalParkGate_BugCatchingContestant6BScript_StillCompeting
	message Route36NationalParkGate_BugCatchingContestant6BText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_BugCatchingContestant6BScript_StillCompeting::
	message Route36NationalParkGate_BugCatchingContestant6BStillCompetingText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_BugCatchingContestant6BText:
	.string "BARRY: That POKé-\n"
	.string "MON you caught…\l"
	.string "it's awesome!$"

Route36NationalParkGate_BugCatchingContestant6BStillCompetingText:
	.string "BARRY: It's easier\n"
	.string "to win if you get\p"
	.string "a high-level bug\n"
	.string "POKéMON.\p"
	.string "But I think they\n"
	.string "also consider some\l"
	.string "other points.$"

Route36NationalParkGate_BugCatchingContestant7BScript::
	lock
	faceplayer
	goto_if_unset FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, Route36NationalParkGate_BugCatchingContestant7BScript_StillCompeting
	message Route36NationalParkGate_BugCatchingContestant7BText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_BugCatchingContestant7BScript_StillCompeting::
	message Route36NationalParkGate_BugCatchingContestant7BStillCompetingText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_BugCatchingContestant7BText:
	.string "CINDY: You won?\n"
	.string "That's great!\p"
	.string "Do you feel like\n"
	.string "looking for bug\l"
	.string "POKéMON with me?$"

Route36NationalParkGate_BugCatchingContestant7BStillCompetingText:
	.string "CINDY: I really\n"
	.string "love bug POKéMON!$"

Route36NationalParkGate_BugCatchingContestant8BScript::
	lock
	faceplayer
	goto_if_unset FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, Route36NationalParkGate_BugCatchingContestant8BScript_StillCompeting
	message Route36NationalParkGate_BugCatchingContestant8BText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_BugCatchingContestant8BScript_StillCompeting::
	message Route36NationalParkGate_BugCatchingContestant8BStillCompetingText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_BugCatchingContestant8BText:
	.string "JOSH: I… I can't\n"
	.string "believe I lost at\l"
	.string "bug-catching…$"

Route36NationalParkGate_BugCatchingContestant8BStillCompetingText:
	.string "JOSH: I heard that\n"
	.string "somebody won with\l"
	.string "a CATERPIE!$"

Route36NationalParkGate_BugCatchingContestant9BScript::
	lock
	faceplayer
	goto_if_unset FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, Route36NationalParkGate_BugCatchingContestant9BScript_StillCompeting
	message Route36NationalParkGate_BugCatchingContestant9BText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_BugCatchingContestant9BScript_StillCompeting::
	message Route36NationalParkGate_BugCatchingContestant9BStillCompetingText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_BugCatchingContestant9BText:
	.string "SAMUEL: Next time,\n"
	.string "I'm going to win.$"

Route36NationalParkGate_BugCatchingContestant9BStillCompetingText:
	.string "SAMUEL: Darn.\n"
	.string "I thought I would\l"
	.string "score higher…$"

Route36NationalParkGate_BugCatchingContestant10BScript::
	lock
	faceplayer
	goto_if_unset FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, Route36NationalParkGate_BugCatchingContestant10BScript_StillCompeting
	message Route36NationalParkGate_BugCatchingContestant10BText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_BugCatchingContestant10BScript_StillCompeting::
	message Route36NationalParkGate_BugCatchingContestant10BStillCompetingText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_BugCatchingContestant10BText:
	.string "KIPP: Could you\n"
	.string "give me some tips?\p"
	.string "I want to study\n"
	.string "your style.$"

Route36NationalParkGate_BugCatchingContestant10BStillCompetingText:
	.string "KIPP: I study a\n"
	.string "lot, but that's\p"
	.string "not good enough to\n"
	.string "win.$"

Route36NationalParkGateOfficerScript::
	lock
	faceplayer
	goto_if_set FLAG_ENGINE_DAILY_BUG_CONTEST, Route36NationalParkGate_Route36Officer_ContestHasConcluded
	message Route36NationalParkGateOfficer1SomeMonOnlySeenInParkText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_BugCatchingContestExplanationSign::
	lockall
	message Route36NationalParkGate_BugCatchingContestExplanationText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36NationalParkGate_BugCatchingContestExplanationText:
	.string "The Bug-Catching\n"
	.string "Contest is held on\p"
	.string "Tuesday, Thursday\n"
	.string "and Saturday.\p"
	.string "Not only do you\n"
	.string "earn a prize just\p"
	.string "for participating,\n"
	.string "you also get to\p"
	.string "keep the bug\n"
	.string "POKéMON you may\p"
	.string "have at the end of\n"
	.string "the contest.$"
