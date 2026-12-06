Route19_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, Route19ClearRocksCallback_Callback
	.byte 0


Route19Sign::
	msgbox Route19_Text_Route19SignText, MSGBOX_SIGN
	return


CarefulSwimmingSign::
	msgbox Route19_Text_CarefulSwimmingSignText, MSGBOX_SIGN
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



Route19_TrainerSwimmerfDawn_Script::
	message Route19_SwimmerfDawnAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route19_TrainerSwimmermHarold::
	trainerbattle_single TRAINER_SWIMMER_M_HAROLD, Route19_SwimmermHaroldSeenText, Route19_SwimmermHaroldBeatenText
	goto Route19_TrainerSwimmermHarold_Script



Route19_TrainerSwimmermHarold_Script::
	message Route19_SwimmermHaroldAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route19_TrainerSwimmermJerome::
	trainerbattle_single TRAINER_SWIMMER_M_JEROME, Route19_SwimmermJeromeSeenText, Route19_SwimmermJeromeBeatenText
	goto Route19_TrainerSwimmermJerome_Script



Route19_TrainerSwimmermJerome_Script::
	message Route19_SwimmermJeromeAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route19_TrainerSwimmermTucker::
	trainerbattle_single TRAINER_SWIMMER_M_TUCKER, Route19_SwimmermTuckerSeenText, Route19_SwimmermTuckerBeatenText
	goto Route19_TrainerSwimmermTucker_Script



Route19_TrainerSwimmermTucker_Script::
	message Route19_SwimmermTuckerAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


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
