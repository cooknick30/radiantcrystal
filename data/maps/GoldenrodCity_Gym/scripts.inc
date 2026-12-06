GoldenrodCity_Gym_MapScripts::
	.byte 0


GoldenrodGymWhitneyScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_WHITNEY, GoldenrodGymWhitneyScript_FightDone
	message GoldenrodGym_WhitneyBeforeText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_WHITNEY, GoldenrodGym_WhitneyShouldntBeSoSeriousText
	setflag FLAG_BEAT_WHITNEY
	setflag FLAG_MADE_WHITNEY_CRY
	setvar VAR_SCENE_GOLDENROD_GYM, SCENE_GOLDENRODGYM_WHITNEY_STOPS_CRYING
	settrainerflag TRAINER_VICTORIA
	settrainerflag TRAINER_SAMANTHA
	settrainerflag TRAINER_CARRIE
	settrainerflag TRAINER_BRIDGET
	goto GoldenrodGymWhitneyScript_FightDone

GoldenrodGymWhitneyScript_FightDone::
	goto_if_unset FLAG_MADE_WHITNEY_CRY, GoldenrodGymWhitneyScript_StoppedCrying
	message GoldenrodGym_WhitneyYouMeanieText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



GoldenrodGymWhitneyScript_StoppedCrying::
	goto_if_set FLAG_GOT_TM45_ATTRACT, GoldenrodGymWhitneyScript_GotAttract
	goto_if_set FLAG_BADGE03_GET, GoldenrodGymWhitneyScript_GotPlainBadge
	message GoldenrodGym_WhitneyWhatDoYouWantText
	waitmessage
	waitbuttonpress
	waitse
	message GoldenrodGym_PlayerReceivedPlainBadgeText
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	setflag FLAG_BADGE03_GET
	specialvar VAR_RESULT, Crystal_CountBadges
	call GoldenrodGymActivateRockets_Call
	goto GoldenrodGymWhitneyScript_GotPlainBadge


GoldenrodGymWhitneyScript_GotAttract::
	message GoldenrodGym_WhitneyGoodCryText
	waitmessage
	waitbuttonpress
	goto GoldenrodGymWhitneyScript_NoRoomForAttract

GoldenrodGymWhitneyScript_GotPlainBadge::
	message GoldenrodGym_WhitneyPlainBadgeText
	waitmessage
	waitbuttonpress
	giveitem ITEM_TM45_ATTRACT, 1
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodGymWhitneyScript_NoRoomForAttract
	setflag FLAG_GOT_TM45_ATTRACT
	message GoldenrodGym_WhitneyAttractText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



GoldenrodGymActivateRockets_Call::
	compare VAR_RESULT, 7
	goto_if_eq GoldenrodGymActivateRockets_RadioTowerRockets_Call
	compare VAR_RESULT, 6
	goto_if_eq GoldenrodGymActivateRockets_GoldenrodRockets_Call
	return


GoldenrodGymWhitneyScript_NoRoomForAttract::
	closemessage
	releaseall
	end



GoldenrodGymActivateRockets_RadioTowerRockets_Call::
	goto Crystal_Std_RadioTowerRocketsScript_Call

GoldenrodGymActivateRockets_GoldenrodRockets_Call::
	goto Crystal_Std_GoldenrodRocketsScript_Call

GoldenrodGym_TrainerLassCarrie::
	trainerbattle_single TRAINER_CARRIE, GoldenrodGym_LassCarrieSeenText, GoldenrodGym_LassCarrieBeatenText
	goto GoldenrodGym_TrainerLassCarrie_Script



GoldenrodGym_TrainerLassCarrie_Script::
	message GoldenrodGym_LassCarrieAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


GoldenrodGym_TrainerLassBridget::
	trainerbattle_single TRAINER_BRIDGET, GoldenrodGym_LassBridgetSeenText, GoldenrodGym_LassBridgetBeatenText
	goto GoldenrodGym_TrainerLassBridget_Script



GoldenrodGym_TrainerLassBridget_Script::
	message GoldenrodGym_LassBridgetAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


GoldenrodGym_TrainerBeautyVictoria::
	trainerbattle_single TRAINER_VICTORIA, GoldenrodGym_BeautyVictoriaSeenText, GoldenrodGym_BeautyVictoriaBeatenText
	goto GoldenrodGym_TrainerBeautyVictoria_Script



GoldenrodGym_TrainerBeautyVictoria_Script::
	message GoldenrodGym_BeautyVictoriaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


GoldenrodGym_TrainerBeautySamantha::
	trainerbattle_single TRAINER_SAMANTHA, GoldenrodGym_BeautySamanthaSeenText, GoldenrodGym_BeautySamanthaBeatenText
	goto GoldenrodGym_TrainerBeautySamantha_Script



GoldenrodGym_TrainerBeautySamantha_Script::
	message GoldenrodGym_BeautySamanthaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


GoldenrodGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_WHITNEY, GoldenrodGymGuideScript_GoldenrodGymGuideWinScript
	message GoldenrodGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodGymGuideScript_GoldenrodGymGuideWinScript::
	message GoldenrodGymGuideWinText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



GoldenrodGym_WhitneyCriesScript::
	lockall
	applymovement 3, Crystal_Movement_EmoteShock
	waitmovement 0
	applymovement 3, GoldenrodGym_BridgetWalksUpMovement
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	message GoldenrodGym_BridgetWhitneyCriesText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 3, GoldenrodGym_BridgetWalksAwayMovement
	waitmovement 0
	setvar VAR_SCENE_GOLDENROD_GYM, SCENE_GOLDENRODGYM_NOOP
	clearflag FLAG_MADE_WHITNEY_CRY
	releaseall
	end

GoldenrodGym_BridgetWalksUpMovement:
	walk_left
	face_up
	step_end


GoldenrodGym_BridgetWalksAwayMovement:
	walk_right
	face_left
	step_end

GoldenrodGymStatue::
	lockall
	goto_if_set FLAG_BADGE03_GET, GoldenrodGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

GoldenrodGym_TrainerName_WHITNEY1:
	.string "WHITNEY$"

GoldenrodGymStatue_Beaten::
	bufferstring 1, GoldenrodGym_TrainerName_WHITNEY1
	goto Crystal_Std_GymStatue2Script
