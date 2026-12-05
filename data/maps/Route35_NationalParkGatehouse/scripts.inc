Route35_NationalParkGatehouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route35NationalParkGate_MAP_SCRIPT_ON_TRANSITION_Chain
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route35_NationalParkGatehouse_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

Route35_NationalParkGatehouse_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_ROUTE_35_NATIONAL_PARK_GATE, SCENE_ROUTE35NATIONALPARKGATE_LEAVE_CONTEST_EARLY, Route35NationalParkGateLeaveContestEarlyScene
	.2byte 0


Route35NationalParkGateYoungsterScript::
	msgbox Route35NationalParkGateYoungsterScript_Text_0, MSGBOX_NPC
	return


BugCatchingContestExplanationSign::
	msgbox BugCatchingContestExplanationSign_Text_0, MSGBOX_SIGN
	return


Route35NationalParkGateLeaveContestEarlyScene::
	lockall
	goto Route35NationalParkGateLeavingContestEarlyScript

Route35NationalParkGateLeavingContestEarlyScript::
	applymovement OBJ_EVENT_ID_PLAYER, Route35NationalParkGatePlayerApproachOfficer1Movement
	waitmovement 0
	turnobject 1, DIR_EAST
	specialvar VAR_RESULT, Crystal_GetContestMinutes
	addvar VAR_RESULT, 1
	buffernumberstring 0, VAR_RESULT
	message Route35NationalParkGateOfficer1WantToFinishText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq Route35NationalParkGateLeavingContestEarlyScript_GoBackToContest
	message Route35NationalParkGateOfficer1WaitAtNorthGateText
	waitmessage
	waitbuttonpress
	closemessage
	goto Crystal_Std_BugContestResultsWarpScript

Route35NationalParkGatePlayerApproachOfficer1Movement:
	walk_down
	face_left
	step_end

Route35NationalParkGateOfficer1WantToFinishText:
	.string "You still have {STR_VAR_1}\n"
	.string "minute(s) left.\p"
	.string "Do you want to\n"
	.string "finish now?$"

Route35NationalParkGateLeavingContestEarlyScript_GoBackToContest::
	message Route35NationalParkGateOfficer1OkGoFinishText
	waitmessage
	waitbuttonpress
	closemessage
	call Route35NationalParkGate_EnterContest_Call
	playse SE_DOOR
	fadescreen FADE_TO_WHITE
	waitse
	warp MAP_NATIONAL_PARK_BUG_CATCHING_CONTEST, 255, 10, 47
	waitstate
	releaseall
	end

Route35NationalParkGateOfficer1WaitAtNorthGateText:
	.string "OK. Please wait at\n"
	.string "the North Gate for\p"
	.string "the announcement\n"
	.string "of the winners.$"

Route35NationalParkGateOfficer1OkGoFinishText:
	.string "OK. Please get\n"
	.string "back outside and\l"
	.string "finish up.$"

Route35NationalParkGate_EnterContest_Call::
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 2
	goto_if_eq Route35NationalParkGate_FacingLeft_Call
	applymovement OBJ_EVENT_ID_PLAYER, Route35NationalParkGatePlayerGoAroundOfficerAndEnterParkMovement
	waitmovement 0
	return

Route35NationalParkGate_FacingLeft_Call::
	applymovement OBJ_EVENT_ID_PLAYER, Route35NationalParkGatePlayerEnterParkMovement
	waitmovement 0
	return

Route35NationalParkGatePlayerGoAroundOfficerAndEnterParkMovement:
	walk_right
	walk_up
	walk_up
	step_end

Route35NationalParkGatePlayerEnterParkMovement:
	walk_up
	step_end

Route35NationalParkGateCheckIfContestRunningCallback_Callback::
	goto_if_set FLAG_ENGINE_BUG_CONTEST_TIMER, Route35NationalParkGate_Route35NationalParkBugContestIsRunningScript_Callback
	setvar VAR_SCENE_ROUTE_35_NATIONAL_PARK_GATE, SCENE_ROUTE35NATIONALPARKGATE_NOOP
	end

Route35NationalParkGate_Route35NationalParkBugContestIsRunningScript_Callback::
	setvar VAR_SCENE_ROUTE_35_NATIONAL_PARK_GATE, SCENE_ROUTE35NATIONALPARKGATE_LEAVE_CONTEST_EARLY
	end

