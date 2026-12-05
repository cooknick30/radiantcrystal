AzaleaTown_Gym_MapScripts::
	.byte 0


AzaleaGymBugsyScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_BUGSY, AzaleaGymBugsyScript_FightDone
	message AzaleaGym_BugsyText_INeverLose
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_BUGSY, AzaleaGym_BugsyText_ResearchIncomplete
	setflag FLAG_BEAT_BUGSY
	message AzaleaGym_Text_ReceivedHiveBadge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	setflag FLAG_BADGE02_GET
	specialvar VAR_RESULT, Crystal_CountBadges
	call AzaleaGymActivateRockets_Call
	goto AzaleaGymBugsyScript_FightDone

AzaleaGymBugsyScript_FightDone::
	goto_if_set FLAG_GOT_TM49_FURY_CUTTER, AzaleaGymBugsyScript_GotFuryCutter
	settrainerflag TRAINER_AMY_AND_MAY_REVERSED
	settrainerflag TRAINER_BENNY
	settrainerflag TRAINER_AL
	settrainerflag TRAINER_JOSH
	message AzaleaGym_BugsyText_HiveBadgeSpeech
	waitmessage
	waitbuttonpress
	giveitem ITEM_TM49_FURY_CUTTER, 1
	compare VAR_RESULT, FALSE
	goto_if_eq AzaleaGymBugsyScript_NoRoomForFuryCutter
	setflag FLAG_GOT_TM49_FURY_CUTTER
	message AzaleaGym_BugsyText_FuryCutterSpeech
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

AzaleaGym_BugsyText_INeverLose:
	.string "I'm BUGSY!\n"
	.string "I never lose when\p"
	.string "it comes to bug\n"
	.string "POKéMON.\p"
	.string "My research is\n"
	.string "going to make me\p"
	.string "the authority on\n"
	.string "bug POKéMON!\p"
	.string "Let me demonstrate\n"
	.string "what I've learned\l"
	.string "from my studies.$"

AzaleaGym_BugsyText_ResearchIncomplete:
	.string "Whoa, amazing!\n"
	.string "You're an expert\l"
	.string "on POKéMON!\p"
	.string "My research isn't\n"
	.string "complete yet.\p"
	.string "OK, you win. Take\n"
	.string "this BADGE.$"

AzaleaGym_Text_ReceivedHiveBadge:
	.string "{PLAYER} received\n"
	.string "HIVEBADGE.$"

AzaleaGymActivateRockets_Call::
	compare VAR_RESULT, 7
	goto_if_eq AzaleaGymActivateRockets_RadioTowerRockets_Call
	compare VAR_RESULT, 6
	goto_if_eq AzaleaGymActivateRockets_GoldenrodRockets_Call
	return

AzaleaGymBugsyScript_GotFuryCutter::
	message AzaleaGym_BugsyText_BugMonsAreDeep
	waitmessage
	waitbuttonpress
	goto AzaleaGymBugsyScript_NoRoomForFuryCutter

AzaleaGym_BugsyText_HiveBadgeSpeech:
	.string "Do you know the\n"
	.string "benefits of HIVE-\l"
	.string "BADGE?\p"
	.string "If you have it,\n"
	.string "POKéMON up to L30\p"
	.string "will obey you,\n"
	.string "even traded ones.\p"
	.string "POKéMON that know\n"
	.string "CUT will be able\p"
	.string "to use it outside\n"
	.string "of battle too.\p"
	.string "Here, I also want\n"
	.string "you to have this.$"

AzaleaGymBugsyScript_NoRoomForFuryCutter::
	closemessage
	releaseall
	end

AzaleaGym_BugsyText_FuryCutterSpeech:
	.string "TM49 contains\n"
	.string "FURY CUTTER.\p"
	.string "If you don't miss,\n"
	.string "it gets stronger\l"
	.string "every turn.\p"
	.string "The longer your\n"
	.string "battle goes, the\l"
	.string "better it gets.\p"
	.string "Isn't that great?\n"
	.string "I discovered it!$"

AzaleaGymActivateRockets_RadioTowerRockets_Call::
	goto Crystal_Std_RadioTowerRocketsScript_Call

AzaleaGymActivateRockets_GoldenrodRockets_Call::
	goto Crystal_Std_GoldenrodRocketsScript_Call

AzaleaGym_BugsyText_BugMonsAreDeep:
	.string "Bug POKéMON are\n"
	.string "deep. There are\p"
	.string "many mysteries to\n"
	.string "be explored.\p"
	.string "Study your favor-\n"
	.string "ites thoroughly.$"

AzaleaGym_TrainerBugCatcherBenny::
	trainerbattle_single TRAINER_BENNY, AzaleaGym_BugCatcherBennySeenText, AzaleaGym_BugCatcherBennyBeatenText
	goto AzaleaGym_TrainerBugCatcherBenny_AfterScript

AzaleaGym_BugCatcherBennySeenText:
	.string "Bug POKéMON evolve\n"
	.string "young. So they get\p"
	.string "stronger that much\n"
	.string "faster.$"

AzaleaGym_BugCatcherBennyBeatenText:
	.string "Just evolving\n"
	.string "isn't enough!$"

AzaleaGym_TrainerBugCatcherBenny_AfterScript::
	message AzaleaGym_BugCatcherBennyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

