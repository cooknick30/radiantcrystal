PewterGym_MapScripts::
	.byte 0


PewterGymBrockScript::
	lock
	faceplayer
	goto_if_set FLAG_ENGINE_BOULDERBADGE, PewterGymBrockScript_FightDone
	message PewterGym_BrockIntroText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_BROCK, PewterGym_BrockWinLossText
	setflag FLAG_BEAT_BROCK
	settrainerflag TRAINER_CAMPER_JERRY
	message PewterGym_ReceivedBoulderBadgeText
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	setflag FLAG_ENGINE_BOULDERBADGE
	message PewterGym_BrockBoulderBadgeText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

PewterGymBrockScript_FightDone::
	message PewterGym_BrockFightDoneText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

PewterGym_BrockIntroText:
	.string "BROCK: Wow, it's\n"
	.string "not often that we\p"
	.string "get a challenger\n"
	.string "from JOHTO.\p"
	.string "I'm BROCK, the\n"
	.string "PEWTER GYM LEADER.\p"
	.string "I'm an expert on\n"
	.string "rock-type POKéMON.\p"
	.string "My POKéMON are im-\n"
	.string "pervious to most\p"
	.string "physical attacks.\n"
	.string "You'll have a hard\p"
	.string "time inflicting\n"
	.string "any damage.\p"
	.string "Come on!$"

PewterGym_BrockWinLossText:
	.string "BROCK: Your POKé-\n"
	.string "MON's powerful at-\l"
	.string "tacks overcame my\l"
	.string "rock-hard defense…\p"
	.string "You're stronger\n"
	.string "than I expected…\p"
	.string "Go ahead--take\n"
	.string "this BADGE.$"

PewterGym_ReceivedBoulderBadgeText:
	.string "{PLAYER} received\n"
	.string "BOULDERBADGE.$"

PewterGym_BrockBoulderBadgeText:
	.string "BROCK: {PLAYER},\n"
	.string "thanks. I enjoyed\p"
	.string "battling you, even\n"
	.string "though I am a bit\l"
	.string "upset.\p"
	.string "That BOULDERBADGE\n"
	.string "will make your\p"
	.string "POKéMON even more\n"
	.string "powerful.$"

PewterGym_BrockFightDoneText:
	.string "BROCK: The world\n"
	.string "is huge. There are\p"
	.string "still many strong\n"
	.string "trainers like you.\p"
	.string "Just wait and see.\n"
	.string "I'm going to be-\l"
	.string "come a lot strong-\l"
	.string "er too.$"

PewterGym_TrainerCamperJerry::
	trainerbattle_single TRAINER_CAMPER_JERRY, PewterGym_CamperJerrySeenText, PewterGym_CamperJerryBeatenText
	goto PewterGym_TrainerCamperJerry_Script

PewterGym_CamperJerrySeenText:
	.string "The trainers of\n"
	.string "this GYM use rock-\l"
	.string "type POKéMON.\p"
	.string "The rock-type has\n"
	.string "high DEFENSE.\p"
	.string "Battles could end\n"
	.string "up going a long\p"
	.string "time. Are you\n"
	.string "ready for this?$"

PewterGym_CamperJerryBeatenText:
	.string "I have to win\n"
	.string "these battles…$"

PewterGym_TrainerCamperJerry_Script::
	message PewterGym_CamperJerryAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

PewterGym_CamperJerryAfterBattleText:
	.string "Hey, you! Trainer\n"
	.string "from JOHTO! BROCK\p"
	.string "is tough. He'll\n"
	.string "punish you if you\p"
	.string "don't take him\n"
	.string "seriously.$"

PewterGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_BROCK, PewterGymGuideScript_PewterGymGuideWinScript
	message PewterGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

PewterGymGuideScript_PewterGymGuideWinScript::
	message PewterGymGuideWinText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

PewterGymGuideText:
	.string "Yo! CHAMP in\n"
	.string "making! You're\p"
	.string "really rocking.\n"
	.string "Are you battling\p"
	.string "the GYM LEADERS of\n"
	.string "KANTO?\p"
	.string "They're strong and\n"
	.string "dedicated people,\p"
	.string "just like JOHTO's\n"
	.string "GYM LEADERS.$"

PewterGymGuideWinText:
	.string "Yo! CHAMP in\n"
	.string "making! That GYM\p"
	.string "didn't give you\n"
	.string "much trouble.\p"
	.string "The way you took\n"
	.string "charge was really\p"
	.string "inspiring. I mean\n"
	.string "that seriously.$"

PewterGymStatue::
	lockall
	goto_if_set FLAG_ENGINE_BOULDERBADGE, PewterGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

PewterGym_TrainerName_BROCK1:
	.string "BROCK$"

PewterGymStatue_Beaten::
	bufferstring 1, PewterGym_TrainerName_BROCK1
	goto Crystal_Std_GymStatue2Script