Route35NationalParkGateCheckIfContestAvailableCallback_Callback::
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 2
	goto_if_eq Route35NationalParkGateCheckIfContestAvailableCallback_SetContestOfficer_Callback
	compare VAR_RESULT, 4
	goto_if_eq Route35NationalParkGateCheckIfContestAvailableCallback_SetContestOfficer_Callback
	compare VAR_RESULT, 6
	goto_if_eq Route35NationalParkGateCheckIfContestAvailableCallback_SetContestOfficer_Callback
	goto_if_set FLAG_ENGINE_BUG_CONTEST_TIMER, Route35NationalParkGate_Route35NationalParkBugContestIsRunningScript_Callback
	setflag FLAG_ROUTE_35_NATIONAL_PARK_GATE_OFFICER_CONTEST_DAY
	clearflag FLAG_ROUTE_35_NATIONAL_PARK_GATE_YOUNGSTER
	clearflag FLAG_ROUTE_35_NATIONAL_PARK_GATE_OFFICER_NOT_CONTEST_DAY
	end

Route35NationalParkGateCheckIfContestAvailableCallback_SetContestOfficer_Callback::
	clearflag FLAG_ROUTE_35_NATIONAL_PARK_GATE_OFFICER_CONTEST_DAY
	setflag FLAG_ROUTE_35_NATIONAL_PARK_GATE_YOUNGSTER
	setflag FLAG_ROUTE_35_NATIONAL_PARK_GATE_OFFICER_NOT_CONTEST_DAY
	end

Route35NationalParkGate_MAP_SCRIPT_ON_TRANSITION_Chain::
	call Route35NationalParkGateCheckIfContestRunningCallback_Callback_Ret
	goto Route35NationalParkGateCheckIfContestAvailableCallback_Callback

Route35NationalParkGateCheckIfContestRunningCallback_Callback_Ret::
	call Route35NationalParkGateCheckIfContestRunningCallback_Callback
	return

Route35NationalParkGate_Route35OfficerScriptContest::
	lock
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 0
	goto_if_eq Route35NationalParkGate_NoContestToday
	compare VAR_RESULT, 1
	goto_if_eq Route35NationalParkGate_NoContestToday
	compare VAR_RESULT, 3
	goto_if_eq Route35NationalParkGate_NoContestToday
	compare VAR_RESULT, 5
	goto_if_eq Route35NationalParkGate_NoContestToday
	faceplayer
	goto_if_set FLAG_ENGINE_DAILY_BUG_CONTEST, Route35NationalParkGate_ContestIsOver
	call Route35NationalParkGate_GetDayOfWeek_Call
	message Route35NationalParkGateOfficer1AskToParticipateText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq Route35NationalParkGate_DeclinedToParticipate
	getpartysize
	compare VAR_RESULT, 1
	goto_if_gt Route35NationalParkGate_LeaveTheRestBehind
	specialvar VAR_RESULT, Crystal_ContestDropOffMons
	clearflag FLAG_LEFT_MONS_WITH_CONTEST_OFFICER
	goto Route35NationalParkGate_OkayToProceed

Route35NationalParkGate_NoContestToday::
	faceplayer
	message Route35NationalParkGateOfficer1WeHoldContestsText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route35NationalParkGate_ContestIsOver::
	message Route35NationalParkGateOfficer1ContestIsOverText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route35NationalParkGate_GetDayOfWeek_Call::
	goto Crystal_Std_DayToTextScript_Call

Route35NationalParkGateOfficer1AskToParticipateText:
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

Route35NationalParkGate_DeclinedToParticipate::
	message Route35NationalParkGateOfficer1TakePartInFutureText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route35NationalParkGate_LeaveTheRestBehind::
	getpartysize
	compare VAR_RESULT, 6
	goto_if_lt Route35NationalParkGate_LessThanFullParty
	specialvar VAR_RESULT, Crystal_GetBoxSpace
	compare VAR_RESULT, 0
	goto_if_eq Route35NationalParkGate_NoRoomInBox
	goto Route35NationalParkGate_LessThanFullParty

Route35NationalParkGate_OkayToProceed::
	setflag FLAG_ENGINE_BUG_CONTEST_TIMER
	fadedefaultbgm
	message Route35NationalParkGateOfficer1GiveParkBallsText
	waitmessage
	waitbuttonpress
	message Route35NationalParkGatePlayerReceivedParkBallsText
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	message Route35NationalParkGateOfficer1ExplainsRulesText
	waitmessage
	waitbuttonpress
	closemessage
	special Crystal_GiveParkBalls
	call Route35NationalParkGate_EnterContest_Call
	playse SE_DOOR
	fadescreen FADE_TO_WHITE
	waitse
	special Crystal_SelectRandomBugContestContestants
	warp MAP_NATIONAL_PARK_BUG_CATCHING_CONTEST, 255, 10, 47
	waitstate
	releaseall
	end

