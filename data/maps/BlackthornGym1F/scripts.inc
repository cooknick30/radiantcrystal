BlackthornGym1F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, BlackthornGym1FBouldersCallback_Callback
	.byte 0


BlackthornGym1FBouldersCallback_Callback::
	goto_if_unset FLAG_BOULDER_IN_BLACKTHORN_GYM_1, BlackthornGym1FBouldersCallback_skip1_Callback
	setmetatile 8, 4, 642, TRUE
	setmetatile 9, 4, 654, FALSE
	setmetatile 8, 5, 643, FALSE
	setmetatile 9, 5, 654, FALSE
	goto BlackthornGym1FBouldersCallback_skip1_Callback

BlackthornGym1FBouldersCallback_skip1_Callback::
	goto_if_unset FLAG_BOULDER_IN_BLACKTHORN_GYM_2, BlackthornGym1FBouldersCallback_skip2_Callback
	setmetatile 2, 6, 642, TRUE
	setmetatile 3, 6, 654, FALSE
	setmetatile 2, 7, 643, FALSE
	setmetatile 3, 7, 642, TRUE
	goto BlackthornGym1FBouldersCallback_skip2_Callback

BlackthornGym1FBouldersCallback_skip2_Callback::
	goto_if_unset FLAG_BOULDER_IN_BLACKTHORN_GYM_3, BlackthornGym1FBouldersCallback_skip3_Callback
	setmetatile 8, 8, 642, TRUE
	setmetatile 9, 8, 654, FALSE
	setmetatile 8, 9, 643, FALSE
	setmetatile 9, 9, 654, FALSE
	goto BlackthornGym1FBouldersCallback_skip3_Callback

BlackthornGym1FBouldersCallback_skip3_Callback::
	end

BlackthornGym1F_BlackthornGymClairScript::
	lock
	faceplayer
	goto_if_set FLAG_BADGE08_GET, BlackthornGym1F_BlackthornGymClairScript_AlreadyGotBadge
	goto_if_set FLAG_BEAT_CLAIR, BlackthornGym1F_BlackthornGymClairScript_FightDone
	message BlackthornGym1F_ClairIntroText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_CLAIR, BlackthornGym1F_ClairWinText
	setflag FLAG_BEAT_CLAIR
	message BlackthornGym1F_ClairText_GoToDragonsDen
	waitmessage
	waitbuttonpress
	closemessage
	settrainerflag TRAINER_COOLTRAINER_M_PAUL
	settrainerflag TRAINER_COOLTRAINER_M_CODY
	settrainerflag TRAINER_COOLTRAINER_M_MIKE
	settrainerflag TRAINER_COOLTRAINER_F_FRAN
	settrainerflag TRAINER_COOLTRAINER_F_LOLA
	clearflag FLAG_MAHOGANY_MART_OWNERS
	setflag FLAG_BLACKTHORN_CITY_GRAMPS_BLOCKS_DRAGONS_DEN
	clearflag FLAG_BLACKTHORN_CITY_GRAMPS_NOT_BLOCKING_DRAGONS_DEN
	releaseall
	end

BlackthornGym1F_BlackthornGymClairScript_AlreadyGotBadge::
	goto_if_set FLAG_GOT_TM24_DRAGONBREATH, BlackthornGym1F_BlackthornGymClairScript_GotTM24
	message BlackthornGym1F_BlackthornGymClairText_YouKeptMeWaiting
	waitmessage
	waitbuttonpress
	additem ITEM_TM24_DRAGONBREATH, 1
	compare VAR_RESULT, FALSE
	goto_if_eq BlackthornGym1F_BlackthornGymClairScript_BagFull
	bufferitemname 0, ITEM_TM24_DRAGONBREATH
	message BlackthornGym1F_BlackthornGymText_ReceivedTM24
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	setvar VAR_0x8000, ITEM_TM24_DRAGONBREATH
	call Crystal_EventScript_ItemNotify
	setflag FLAG_GOT_TM24_DRAGONBREATH
	message BlackthornGym1F_BlackthornGymClairText_DescribeTM24
	waitmessage
	waitbuttonpress
	goto BlackthornGym1F_BlackthornGymClairScript_GotTM24

BlackthornGym1F_BlackthornGymClairScript_FightDone::
	message BlackthornGym1F_ClairText_TooMuchToExpect
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end




BlackthornGym1F_BlackthornGymClairScript_GotTM24::
	message BlackthornGym1F_BlackthornGymClairText_League
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


BlackthornGym1F_BlackthornGymClairScript_BagFull::
	message BlackthornGym1F_BlackthornGymClairText_BagFull
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end






BlackthornGym1F_TrainerCooltrainermMike::
	trainerbattle_single TRAINER_COOLTRAINER_M_MIKE, BlackthornGym1F_CooltrainermMikeSeenText, BlackthornGym1F_CooltrainermMikeBeatenText
	goto BlackthornGym1F_TrainerCooltrainermMike_Script



BlackthornGym1F_TrainerCooltrainermMike_Script::
	message BlackthornGym1F_CooltrainermMikeAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


BlackthornGym1F_TrainerCooltrainermPaul::
	trainerbattle_single TRAINER_COOLTRAINER_M_PAUL, BlackthornGym1F_CooltrainermPaulSeenText, BlackthornGym1F_CooltrainermPaulBeatenText
	goto BlackthornGym1F_TrainerCooltrainermPaul_Script



BlackthornGym1F_TrainerCooltrainermPaul_Script::
	message BlackthornGym1F_CooltrainermPaulAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


BlackthornGym1F_TrainerCooltrainerfLola::
	trainerbattle_single TRAINER_COOLTRAINER_F_LOLA, BlackthornGym1F_CooltrainerfLolaSeenText, BlackthornGym1F_CooltrainerfLolaBeatenText
	goto BlackthornGym1F_TrainerCooltrainerfLola_Script



BlackthornGym1F_TrainerCooltrainerfLola_Script::
	message BlackthornGym1F_CooltrainerfLolaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


BlackthornGym1F_BlackthornGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_CLAIR, BlackthornGym1F_BlackthornGymGuideScript_BlackthornGymGuideWinScript
	message BlackthornGym1F_BlackthornGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BlackthornGym1F_BlackthornGymGuideScript_BlackthornGymGuideWinScript::
	message BlackthornGym1F_BlackthornGymGuideWinText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



BlackthornGym1F_BlackthornGymStatue::
	lockall
	goto_if_set FLAG_BADGE08_GET, BlackthornGym1F_BlackthornGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

BlackthornGym1F_TrainerName_CLAIR1:
	.string "CLAIR$"

BlackthornGym1F_BlackthornGymStatue_Beaten::
	bufferstring 1, BlackthornGym1F_TrainerName_CLAIR1
	goto Crystal_Std_GymStatue2Script
