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


Route2FruitTree::
	setvar VAR_0x8004, 25
	goto Crystal_EventScript_FruitTree
	return


Route2Sign::
	msgbox Route2_Text_Route2SignText, MSGBOX_SIGN
	return


Route2DiglettsCaveSign::
	msgbox Route2_Text_Route2DiglettsCaveSignText, MSGBOX_SIGN
	return


Route2_TrainerBugCatcherRob::
	trainerbattle_single TRAINER_BUG_CATCHER_ROB, Route2_BugCatcherRobSeenText, Route2_BugCatcherRobBeatenText
	goto Route2_TrainerBugCatcherRob_Script



Route2_TrainerBugCatcherRob_Script::
	message Route2_BugCatcherRobAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route2_TrainerBugCatcherEd::
	trainerbattle_single TRAINER_BUG_CATCHER_ED, Route2_BugCatcherEdSeenText, Route2_BugCatcherEdBeatenText
	goto Route2_TrainerBugCatcherEd_Script



Route2_TrainerBugCatcherEd_Script::
	message Route2_BugCatcherEdAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route2_TrainerBugCatcherDoug::
	trainerbattle_single TRAINER_BUG_CATCHER_DOUG, Route2_BugCatcherDougSeenText, Route2_BugCatcherDougBeatenText
	goto Route2_TrainerBugCatcherDoug_Script



Route2_TrainerBugCatcherDoug_Script::
	message Route2_BugCatcherDougAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
