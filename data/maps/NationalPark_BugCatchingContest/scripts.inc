NationalPark_BugCatchingContest_MapScripts::
	.byte 0


NationalParkBugContestParlyzHeal::
	finditem ITEM_PARALYZE_HEAL
	return


NationalParkBugContestTMDig::
	finditem ITEM_TM28_DIG
	return


NationalParkBugContestRelaxationSquareSign::
	msgbox NationalParkBugContestRelaxationSquareSign_Text_0, MSGBOX_SIGN
	return


NationalParkBugContestBattleNoticeSign::
	msgbox NationalParkBugContestBattleNoticeSign_Text_0, MSGBOX_SIGN
	return


NationalParkBugContestTrainerTipsSign::
	msgbox NationalParkBugContestTrainerTipsSign_Text_0, MSGBOX_SIGN
	return


NationalParkBugContest_BugCatchingContestant1AScript::
	lock
	faceplayer
	message NationalParkBugContest_BugCatchingContestant1AText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

NationalParkBugContest_BugCatchingContestant1AText:
	.string "DON: I'm going to\n"
	.string "win! Don't bother\l"
	.string "me.$"

NationalParkBugContest_BugCatchingContestant2AScript::
	lock
	faceplayer
	message NationalParkBugContest_BugCatchingContestant2AText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

NationalParkBugContest_BugCatchingContestant2AText:
	.string "ED: My PARASECT\n"
	.string "puts POKéMON to\l"
	.string "sleep with SPORE.$"

NationalParkBugContest_BugCatchingContestant3AScript::
	lock
	faceplayer
	message NationalParkBugContest_BugCatchingContestant3AText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

NationalParkBugContest_BugCatchingContestant3AText:
	.string "NICK: I'm raising\n"
	.string "fast POKéMON for\l"
	.string "battles.$"

NationalParkBugContest_BugCatchingContestant4AScript::
	lock
	faceplayer
	message NationalParkBugContest_BugCatchingContestant4AText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

NationalParkBugContest_BugCatchingContestant4AText:
	.string "WILLIAM: I'm not\n"
	.string "concerned about\l"
	.string "winning.\p"
	.string "I'm just looking\n"
	.string "for rare POKéMON.$"

NationalParkBugContest_BugCatchingContestant5AScript::
	lock
	faceplayer
	message NationalParkBugContest_BugCatchingContestant5AText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

NationalParkBugContest_BugCatchingContestant5AText:
	.string "BENNY: Ssh! You'll\n"
	.string "scare off SCYTHER.\p"
	.string "I'll talk to you\n"
	.string "later.$"

NationalParkBugContest_BugCatchingContestant6AScript::
	lock
	faceplayer
	message NationalParkBugContest_BugCatchingContestant6AText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

NationalParkBugContest_BugCatchingContestant6AText:
	.string "BARRY: You should\n"
	.string "weaken bug POKéMON\p"
	.string "first, then throw\n"
	.string "a BALL.$"

NationalParkBugContest_BugCatchingContestant7AScript::
	lock
	faceplayer
	message NationalParkBugContest_BugCatchingContestant7AText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

NationalParkBugContest_BugCatchingContestant7AText:
	.string "CINDY: I love bug\n"
	.string "POKéMON.\p"
	.string "I guess you must\n"
	.string "like them too.$"

NationalParkBugContest_BugCatchingContestant8AScript::
	lock
	faceplayer
	message NationalParkBugContest_BugCatchingContestant8AText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

NationalParkBugContest_BugCatchingContestant8AText:
	.string "JOSH: I've been\n"
	.string "collecting bug\p"
	.string "POKéMON since I\n"
	.string "was just a baby.\p"
	.string "There's no way I'm\n"
	.string "going to lose!$"

NationalParkBugContest_BugCatchingContestant9AScript::
	lock
	faceplayer
	message NationalParkBugContest_BugCatchingContestant9AText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

NationalParkBugContest_BugCatchingContestant9AText:
	.string "SAMUEL: If you've\n"
	.string "got the time to\p"
	.string "chat, go find some\n"
	.string "bug POKéMON.$"

NationalParkBugContest_BugCatchingContestant10AScript::
	lock
	faceplayer
	message NationalParkBugContest_BugCatchingContestant10AText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

NationalParkBugContest_BugCatchingContestant10AText:
	.string "KIPP: I've studied\n"
	.string "about bug POKéMON\l"
	.string "a lot.\p"
	.string "I'm going to win\n"
	.string "for sure.$"

NationalParkBugContestRelaxationSquareSign_Text_0:
	.string "RELAXATION SQUARE\n"
	.string "NATIONAL PARK$"

NationalParkBugContestBattleNoticeSign_Text_0:
	.string "What is this\n"
	.string "notice?\p"
	.string "Please battle only\n"
	.string "in the grass.\p"
	.string "NATIONAL PARK\n"
	.string "WARDEN'S OFFICE$"

NationalParkBugContestTrainerTipsSign_Text_0:
	.string "TRAINER TIPS\p"
	.string "Print out MAIL by\n"
	.string "opening it then\l"
	.string "pressing START.$"
