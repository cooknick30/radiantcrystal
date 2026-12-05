Route19_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, Route19ClearRocksCallback_Callback
	.byte 0


Route19Sign::
	msgbox Route19Sign_Text_0, MSGBOX_SIGN
	return


CarefulSwimmingSign::
	msgbox CarefulSwimmingSign_Text_0, MSGBOX_SIGN
	return


Route19ClearRocksCallback_Callback::
	goto_if_set FLAG_CINNABAR_ROCKS_CLEARED, Route19ClearRocksCallback_Done_Callback
	setmetatile 6, 6, 777, TRUE
	setmetatile 7, 6, 778, TRUE
	setmetatile 6, 7, 779, TRUE
	setmetatile 7, 7, 780, TRUE
	setmetatile 8, 6, 777, TRUE
	setmetatile 9, 6, 778, TRUE
	setmetatile 8, 7, 779, TRUE
	setmetatile 9, 7, 780, TRUE
	setmetatile 10, 6, 777, TRUE
	setmetatile 11, 6, 778, TRUE
	setmetatile 10, 7, 779, TRUE
	setmetatile 11, 7, 780, TRUE
	setmetatile 12, 8, 777, TRUE
	setmetatile 13, 8, 778, TRUE
	setmetatile 12, 9, 779, TRUE
	setmetatile 13, 9, 780, TRUE
	setmetatile 4, 8, 777, TRUE
	setmetatile 5, 8, 778, TRUE
	setmetatile 4, 9, 779, TRUE
	setmetatile 5, 9, 780, TRUE
	setmetatile 10, 10, 777, TRUE
	setmetatile 11, 10, 778, TRUE
	setmetatile 10, 11, 779, TRUE
	setmetatile 11, 11, 780, TRUE
	goto Route19ClearRocksCallback_Done_Callback

Route19ClearRocksCallback_Done_Callback::
	end

Route19_TrainerSwimmerfDawn::
	trainerbattle_single TRAINER_SWIMMER_F_DAWN, Route19_SwimmerfDawnSeenText, Route19_SwimmerfDawnBeatenText
	goto Route19_TrainerSwimmerfDawn_Script

Route19_SwimmerfDawnSeenText:
	.string "I'm disgusted by\n"
	.string "wimpy people!$"

Route19_SwimmerfDawnBeatenText:
	.string "I could beat you\n"
	.string "at swimming…$"

Route19_TrainerSwimmerfDawn_Script::
	message Route19_SwimmerfDawnAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route19_SwimmerfDawnAfterBattleText:
	.string "It's a quick swim\n"
	.string "between FUCHSIA\p"
	.string "and SEAFOAM IS-\n"
	.string "LANDS…\p"
	.string "Sheesh, some big\n"
	.string "man my boyfriend\p"
	.string "is! What a wimp!$"

Route19_TrainerSwimmermHarold::
	trainerbattle_single TRAINER_SWIMMER_M_HAROLD, Route19_SwimmermHaroldSeenText, Route19_SwimmermHaroldBeatenText
	goto Route19_TrainerSwimmermHarold_Script

Route19_SwimmermHaroldSeenText:
	.string "Have you ever gone\n"
	.string "swimming in the\l"
	.string "sea at night?$"

Route19_SwimmermHaroldBeatenText:
	.string "Glub…$"

Route19_TrainerSwimmermHarold_Script::
	message Route19_SwimmermHaroldAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route19_SwimmermHaroldAfterBattleText:
	.string "At night, the sea\n"
	.string "turns black. It\p"
	.string "feels like it will\n"
	.string "swallow you up.$"

Route19_TrainerSwimmermJerome::
	trainerbattle_single TRAINER_SWIMMER_M_JEROME, Route19_SwimmermJeromeSeenText, Route19_SwimmermJeromeBeatenText
	goto Route19_TrainerSwimmermJerome_Script

Route19_SwimmermJeromeSeenText:
	.string "Swimming?\n"
	.string "I'm lousy at it.\p"
	.string "I'm just splashing\n"
	.string "around in these\l"
	.string "shallow waters.$"

Route19_SwimmermJeromeBeatenText:
	.string "I thought I could\n"
	.string "win.$"

Route19_TrainerSwimmermJerome_Script::
	message Route19_SwimmermJeromeAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route19_SwimmermJeromeAfterBattleText:
	.string "I might be bad at\n"
	.string "swimming, but I\l"
	.string "love the sea.$"

Route19_TrainerSwimmermTucker::
	trainerbattle_single TRAINER_SWIMMER_M_TUCKER, Route19_SwimmermTuckerSeenText, Route19_SwimmermTuckerBeatenText
	goto Route19_TrainerSwimmermTucker_Script

Route19_SwimmermTuckerSeenText:
	.string "Pant, pant…\n"
	.string "Just… a little…\p"
	.string "farther… to…\n"
	.string "FUCHSIA…$"

Route19_SwimmermTuckerBeatenText:
	.string "I'm drowning!$"

Route19_TrainerSwimmermTucker_Script::
	message Route19_SwimmermTuckerAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route19_SwimmermTuckerAfterBattleText:
	.string "I… asked my girl-\n"
	.string "friend to swim to\l"
	.string "FUCHSIA… Gasp…$"

Route19Fisher1Script::
	lock
	faceplayer
	goto_if_set FLAG_CINNABAR_ROCKS_CLEARED, Route19Fisher1Script_RocksCleared
	message Route19Fisher1Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route19Fisher1Script_RocksCleared::
	message Route19Fisher1Text_RocksCleared
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route19Fisher1Text:
	.string "Sorry. This road\n"
	.string "is closed for\l"
	.string "construction.\p"
	.string "If you want to get\n"
	.string "to CINNABAR, you'd\p"
	.string "better go south\n"
	.string "from PALLET TOWN.$"

Route19Fisher1Text_RocksCleared:
	.string "I'm all sweaty.\n"
	.string "Time for a swim!$"

Route19Fisher2Script::
	lock
	faceplayer
	goto_if_set FLAG_CINNABAR_ROCKS_CLEARED, Route19Fisher2Script_RocksCleared
	message Route19Fisher2Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route19Fisher2Script_RocksCleared::
	message Route19Fisher2Text_RocksCleared
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route19Fisher2Text:
	.string "Who knows how long\n"
	.string "it would take to\l"
	.string "move this boulder…$"

Route19Fisher2Text_RocksCleared:
	.string "The roadwork is\n"
	.string "finally finished.\p"
	.string "Now I can go\n"
	.string "fishing again.$"

Route19Sign_Text_0:
	.string "ROUTE 19\p"
	.string "FUCHSIA CITY -\n"
	.string "SEAFOAM ISLANDS$"

CarefulSwimmingSign_Text_0:
	.string "Please be careful\n"
	.string "if you are swim-\l"
	.string "ming to SEAFOAM\l"
	.string "ISLANDS.\p"
	.string "FUCHSIA POLICE$"
