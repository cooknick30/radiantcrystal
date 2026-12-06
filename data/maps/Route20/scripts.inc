Route20_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route20ClearRocksCallback_Callback
	.byte 0


CinnabarGymSign::
	msgbox Route20_Text_CinnabarGymSignText, MSGBOX_SIGN
	return


Route20ClearRocksCallback_Callback::
	setflag FLAG_CINNABAR_ROCKS_CLEARED
	end

Route20_TrainerSwimmerfNicole::
	trainerbattle_single TRAINER_SWIMMER_F_NICOLE, Route20_SwimmerfNicoleSeenText, Route20_SwimmerfNicoleBeatenText
	goto Route20_TrainerSwimmerfNicole_Script



Route20_TrainerSwimmerfNicole_Script::
	message Route20_SwimmerfNicoleAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route20_TrainerSwimmerfLori::
	trainerbattle_single TRAINER_SWIMMER_F_LORI, Route20_SwimmerfLoriSeenText, Route20_SwimmerfLoriBeatenText
	goto Route20_TrainerSwimmerfLori_Script



Route20_TrainerSwimmerfLori_Script::
	message Route20_SwimmerfLoriAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route20_TrainerSwimmermCameron::
	trainerbattle_single TRAINER_SWIMMER_M_CAMERON, Route20_SwimmermCameronSeenText, Route20_SwimmermCameronBeatenText
	goto Route20_TrainerSwimmermCameron_Script



Route20_TrainerSwimmermCameron_Script::
	message Route20_SwimmermCameronAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
