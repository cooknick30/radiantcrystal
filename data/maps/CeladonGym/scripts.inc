CeladonGym_MapScripts::
	.byte 0


CeladonGymErikaScript::
	lock
	faceplayer
	goto_if_set FLAG_ENGINE_RAINBOWBADGE, CeladonGymErikaScript_FightDone
	message CeladonGym_ErikaBeforeBattleText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_ERIKA, CeladonGym_ErikaBeatenText
	setflag FLAG_BEAT_ERIKA
	settrainerflag TRAINER_LASS_MICHELLE
	settrainerflag TRAINER_PICNICKER_TANYA
	settrainerflag TRAINER_BEAUTY_JULIA
	settrainerflag TRAINER_TWINS_JOANDZOE_2
	message CeladonGym_PlayerReceivedRainbowBadgeText
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	setflag FLAG_ENGINE_RAINBOWBADGE
	goto CeladonGymErikaScript_FightDone

CeladonGymErikaScript_FightDone::
	goto_if_set FLAG_GOT_TM19_GIGA_DRAIN, CeladonGymErikaScript_GotGigaDrain
	message CeladonGym_ErikaExplainTMText
	waitmessage
	waitbuttonpress
	giveitem ITEM_TM19_GIGA_DRAIN, 1
	compare VAR_RESULT, FALSE
	goto_if_eq CeladonGymErikaScript_GotGigaDrain
	setflag FLAG_GOT_TM19_GIGA_DRAIN
	goto CeladonGymErikaScript_GotGigaDrain




CeladonGymErikaScript_GotGigaDrain::
	message CeladonGym_ErikaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



CeladonGym_TrainerLassMichelle::
	trainerbattle_single TRAINER_LASS_MICHELLE, CeladonGym_LassMichelleSeenText, CeladonGym_LassMichelleBeatenText
	goto CeladonGym_TrainerLassMichelle_Script



CeladonGym_TrainerLassMichelle_Script::
	message CeladonGym_LassMichelleAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


CeladonGym_TrainerPicnickerTanya::
	trainerbattle_single TRAINER_PICNICKER_TANYA, CeladonGym_PicnickerTanyaSeenText, CeladonGym_PicnickerTanyaBeatenText
	goto CeladonGym_TrainerPicnickerTanya_Script



CeladonGym_TrainerPicnickerTanya_Script::
	message CeladonGym_PicnickerTanyaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


CeladonGym_TrainerBeautyJulia::
	trainerbattle_single TRAINER_BEAUTY_JULIA, CeladonGym_BeautyJuliaSeenText, CeladonGym_BeautyJuliaBeatenText
	goto CeladonGym_TrainerBeautyJulia_Script



CeladonGym_TrainerBeautyJulia_Script::
	message CeladonGym_BeautyJuliaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


CeladonGym_TrainerTwinsJoAndZoe1::
	trainerbattle_single TRAINER_TWINS_JOANDZOE_1, CeladonGym_TwinsJoAndZoe1SeenText, CeladonGym_TwinsJoAndZoe1BeatenText
	goto CeladonGym_TrainerTwinsJoAndZoe1_Script



CeladonGym_TrainerTwinsJoAndZoe1_Script::
	message CeladonGym_TwinsJoAndZoe1AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


CeladonGym_TrainerTwinsJoAndZoe2::
	trainerbattle_single TRAINER_TWINS_JOANDZOE_2, CeladonGym_TwinsJoAndZoe2SeenText, CeladonGym_TwinsJoAndZoe2BeatenText
	goto CeladonGym_TrainerTwinsJoAndZoe2_Script



CeladonGym_TrainerTwinsJoAndZoe2_Script::
	message CeladonGym_TwinsJoAndZoe2AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


CeladonGymStatue::
	lockall
	goto_if_set FLAG_ENGINE_RAINBOWBADGE, CeladonGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

CeladonGym_TrainerName_ERIKA1:
	.string "ERIKA$"

CeladonGymStatue_Beaten::
	bufferstring 1, CeladonGym_TrainerName_ERIKA1
	goto Crystal_Std_GymStatue2Script