Route35NationalParkGateOfficer1WeHoldContestsText:
	.string "We hold Contests\n"
	.string "regularly in the\p"
	.string "PARK. You should\n"
	.string "give it a shot.$"

Route35NationalParkGateOfficer1ContestIsOverText:
	.string "Today's Contest is\n"
	.string "over. We hope you\p"
	.string "will participate\n"
	.string "in the future.$"

Route35NationalParkGateOfficer1TakePartInFutureText:
	.string "OK. We hope you'll\n"
	.string "take part in the\l"
	.string "future.$"

Route35NationalParkGate_LessThanFullParty::
	specialvar VAR_RESULT, Crystal_CheckFirstMonIsEgg
	compare VAR_RESULT, 1
	goto_if_eq Route35NationalParkGate_FirstMonIsEgg
	message Route35NationalParkGateOfficer1AskToUseFirstMonText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq Route35NationalParkGate_DeclinedToLeaveMonsBehind
	specialvar VAR_RESULT, Crystal_ContestDropOffMons
	compare VAR_RESULT, FALSE
	goto_if_ne Route35NationalParkGate_FirstMonIsFainted
	setflag FLAG_LEFT_MONS_WITH_CONTEST_OFFICER
	message Route35NationalParkGateOfficer1WellHoldYourMonText
	waitmessage
	waitbuttonpress
	message Route35NationalParkGatePlayersMonLeftWithHelperText
	waitmessage
	playse SE_SELECT
	waitse
	waitbuttonpress
	goto Route35NationalParkGate_OkayToProceed

Route35NationalParkGate_NoRoomInBox::
	message Route35NationalParkGateOfficer1MakeRoomText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route35NationalParkGateOfficer1GiveParkBallsText:
	.string "Here are the PARK\n"
	.string "BALLS for the\l"
	.string "Contest.$"

Route35NationalParkGatePlayerReceivedParkBallsText:
	.string "{PLAYER} received\n"
	.string "20 PARK BALLS.$"

Route35NationalParkGateOfficer1ExplainsRulesText:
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

Route35NationalParkGate_FirstMonIsEgg::
	message Route35NationalParkGateOfficer1EggAsFirstMonText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route35NationalParkGateOfficer1AskToUseFirstMonText:
	.string "Uh-oh…\p"
	.string "You have more than\n"
	.string "one POKéMON.\p"
	.string "You'll have to use\n"
	.string "{STR_VAR_1}, the\p"
	.string "first POKéMON in\n"
	.string "your party.\p"
	.string "Is that OK with\n"
	.string "you?$"

Route35NationalParkGate_DeclinedToLeaveMonsBehind::
	message Route35NationalParkGateOfficer1ChooseMonAndComeBackText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route35NationalParkGate_FirstMonIsFainted::
	message Route35NationalParkGateOfficer1FirstMonCantBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route35NationalParkGateOfficer1WellHoldYourMonText:
	.string "Fine, we'll hold\n"
	.string "your other POKéMON\l"
	.string "while you compete.$"

Route35NationalParkGatePlayersMonLeftWithHelperText:
	.string "{PLAYER}'s POKéMON\n"
	.string "were left with the\l"
	.string "CONTEST HELPER.$"

Route35NationalParkGateOfficer1MakeRoomText:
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

Route35NationalParkGateOfficer1EggAsFirstMonText:
	.string "Uh-oh…\n"
	.string "You have an EGG as\p"
	.string "the first POKéMON\n"
	.string "in your party.\p"
	.string "Please switch it\n"
	.string "with the POKéMON\p"
	.string "you want to use,\n"
	.string "then come see me.$"

Route35NationalParkGateOfficer1ChooseMonAndComeBackText:
	.string "Please choose the\n"
	.string "POKéMON to be used\p"
	.string "in the Contest,\n"
	.string "then come see me.$"

Route35NationalParkGateOfficer1FirstMonCantBattleText:
	.string "Uh-oh…\n"
	.string "The first POKéMON\p"
	.string "in your party\n"
	.string "can't battle.\p"
	.string "Please switch it\n"
	.string "with the POKéMON\p"
	.string "you want to use,\n"
	.string "then come see me.$"

Route35NationalParkGateOfficerScript::
	lock
	faceplayer
	goto_if_set FLAG_ENGINE_DAILY_BUG_CONTEST, Route35NationalParkGate_ContestIsOver
	message Route35NationalParkGateOfficer1WeHoldContestsText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route35NationalParkGateYoungsterScript_Text_0:
	.string "When is the next\n"
	.string "Bug-Catching Con-\l"
	.string "test going to be?$"

BugCatchingContestExplanationSign_Text_0:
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
