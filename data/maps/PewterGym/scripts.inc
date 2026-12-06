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






PewterGym_TrainerCamperJerry::
	trainerbattle_single TRAINER_CAMPER_JERRY, PewterGym_CamperJerrySeenText, PewterGym_CamperJerryBeatenText
	goto PewterGym_TrainerCamperJerry_Script



PewterGym_TrainerCamperJerry_Script::
	message PewterGym_CamperJerryAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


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



PewterGymStatue::
	lockall
	goto_if_set FLAG_ENGINE_BOULDERBADGE, PewterGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

PewterGym_TrainerName_BROCK1:
	.string "BROCK$"

PewterGymStatue_Beaten::
	bufferstring 1, PewterGym_TrainerName_BROCK1
	goto Crystal_Std_GymStatue2Script
