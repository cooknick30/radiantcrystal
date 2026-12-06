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
	setflag FLAG_FORCED_CALL_ELM_AIDE_IN_VIOLET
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


VioletGymFalknerScript_NoRoomForMudSlap::
	closemessage
	releaseall
	end


VioletGymActivateRockets_RadioTowerRockets_Call::
	goto Crystal_Std_RadioTowerRocketsScript_Call

VioletGymActivateRockets_GoldenrodRockets_Call::
	goto Crystal_Std_GoldenrodRocketsScript_Call


VioletGym_TrainerBirdKeeperRod::
	trainerbattle_single TRAINER_ROD, VioletGym_BirdKeeperRodSeenText, VioletGym_BirdKeeperRodBeatenText
	goto VioletGym_TrainerBirdKeeperRod_Script



VioletGym_TrainerBirdKeeperRod_Script::
	message VioletGym_BirdKeeperRodAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


VioletGym_TrainerBirdKeeperAbe::
	trainerbattle_single TRAINER_ABE, VioletGym_BirdKeeperAbeSeenText, VioletGym_BirdKeeperAbeBeatenText
	goto VioletGym_TrainerBirdKeeperAbe_Script



VioletGym_TrainerBirdKeeperAbe_Script::
	message VioletGym_BirdKeeperAbeAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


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



VioletGymStatue::
	lockall
	goto_if_set FLAG_BADGE01_GET, VioletGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

VioletGym_TrainerName_FALKNER1:
	.string "FALKNER$"

VioletGymStatue_Beaten::
	bufferstring 1, VioletGym_TrainerName_FALKNER1
	goto Crystal_Std_GymStatue2Script
