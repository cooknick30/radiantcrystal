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



ViridianGymStatue::
	lockall
	goto_if_set FLAG_ENGINE_EARTHBADGE, ViridianGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

ViridianGym_TrainerName_BLUE1:
	.string "BLUE$"

ViridianGymStatue_Beaten::
	bufferstring 1, ViridianGym_TrainerName_BLUE1
	goto Crystal_Std_GymStatue2Script
