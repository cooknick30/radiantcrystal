Route2_MapScripts::
	.byte 0


Route2DireHit::
	finditem ITEM_DIRE_HIT
	return


Route2MaxPotion::
	finditem ITEM_MAX_POTION
	return


Route2Carbos::
	finditem ITEM_CARBOS
	return


Route2Elixer::
	finditem ITEM_ELIXIR
	return


Route2Sign::
	msgbox Route2Sign_Text_0, MSGBOX_SIGN
	return


Route2DiglettsCaveSign::
	msgbox Route2DiglettsCaveSign_Text_0, MSGBOX_SIGN
	return


Route2_TrainerBugCatcherRob::
	trainerbattle_single TRAINER_BUG_CATCHER_ROB, Route2_BugCatcherRobSeenText, Route2_BugCatcherRobBeatenText
	goto Route2_TrainerBugCatcherRob_Script

Route2_BugCatcherRobSeenText:
	.string "My bug POKéMON are\n"
	.string "tough. Prepare to\l"
	.string "lose!$"

Route2_BugCatcherRobBeatenText:
	.string "I was whipped…$"

Route2_TrainerBugCatcherRob_Script::
	message Route2_BugCatcherRobAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route2_BugCatcherRobAfterBattleText:
	.string "I'm going to look\n"
	.string "for stronger bug\l"
	.string "POKéMON.$"

Route2_TrainerBugCatcherEd::
	trainerbattle_single TRAINER_BUG_CATCHER_ED, Route2_BugCatcherEdSeenText, Route2_BugCatcherEdBeatenText
	goto Route2_TrainerBugCatcherEd_Script

Route2_BugCatcherEdSeenText:
	.string "If you walk in\n"
	.string "tall grass wearing\p"
	.string "shorts, do you get\n"
	.string "nicks and cuts?$"

Route2_BugCatcherEdBeatenText:
	.string "Ouch, ouch, ouch!$"

Route2_TrainerBugCatcherEd_Script::
	message Route2_BugCatcherEdAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route2_BugCatcherEdAfterBattleText:
	.string "They'll really\n"
	.string "sting when you\l"
	.string "take a bath.$"

Route2_TrainerBugCatcherDoug::
	trainerbattle_single TRAINER_BUG_CATCHER_DOUG, Route2_BugCatcherDougSeenText, Route2_BugCatcherDougBeatenText
	goto Route2_TrainerBugCatcherDoug_Script

Route2_BugCatcherDougSeenText:
	.string "Why don't girls\n"
	.string "like bug POKéMON?$"

Route2_BugCatcherDougBeatenText:
	.string "No good!$"

Route2_TrainerBugCatcherDoug_Script::
	message Route2_BugCatcherDougAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route2_BugCatcherDougAfterBattleText:
	.string "Bug POKéMON squish\n"
	.string "like plush toys\p"
	.string "when you squeeze\n"
	.string "their bellies.\p"
	.string "I love how they\n"
	.string "feel!$"

Route2Sign_Text_0:
	.string "ROUTE 2\p"
	.string "VIRIDIAN CITY -\n"
	.string "PEWTER CITY$"

Route2DiglettsCaveSign_Text_0:
	.string "DIGLETT'S CAVE$"
