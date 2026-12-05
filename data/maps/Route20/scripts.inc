Route20_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route20ClearRocksCallback_Callback
	.byte 0


CinnabarGymSign::
	msgbox CinnabarGymSign_Text_0, MSGBOX_SIGN
	return


Route20ClearRocksCallback_Callback::
	setflag FLAG_CINNABAR_ROCKS_CLEARED
	end

Route20_TrainerSwimmerfNicole::
	trainerbattle_single TRAINER_SWIMMER_F_NICOLE, Route20_SwimmerfNicoleSeenText, Route20_SwimmerfNicoleBeatenText
	goto Route20_TrainerSwimmerfNicole_Script

Route20_SwimmerfNicoleSeenText:
	.string "I feel so much\n"
	.string "lighter in water.$"

Route20_SwimmerfNicoleBeatenText:
	.string "Oh, no!$"

Route20_TrainerSwimmerfNicole_Script::
	message Route20_SwimmerfNicoleAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route20_SwimmerfNicoleAfterBattleText:
	.string "Swimming exercises\n"
	.string "your full body.\p"
	.string "It's really good\n"
	.string "for you.$"

Route20_TrainerSwimmerfLori::
	trainerbattle_single TRAINER_SWIMMER_F_LORI, Route20_SwimmerfLoriSeenText, Route20_SwimmerfLoriBeatenText
	goto Route20_TrainerSwimmerfLori_Script

Route20_SwimmerfLoriSeenText:
	.string "What an impressive\n"
	.string "collection of GYM\p"
	.string "BADGES. We should\n"
	.string "battle!$"

Route20_SwimmerfLoriBeatenText:
	.string "No!$"

Route20_TrainerSwimmerfLori_Script::
	message Route20_SwimmerfLoriAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route20_SwimmerfLoriAfterBattleText:
	.string "SURF is no longer\n"
	.string "the only HM move\l"
	.string "you use in water.$"

Route20_TrainerSwimmermCameron::
	trainerbattle_single TRAINER_SWIMMER_M_CAMERON, Route20_SwimmermCameronSeenText, Route20_SwimmermCameronBeatenText
	goto Route20_TrainerSwimmermCameron_Script

Route20_SwimmermCameronSeenText:
	.string "I guess it's im-\n"
	.string "possible to swim\p"
	.string "all the way to\n"
	.string "JOHTO.$"

Route20_SwimmermCameronBeatenText:
	.string "Aiyah!$"

Route20_TrainerSwimmermCameron_Script::
	message Route20_SwimmermCameronAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route20_SwimmermCameronAfterBattleText:
	.string "Besides the sea, I\n"
	.string "can also swim in\l"
	.string "ponds and rivers.$"

CinnabarGymSign_Text_0:
	.string "What does this\n"
	.string "sign say?\p"
	.string "CINNABAR GYM\n"
	.string "LEADER: BLAINE$"