AzaleaGym_BugCatcherBennyAfterBattleText:
	.string "POKéMON become\n"
	.string "stronger if they\l"
	.string "evolve. Really!$"

AzaleaGym_TrainerBugCatcherAl::
	trainerbattle_single TRAINER_AL, AzaleaGym_BugCatcherAlSeenText, AzaleaGym_BugCatcherAlBeatenText
	goto AzaleaGym_TrainerBugCatcherAl_AfterScript

AzaleaGym_BugCatcherAlSeenText:
	.string "Bug POKéMON are\n"
	.string "cool and tough!\p"
	.string "I'll prove it to\n"
	.string "you!$"

AzaleaGym_BugCatcherAlBeatenText:
	.string "You proved how\n"
	.string "tough you are…$"

AzaleaGym_TrainerBugCatcherAl_AfterScript::
	message AzaleaGym_BugCatcherAlAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

AzaleaGym_BugCatcherAlAfterBattleText:
	.string "They're so cool,\n"
	.string "but most girls\p"
	.string "don't like bug\n"
	.string "POKéMON.\p"
	.string "I don't know why…$"

AzaleaGym_TrainerBugCatcherJosh::
	trainerbattle_single TRAINER_JOSH, AzaleaGym_BugCatcherJoshSeenText, AzaleaGym_BugCatcherJoshBeatenText
	goto AzaleaGym_TrainerBugCatcherJosh_AfterScript

AzaleaGym_BugCatcherJoshSeenText:
	.string "You saved all the\n"
	.string "SLOWPOKE? Whew,\l"
	.string "you're mighty!\p"
	.string "But my grown-up\n"
	.string "POKéMON are pretty\l"
	.string "tough too!$"

AzaleaGym_BugCatcherJoshBeatenText:
	.string "Urrgggh!$"

AzaleaGym_TrainerBugCatcherJosh_AfterScript::
	message AzaleaGym_BugCatcherJoshAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

AzaleaGym_BugCatcherJoshAfterBattleText:
	.string "I guess I should\n"
	.string "teach them better\l"
	.string "moves…$"

AzaleaGym_TrainerTwinsAmyandmay1::
	trainerbattle_single TRAINER_AMY_AND_MAY, AzaleaGym_TwinsAmyandmay1SeenText, AzaleaGym_TwinsAmyandmay1BeatenText
	goto AzaleaGym_TrainerTwinsAmyandmay1_AfterScript

AzaleaGym_TwinsAmyandmay1SeenText:
	.string "AMY: Hi! Are you\n"
	.string "challenging the\l"
	.string "LEADER? No way!$"

AzaleaGym_TwinsAmyandmay1BeatenText:
	.string "AMY & MAY: Oh,\n"
	.string "double goodness!$"

AzaleaGym_TrainerTwinsAmyandmay1_AfterScript::
	message AzaleaGym_TwinsAmyandmay1AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

AzaleaGym_TwinsAmyandmay1AfterBattleText:
	.string "AMY: You're\n"
	.string "really strong!$"

AzaleaGym_TrainerTwinsAmyandmay2::
	trainerbattle_single TRAINER_AMY_AND_MAY_REVERSED, AzaleaGym_TwinsAmyandmay2SeenText, AzaleaGym_TwinsAmyandmay2BeatenText
	goto AzaleaGym_TrainerTwinsAmyandmay2_AfterScript

AzaleaGym_TwinsAmyandmay2SeenText:
	.string "MAY: You want to\n"
	.string "see the LEADER?\l"
	.string "We come first!$"

AzaleaGym_TwinsAmyandmay2BeatenText:
	.string "AMY & MAY: Oh,\n"
	.string "double goodness!$"

AzaleaGym_TrainerTwinsAmyandmay2_AfterScript::
	message AzaleaGym_TwinsAmyandmay2AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

AzaleaGym_TwinsAmyandmay2AfterBattleText:
	.string "MAY: Our bug POKé-\n"
	.string "MON lost! Oh, what\l"
	.string "a shame.$"

AzaleaGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_BUGSY, AzaleaGymGuideScript_AzaleaGymGuideWinScript
	message AzaleaGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

AzaleaGymGuideScript_AzaleaGymGuideWinScript::
	message AzaleaGymGuideWinText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

AzaleaGymGuideText:
	.string "Yo, challenger!\p"
	.string "BUGSY's young, but\n"
	.string "his knowledge of\p"
	.string "bug POKéMON is for\n"
	.string "real.\p"
	.string "It's going to be\n"
	.string "tough without my\l"
	.string "advice.\p"
	.string "Let's see… Bug\n"
	.string "POKéMON don't like\l"
	.string "fire.\p"
	.string "Flying-type moves\n"
	.string "are super-effec-\l"
	.string "tive too.$"

AzaleaGymGuideWinText:
	.string "Well done! That\n"
	.string "was a great clash\p"
	.string "of talented young\n"
	.string "trainers.\p"
	.string "With people like\n"
	.string "you, the future of\l"
	.string "POKéMON is bright!$"

AzaleaGymStatue::
	lockall
	goto_if_set FLAG_BADGE02_GET, AzaleaGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

AzaleaGym_TrainerName_BUGSY1:
	.string "BUGSY$"

AzaleaGymStatue_Beaten::
	bufferstring 1, AzaleaGym_TrainerName_BUGSY1
	goto Crystal_Std_GymStatue2Script
