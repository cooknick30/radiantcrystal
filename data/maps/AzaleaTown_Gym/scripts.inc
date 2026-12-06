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


AzaleaGymBugsyScript_NoRoomForFuryCutter::
	closemessage
	releaseall
	end


AzaleaGymActivateRockets_RadioTowerRockets_Call::
	goto Crystal_Std_RadioTowerRocketsScript_Call

AzaleaGymActivateRockets_GoldenrodRockets_Call::
	goto Crystal_Std_GoldenrodRocketsScript_Call


AzaleaGym_TrainerBugCatcherBenny::
	trainerbattle_single TRAINER_BENNY, AzaleaGym_BugCatcherBennySeenText, AzaleaGym_BugCatcherBennyBeatenText
	goto AzaleaGym_TrainerBugCatcherBenny_AfterScript



AzaleaGym_TrainerBugCatcherBenny_AfterScript::
	message AzaleaGym_BugCatcherBennyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


AzaleaGym_TrainerBugCatcherAl::
	trainerbattle_single TRAINER_AL, AzaleaGym_BugCatcherAlSeenText, AzaleaGym_BugCatcherAlBeatenText
	goto AzaleaGym_TrainerBugCatcherAl_AfterScript



AzaleaGym_TrainerBugCatcherAl_AfterScript::
	message AzaleaGym_BugCatcherAlAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


AzaleaGym_TrainerBugCatcherJosh::
	trainerbattle_single TRAINER_JOSH, AzaleaGym_BugCatcherJoshSeenText, AzaleaGym_BugCatcherJoshBeatenText
	goto AzaleaGym_TrainerBugCatcherJosh_AfterScript



AzaleaGym_TrainerBugCatcherJosh_AfterScript::
	message AzaleaGym_BugCatcherJoshAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


AzaleaGym_TrainerTwinsAmyandmay1::
	trainerbattle_single TRAINER_AMY_AND_MAY, AzaleaGym_TwinsAmyandmay1SeenText, AzaleaGym_TwinsAmyandmay1BeatenText
	goto AzaleaGym_TrainerTwinsAmyandmay1_AfterScript



AzaleaGym_TrainerTwinsAmyandmay1_AfterScript::
	message AzaleaGym_TwinsAmyandmay1AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


AzaleaGym_TrainerTwinsAmyandmay2::
	trainerbattle_single TRAINER_AMY_AND_MAY_REVERSED, AzaleaGym_TwinsAmyandmay2SeenText, AzaleaGym_TwinsAmyandmay2BeatenText
	goto AzaleaGym_TrainerTwinsAmyandmay2_AfterScript



AzaleaGym_TrainerTwinsAmyandmay2_AfterScript::
	message AzaleaGym_TwinsAmyandmay2AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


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



AzaleaGymStatue::
	lockall
	goto_if_set FLAG_BADGE02_GET, AzaleaGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

AzaleaGym_TrainerName_BUGSY1:
	.string "BUGSY$"

AzaleaGymStatue_Beaten::
	bufferstring 1, AzaleaGym_TrainerName_BUGSY1
	goto Crystal_Std_GymStatue2Script
