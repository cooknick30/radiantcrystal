CianwoodGym_MapScripts::
	.byte 0


CianwoodGymChuckScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_CHUCK, CianwoodGymChuckScript_FightDone
	message CianwoodGym_ChuckIntroText1
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 1, DIR_EAST
	message CianwoodGym_ChuckIntroText2
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 6, CianwoodGymMovement_ChuckChucksBoulder
	waitmovement 0
	playse SE_M_STRENGTH
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 20
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	removeobject 6
	delay 60
	faceplayer
	message CianwoodGym_ChuckIntroText3
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_CHUCK, CianwoodGym_ChuckLossText
	setflag FLAG_BEAT_CHUCK
	message CianwoodGym_GetStormBadgeText
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	setflag FLAG_BADGE05_GET
	specialvar VAR_RESULT, Crystal_CountBadges
	call CianwoodGymActivateRockets_Call
	goto CianwoodGymChuckScript_FightDone

CianwoodGymChuckScript_FightDone::
	goto_if_set FLAG_GOT_TM01_DYNAMICPUNCH, CianwoodGymChuckScript_AlreadyGotTM
	settrainerflag TRAINER_BLACKBELT_YOSHI
	settrainerflag TRAINER_BLACKBELT_LAO
	settrainerflag TRAINER_BLACKBELT_NOB
	settrainerflag TRAINER_BLACKBELT_LUNG
	message CianwoodGym_ChuckExplainBadgeText
	waitmessage
	waitbuttonpress
	giveitem ITEM_TM01_DYNAMICPUNCH, 1
	compare VAR_RESULT, FALSE
	goto_if_eq CianwoodGymChuckScript_BagFull
	setflag FLAG_GOT_TM01_DYNAMICPUNCH
	message CianwoodGym_ChuckExplainTMText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



CianwoodGymMovement_ChuckChucksBoulder:
	@ set_sliding: no walking animation in Crystal; Emerald walks normally
	walk_fast_left
	walk_fast_up
	jump_2_right
	@ remove_sliding: no walking animation in Crystal; Emerald walks normally
	step_end




CianwoodGymActivateRockets_Call::
	compare VAR_RESULT, 7
	goto_if_eq CianwoodGymActivateRockets_RadioTowerRockets_Call
	compare VAR_RESULT, 6
	goto_if_eq CianwoodGymActivateRockets_GoldenrodRockets_Call
	return

CianwoodGymChuckScript_AlreadyGotTM::
	message CianwoodGym_ChuckAfterText
	waitmessage
	waitbuttonpress
	goto CianwoodGymChuckScript_BagFull


CianwoodGymChuckScript_BagFull::
	closemessage
	releaseall
	end


CianwoodGymActivateRockets_RadioTowerRockets_Call::
	goto Crystal_Std_RadioTowerRocketsScript_Call

CianwoodGymActivateRockets_GoldenrodRockets_Call::
	goto Crystal_Std_GoldenrodRocketsScript_Call


CianwoodGym_TrainerBlackbeltYoshi::
	trainerbattle_single TRAINER_BLACKBELT_YOSHI, CianwoodGym_BlackbeltYoshiSeenText, CianwoodGym_BlackbeltYoshiBeatenText
	goto CianwoodGym_TrainerBlackbeltYoshi_Script



CianwoodGym_TrainerBlackbeltYoshi_Script::
	message CianwoodGym_BlackbeltYoshiAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


CianwoodGym_TrainerBlackbeltLao::
	trainerbattle_single TRAINER_BLACKBELT_LAO, CianwoodGym_BlackbeltLaoSeenText, CianwoodGym_BlackbeltLaoBeatenText
	goto CianwoodGym_TrainerBlackbeltLao_Script



CianwoodGym_TrainerBlackbeltLao_Script::
	message CianwoodGym_BlackbeltLaoAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


CianwoodGym_TrainerBlackbeltNob::
	trainerbattle_single TRAINER_BLACKBELT_NOB, CianwoodGym_BlackbeltNobSeenText, CianwoodGym_BlackbeltNobBeatenText
	goto CianwoodGym_TrainerBlackbeltNob_Script



CianwoodGym_TrainerBlackbeltNob_Script::
	message CianwoodGym_BlackbeltNobAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


CianwoodGym_TrainerBlackbeltLung::
	trainerbattle_single TRAINER_BLACKBELT_LUNG, CianwoodGym_BlackbeltLungSeenText, CianwoodGym_BlackbeltLungBeatenText
	goto CianwoodGym_TrainerBlackbeltLung_Script



CianwoodGym_TrainerBlackbeltLung_Script::
	message CianwoodGym_BlackbeltLungAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


CianwoodGymBoulder::
	lock
	goto Crystal_Std_StrengthBoulderScript

CianwoodGymStatue::
	lockall
	goto_if_set FLAG_BADGE05_GET, CianwoodGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

CianwoodGym_TrainerName_CHUCK1:
	.string "CHUCK$"

CianwoodGymStatue_Beaten::
	bufferstring 1, CianwoodGym_TrainerName_CHUCK1
	goto Crystal_Std_GymStatue2Script
