SaffronGym_MapScripts::
	.byte 0


SaffronGymSabrinaScript::
	lock
	faceplayer
	goto_if_set FLAG_ENGINE_MARSHBADGE, SaffronGymSabrinaScript_FightDone
	message SaffronGym_SabrinaIntroText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_SABRINA, SaffronGym_SabrinaWinLossText
	setflag FLAG_BEAT_SABRINA
	settrainerflag TRAINER_MEDIUM_REBECCA
	settrainerflag TRAINER_MEDIUM_DORIS
	settrainerflag TRAINER_PSYCHIC_FRANKLIN
	settrainerflag TRAINER_PSYCHIC_JARED
	message SaffronGym_ReceivedMarshBadgeText
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	setflag FLAG_ENGINE_MARSHBADGE
	message SaffronGym_SabrinaMarshBadgeText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronGymSabrinaScript_FightDone::
	message SaffronGym_SabrinaFightDoneText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end






SaffronGym_TrainerMediumRebecca::
	trainerbattle_single TRAINER_MEDIUM_REBECCA, SaffronGym_MediumRebeccaSeenText, SaffronGym_MediumRebeccaBeatenText
	goto SaffronGym_TrainerMediumRebecca_Script



SaffronGym_TrainerMediumRebecca_Script::
	message SaffronGym_MediumRebeccaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


SaffronGym_TrainerPsychicFranklin::
	trainerbattle_single TRAINER_PSYCHIC_FRANKLIN, SaffronGym_PsychicFranklinSeenText, SaffronGym_PsychicFranklinBeatenText
	goto SaffronGym_TrainerPsychicFranklin_Script



SaffronGym_TrainerPsychicFranklin_Script::
	message SaffronGym_PsychicFranklinAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


SaffronGym_TrainerMediumDoris::
	trainerbattle_single TRAINER_MEDIUM_DORIS, SaffronGym_MediumDorisSeenText, SaffronGym_MediumDorisBeatenText
	goto SaffronGym_TrainerMediumDoris_Script



SaffronGym_TrainerMediumDoris_Script::
	message SaffronGym_MediumDorisAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


SaffronGym_TrainerPsychicJared::
	trainerbattle_single TRAINER_PSYCHIC_JARED, SaffronGym_PsychicJaredSeenText, SaffronGym_PsychicJaredBeatenText
	goto SaffronGym_TrainerPsychicJared_Script



SaffronGym_TrainerPsychicJared_Script::
	message SaffronGym_PsychicJaredAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


SaffronGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_SABRINA, SaffronGymGuideScript_SaffronGymGuideWinScript
	message SaffronGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronGymGuideScript_SaffronGymGuideWinScript::
	message SaffronGymGuideWinText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



SaffronGymStatue::
	lockall
	goto_if_set FLAG_ENGINE_MARSHBADGE, SaffronGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

SaffronGym_TrainerName_SABRINA1:
	.string "SABRINA$"

SaffronGymStatue_Beaten::
	bufferstring 1, SaffronGym_TrainerName_SABRINA1
	goto Crystal_Std_GymStatue2Script
