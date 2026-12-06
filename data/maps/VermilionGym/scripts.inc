VermilionGym_MapScripts::
	.byte 0


VermilionGymTrashCan::
	msgbox VermilionGym_Text_VermilionGymTrashCanText, MSGBOX_SIGN
	return


VermilionGymSurgeScript::
	lock
	faceplayer
	goto_if_set FLAG_ENGINE_THUNDERBADGE, VermilionGymSurgeScript_FightDone
	message VermilionGym_LtSurgeIntroText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_LT_SURGE, VermilionGym_LtSurgeWinLossText
	setflag FLAG_BEAT_LTSURGE
	settrainerflag TRAINER_GENTLEMAN_GREGORY
	settrainerflag TRAINER_GUITARIST_VINCENT
	settrainerflag TRAINER_JUGGLER_HORTON
	message VermilionGym_ReceivedThunderBadgeText
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	setflag FLAG_ENGINE_THUNDERBADGE
	message VermilionGym_LtSurgeThunderBadgeText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

VermilionGymSurgeScript_FightDone::
	message VermilionGym_LtSurgeFightDoneText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end






VermilionGym_TrainerGentlemanGregory::
	trainerbattle_single TRAINER_GENTLEMAN_GREGORY, VermilionGym_GentlemanGregorySeenText, VermilionGym_GentlemanGregoryBeatenText
	goto VermilionGym_TrainerGentlemanGregory_Script



VermilionGym_TrainerGentlemanGregory_Script::
	message VermilionGym_GentlemanGregoryAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


VermilionGym_TrainerGuitaristVincent::
	trainerbattle_single TRAINER_GUITARIST_VINCENT, VermilionGym_GuitaristVincentSeenText, VermilionGym_GuitaristVincentBeatenText
	goto VermilionGym_TrainerGuitaristVincent_Script



VermilionGym_TrainerGuitaristVincent_Script::
	message VermilionGym_GuitaristVincentAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


VermilionGym_TrainerJugglerHorton::
	trainerbattle_single TRAINER_JUGGLER_HORTON, VermilionGym_JugglerHortonSeenText, VermilionGym_JugglerHortonBeatenText
	goto VermilionGym_TrainerJugglerHorton_Script



VermilionGym_TrainerJugglerHorton_Script::
	message VermilionGym_JugglerHortonAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


VermilionGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_LTSURGE, VermilionGymGuideScript_VermilionGymGuideWinScript
	message VermilionGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

VermilionGymGuideScript_VermilionGymGuideWinScript::
	message VermilionGymGuideWinText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



VermilionGymStatue::
	lockall
	goto_if_set FLAG_ENGINE_THUNDERBADGE, VermilionGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

VermilionGym_TrainerName_LT_SURGE1:
	.string "LT.SURGE$"

VermilionGymStatue_Beaten::
	bufferstring 1, VermilionGym_TrainerName_LT_SURGE1
	goto Crystal_Std_GymStatue2Script
