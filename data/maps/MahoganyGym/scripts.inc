MahoganyGym_MapScripts::
	.byte 0


MahoganyGymPryceScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_PRYCE, MahoganyGymPryceScript_FightDone
	message MahoganyGym_PryceText_Intro
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_PRYCE, MahoganyGym_PryceText_Impressed
	setflag FLAG_BEAT_PRYCE
	message MahoganyGym_Text_ReceivedGlacierBadge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	setflag FLAG_BADGE07_GET
	specialvar VAR_RESULT, Crystal_CountBadges
	call MahoganyGymActivateRockets_Call
	goto MahoganyGymPryceScript_FightDone

MahoganyGymPryceScript_FightDone::
	goto_if_set FLAG_GOT_TM16_ICY_WIND, MahoganyGym_PryceScript_Defeat
	settrainerflag TRAINER_SKIER_ROXANNE
	settrainerflag TRAINER_SKIER_CLARISSA
	settrainerflag TRAINER_BOARDER_RONALD
	settrainerflag TRAINER_BOARDER_BRAD
	settrainerflag TRAINER_BOARDER_DOUGLAS
	message MahoganyGym_PryceText_GlacierBadgeSpeech
	waitmessage
	waitbuttonpress
	giveitem ITEM_TM16_ICY_WIND, 1
	compare VAR_RESULT, FALSE
	goto_if_eq MahoganyGym_NoRoomForIcyWind
	setflag FLAG_GOT_TM16_ICY_WIND
	message MahoganyGym_PryceText_IcyWindSpeech
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end




MahoganyGymActivateRockets_Call::
	compare VAR_RESULT, 7
	goto_if_eq MahoganyGymActivateRockets_RadioTowerRockets_Call
	compare VAR_RESULT, 6
	goto_if_eq MahoganyGymActivateRockets_GoldenrodRockets_Call
	return

MahoganyGym_PryceScript_Defeat::
	message MahoganyGym_PryceText_CherishYourPokemon
	waitmessage
	waitbuttonpress
	goto MahoganyGym_NoRoomForIcyWind


MahoganyGym_NoRoomForIcyWind::
	closemessage
	releaseall
	end


MahoganyGymActivateRockets_RadioTowerRockets_Call::
	goto Crystal_Std_RadioTowerRocketsScript_Call

MahoganyGymActivateRockets_GoldenrodRockets_Call::
	goto Crystal_Std_GoldenrodRocketsScript_Call


MahoganyGym_TrainerSkierRoxanne::
	trainerbattle_single TRAINER_SKIER_ROXANNE, MahoganyGym_SkierRoxanneSeenText, MahoganyGym_SkierRoxanneBeatenText
	goto MahoganyGym_TrainerSkierRoxanne_Script



MahoganyGym_TrainerSkierRoxanne_Script::
	message MahoganyGym_SkierRoxanneAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


MahoganyGym_TrainerBoarderRonald::
	trainerbattle_single TRAINER_BOARDER_RONALD, MahoganyGym_BoarderRonaldSeenText, MahoganyGym_BoarderRonaldBeatenText
	goto MahoganyGym_TrainerBoarderRonald_Script



MahoganyGym_TrainerBoarderRonald_Script::
	message MahoganyGym_BoarderRonaldAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


MahoganyGym_TrainerSkierClarissa::
	trainerbattle_single TRAINER_SKIER_CLARISSA, MahoganyGym_SkierClarissaSeenText, MahoganyGym_SkierClarissaBeatenText
	goto MahoganyGym_TrainerSkierClarissa_Script



MahoganyGym_TrainerSkierClarissa_Script::
	message MahoganyGym_SkierClarissaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


MahoganyGym_TrainerBoarderBrad::
	trainerbattle_single TRAINER_BOARDER_BRAD, MahoganyGym_BoarderBradSeenText, MahoganyGym_BoarderBradBeatenText
	goto MahoganyGym_TrainerBoarderBrad_Script



MahoganyGym_TrainerBoarderBrad_Script::
	message MahoganyGym_BoarderBradAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


MahoganyGym_TrainerBoarderDouglas::
	trainerbattle_single TRAINER_BOARDER_DOUGLAS, MahoganyGym_BoarderDouglasSeenText, MahoganyGym_BoarderDouglasBeatenText
	goto MahoganyGym_TrainerBoarderDouglas_Script



MahoganyGym_TrainerBoarderDouglas_Script::
	message MahoganyGym_BoarderDouglasAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


MahoganyGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_PRYCE, MahoganyGymGuideScript_MahoganyGymGuideWinScript
	message MahoganyGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

MahoganyGymGuideScript_MahoganyGymGuideWinScript::
	message MahoganyGymGuideWinText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



MahoganyGymStatue::
	lockall
	goto_if_set FLAG_BADGE07_GET, MahoganyGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

MahoganyGym_TrainerName_PRYCE1:
	.string "PRYCE$"

MahoganyGymStatue_Beaten::
	bufferstring 1, MahoganyGym_TrainerName_PRYCE1
	goto Crystal_Std_GymStatue2Script
