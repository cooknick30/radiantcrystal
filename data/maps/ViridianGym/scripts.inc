ViridianGym_MapScripts::
	.byte 0


ViridianGymBlueScript::
	lock
	faceplayer
	goto_if_set FLAG_ENGINE_EARTHBADGE, ViridianGymBlueScript_FightDone
	message ViridianGym_LeaderBlueBeforeText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_BLUE, ViridianGym_LeaderBlueWinText
	setflag FLAG_BEAT_BLUE
	message ViridianGym_Text_ReceivedEarthBadge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	setflag FLAG_ENGINE_EARTHBADGE
	message ViridianGym_LeaderBlueAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ViridianGymBlueScript_FightDone::
	message ViridianGym_LeaderBlueEpilogueText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ViridianGym_LeaderBlueBeforeText:
	.string "BLUE: Yo! Finally\n"
	.string "got here, huh?\p"
	.string "I wasn't in the\n"
	.string "mood at CINNABAR,\p"
	.string "but now I'm ready\n"
	.string "to battle you.\p"
	.string "…\p"
	.string "You're telling me\n"
	.string "you conquered all\l"
	.string "the GYMS in JOHTO?\p"
	.string "Heh! JOHTO's GYMS\n"
	.string "must be pretty\l"
	.string "pathetic then.\p"
	.string "Hey, don't worry\n"
	.string "about it.\p"
	.string "I'll know if you\n"
	.string "are good or not by\p"
	.string "battling you right\n"
	.string "now.\p"
	.string "Ready, JOHTO\n"
	.string "CHAMP?$"

ViridianGym_LeaderBlueWinText:
	.string "BLUE: What?\p"
	.string "How the heck did I\n"
	.string "lose to you?\p"
	.string "…\p"
	.string "Tch, all right…\n"
	.string "Here, take this--\l"
	.string "it's EARTHBADGE.$"

ViridianGym_Text_ReceivedEarthBadge:
	.string "{PLAYER} received\n"
	.string "EARTHBADGE.$"

ViridianGym_LeaderBlueAfterText:
	.string "BLUE: …\p"
	.string "All right, I was\n"
	.string "wrong. You're the\p"
	.string "real deal. You are\n"
	.string "a good trainer.\p"
	.string "But I'm going to\n"
	.string "beat you someday.\p"
	.string "Don't you forget\n"
	.string "it!$"

ViridianGym_LeaderBlueEpilogueText:
	.string "BLUE: Listen, you.\p"
	.string "You'd better not\n"
	.string "lose until I beat\l"
	.string "you. Got it?$"

ViridianGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_BLUE, ViridianGymGuideScript_ViridianGymGuideWinScript
	message ViridianGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ViridianGymGuideScript_ViridianGymGuideWinScript::
	message ViridianGymGuideWinText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ViridianGymGuideText:
	.string "Yo, CHAMP in\n"
	.string "making!\p"
	.string "How's it going?\n"
	.string "Looks like you're\l"
	.string "on a roll.\p"
	.string "The GYM LEADER is\n"
	.string "a guy who battled\p"
	.string "the CHAMPION three\n"
	.string "years ago.\p"
	.string "He's no pushover.\p"
	.string "Give it everything\n"
	.string "you've got!$"

ViridianGymGuideWinText:
	.string "Man, you are truly\n"
	.string "tough…\p"
	.string "That was a heck of\n"
	.string "an inspirational\p"
	.string "battle. It brought\n"
	.string "tears to my eyes.$"

ViridianGymStatue::
	lockall
	goto_if_set FLAG_ENGINE_EARTHBADGE, ViridianGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

ViridianGym_TrainerName_BLUE1:
	.string "BLUE$"

ViridianGymStatue_Beaten::
	bufferstring 1, ViridianGym_TrainerName_BLUE1
	goto Crystal_Std_GymStatue2Script
