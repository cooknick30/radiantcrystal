VioletCity_Gym_MapScripts::
	.byte 0


VioletGymFalknerScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_FALKNER, VioletGymFalknerScript_FightDone
	message VioletGym_FalknerIntroText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_FALKNER, VioletGym_FalknerWinLossText
	setflag FLAG_BEAT_FALKNER
	message VioletGym_ReceivedZephyrBadgeText
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	setflag FLAG_BADGE01_GET
	specialvar VAR_RESULT, Crystal_CountBadges
	call VioletGymActivateRockets_Call
	goto VioletGymFalknerScript_FightDone

VioletGymFalknerScript_FightDone::
	goto_if_set FLAG_GOT_TM31_MUD_SLAP, VioletGymFalknerScript_SpeechAfterTM
	settrainerflag TRAINER_ROD
	settrainerflag TRAINER_ABE
	setvar VAR_SCENE_ELMS_LAB, SCENE_ELMSLAB_NOOP
	@ TODO: specialphonecall SPECIALCALL_ASSISTANT
	message VioletGym_FalknerZephyrBadgeText
	waitmessage
	waitbuttonpress
	giveitem ITEM_TM31_MUD_SLAP, 1
	compare VAR_RESULT, FALSE
	goto_if_eq VioletGymFalknerScript_NoRoomForMudSlap
	setflag FLAG_GOT_TM31_MUD_SLAP
	message VioletGym_FalknerTMMudSlapText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

VioletGym_FalknerIntroText:
	.string "I'm FALKNER, the\n"
	.string "VIOLET POKéMON GYM\l"
	.string "leader!\p"
	.string "People say you can\n"
	.string "clip flying-type\p"
	.string "POKéMON's wings\n"
	.string "with a jolt of\l"
	.string "electricity…\p"
	.string "I won't allow such\n"
	.string "insults to bird\l"
	.string "POKéMON!\p"
	.string "I'll show you the\n"
	.string "real power of the\p"
	.string "magnificent bird\n"
	.string "POKéMON!$"

VioletGym_FalknerWinLossText:
	.string "…Darn! My dad's\n"
	.string "cherished bird\l"
	.string "POKéMON…\p"
	.string "All right.\n"
	.string "Take this.\p"
	.string "It's the official\n"
	.string "POKéMON LEAGUE\l"
	.string "ZEPHYRBADGE.$"

VioletGym_ReceivedZephyrBadgeText:
	.string "{PLAYER} received\n"
	.string "ZEPHYRBADGE.$"

VioletGymActivateRockets_Call::
	compare VAR_RESULT, 7
	goto_if_eq VioletGymActivateRockets_RadioTowerRockets_Call
	compare VAR_RESULT, 6
	goto_if_eq VioletGymActivateRockets_GoldenrodRockets_Call
	return

VioletGymFalknerScript_SpeechAfterTM::
	message VioletGym_FalknerFightDoneText
	waitmessage
	waitbuttonpress
	goto VioletGymFalknerScript_NoRoomForMudSlap

VioletGym_FalknerZephyrBadgeText:
	.string "ZEPHYRBADGE\n"
	.string "raises the attack\l"
	.string "power of POKéMON.\p"
	.string "It also enables\n"
	.string "POKéMON to use\p"
	.string "FLASH, if they\n"
	.string "have it, anytime.\p"
	.string "Here--take this\n"
	.string "too.$"

VioletGymFalknerScript_NoRoomForMudSlap::
	closemessage
	releaseall
	end

VioletGym_FalknerTMMudSlapText:
	.string "By using a TM, a\n"
	.string "POKéMON will\p"
	.string "instantly learn a\n"
	.string "new move.\p"
	.string "Think before you\n"
	.string "act--a TM can be\l"
	.string "used only once.\p"
	.string "TM31 contains\n"
	.string "MUD-SLAP.\p"
	.string "It reduces the\n"
	.string "enemy's accuracy\p"
	.string "while it causes\n"
	.string "damage.\p"
	.string "In other words, it\n"
	.string "is both defensive\l"
	.string "and offensive.$"

VioletGymActivateRockets_RadioTowerRockets_Call::
	goto Crystal_Std_RadioTowerRocketsScript_Call

VioletGymActivateRockets_GoldenrodRockets_Call::
	goto Crystal_Std_GoldenrodRocketsScript_Call

VioletGym_FalknerFightDoneText:
	.string "There are POKéMON\n"
	.string "GYMS in cities and\l"
	.string "towns ahead.\p"
	.string "You should test\n"
	.string "your skills at\l"
	.string "these GYMS.\p"
	.string "I'm going to train\n"
	.string "harder to become\p"
	.string "the greatest bird\n"
	.string "master!$"

VioletGym_TrainerBirdKeeperRod::
	trainerbattle_single TRAINER_ROD, VioletGym_BirdKeeperRodSeenText, VioletGym_BirdKeeperRodBeatenText
	goto VioletGym_TrainerBirdKeeperRod_Script

VioletGym_BirdKeeperRodSeenText:
	.string "The keyword is\n"
	.string "guts!\p"
	.string "Those here are\n"
	.string "training night and\p"
	.string "day to become bird\n"
	.string "POKéMON masters.\p"
	.string "Come on!$"

VioletGym_BirdKeeperRodBeatenText:
	.string "Gaaah!$"

VioletGym_TrainerBirdKeeperRod_Script::
	message VioletGym_BirdKeeperRodAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

VioletGym_BirdKeeperRodAfterBattleText:
	.string "FALKNER's skills\n"
	.string "are for real!\p"
	.string "Don't get cocky\n"
	.string "just because you\l"
	.string "beat me!$"

VioletGym_TrainerBirdKeeperAbe::
	trainerbattle_single TRAINER_ABE, VioletGym_BirdKeeperAbeSeenText, VioletGym_BirdKeeperAbeBeatenText
	goto VioletGym_TrainerBirdKeeperAbe_Script

VioletGym_BirdKeeperAbeSeenText:
	.string "Let me see if you\n"
	.string "are good enough to\l"
	.string "face FALKNER!$"

VioletGym_BirdKeeperAbeBeatenText:
	.string "This can't be\n"
	.string "true!$"

VioletGym_TrainerBirdKeeperAbe_Script::
	message VioletGym_BirdKeeperAbeAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

VioletGym_BirdKeeperAbeAfterBattleText:
	.string "This is pathetic,\n"
	.string "losing to some\l"
	.string "rookie trainer…$"

VioletGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_FALKNER, VioletGymGuideScript_VioletGymGuideWinScript
	message VioletGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

VioletGymGuideScript_VioletGymGuideWinScript::
	message VioletGymGuideWinText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

VioletGymGuideText:
	.string "Hey! I'm no train-\n"
	.string "er but I can give\l"
	.string "some advice!\p"
	.string "Believe me!\n"
	.string "If you believe, a\p"
	.string "championship dream\n"
	.string "can come true.\p"
	.string "You believe?\n"
	.string "Then listen.\p"
	.string "The grass-type is\n"
	.string "weak against the\p"
	.string "flying-type. Keep\n"
	.string "this in mind.$"

VioletGymGuideWinText:
	.string "Nice battle! Keep\n"
	.string "it up, and you'll\p"
	.string "be the CHAMP in no\n"
	.string "time at all!$"

VioletGymStatue::
	lockall
	goto_if_set FLAG_BADGE01_GET, VioletGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

VioletGym_TrainerName_FALKNER1:
	.string "FALKNER$"

VioletGymStatue_Beaten::
	bufferstring 1, VioletGym_TrainerName_FALKNER1
	goto Crystal_Std_GymStatue2Script
