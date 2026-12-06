Route34_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route34_EngineTransition
	.byte 0


Route34Nugget::
	finditem ITEM_NUGGET
	return


Route34Sign::
	msgbox Route34_Text_Route34SignText, MSGBOX_SIGN
	return


Route34TrainerTips::
	msgbox Route34_Text_Route34TrainerTipsText, MSGBOX_SIGN
	return


DayCareSign::
	msgbox Route34_Text_DayCareSignText, MSGBOX_SIGN
	return


Route34EggCheckCallback_Callback::
	goto_if_set FLAG_ENGINE_DAY_CARE_MAN_HAS_EGG, Route34EggCheckCallback_PutDayCareManOutside_Callback
	clearflag FLAG_DAY_CARE_MAN_IN_DAY_CARE
	setflag FLAG_DAY_CARE_MAN_ON_ROUTE_34
	goto Route34EggCheckCallback_CheckMon1_Callback

Route34EggCheckCallback_PutDayCareManOutside_Callback::
	setflag FLAG_DAY_CARE_MAN_IN_DAY_CARE
	clearflag FLAG_DAY_CARE_MAN_ON_ROUTE_34
	goto Route34EggCheckCallback_CheckMon1_Callback

Route34EggCheckCallback_CheckMon1_Callback::
	goto_if_unset FLAG_ENGINE_DAY_CARE_MAN_HAS_MON, Route34EggCheckCallback_HideMon1_Callback
	clearflag FLAG_DAY_CARE_MON_1
	goto Route34EggCheckCallback_CheckMon2_Callback

Route34EggCheckCallback_HideMon1_Callback::
	setflag FLAG_DAY_CARE_MON_1
	goto Route34EggCheckCallback_CheckMon2_Callback

Route34EggCheckCallback_CheckMon2_Callback::
	goto_if_unset FLAG_ENGINE_DAY_CARE_LADY_HAS_MON, Route34EggCheckCallback_HideMon2_Callback
	clearflag FLAG_DAY_CARE_MON_2
	end

Route34EggCheckCallback_HideMon2_Callback::
	setflag FLAG_DAY_CARE_MON_2
	end

Route34_EngineTransition::
	call Route34_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION
	goto Route34EggCheckCallback_Callback

Route34_TrainerCamperTodd1::
	trainerbattle_single TRAINER_TODD, Route34_CamperTodd1SeenText, Route34_CamperTodd1BeatenText
	goto Route34_TrainerCamperTodd1_Script



Route34_TrainerCamperTodd1_Script::
	setvar VAR_0x8008, 5
	call CrystalPhoneNpcScript
	releaseall
	end

Route34_TrainerYoungsterSamuel::
	trainerbattle_single TRAINER_SAMUEL, Route34_YoungsterSamuelSeenText, Route34_YoungsterSamuelBeatenText
	goto Route34_TrainerYoungsterSamuel_Script



Route34_TrainerYoungsterSamuel_Script::
	message Route34_YoungsterSamuelAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route34_TrainerYoungsterIan::
	trainerbattle_single TRAINER_IAN, Route34_YoungsterIanSeenText, Route34_YoungsterIanBeatenText
	goto Route34_TrainerYoungsterIan_Script



Route34_TrainerYoungsterIan_Script::
	message Route34_YoungsterIanAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route34_TrainerPicnickerGina1::
	trainerbattle_single TRAINER_GINA, Route34_PicnickerGina1SeenText, Route34_PicnickerGina1BeatenText
	goto Route34_TrainerPicnickerGina1_Script



Route34_TrainerPicnickerGina1_Script::
	setvar VAR_0x8008, 6
	call CrystalPhoneNpcScript
	releaseall
	end

Route34_OfficerKeithScript::
	lock
	faceplayer
	specialvar VAR_RESULT, Crystal_GetTimeOfDay
	compare VAR_RESULT, TIME_NIGHT
	goto_if_ne Route34_OfficerKeithScript_NoFight
	goto_if_set FLAG_BEAT_OFFICER_KEITH, Route34_OfficerKeithScript_AfterScript
	playbgm MUS_ENCOUNTER_OFFICER, FALSE
	message Route34_OfficerKeithSeenText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_KEITH, Route34_OfficerKeithWinText
	setflag FLAG_BEAT_OFFICER_KEITH
	closemessage
	releaseall
	end

Route34_OfficerKeithScript_NoFight::
	message Route34_OfficerKeithDaytimeText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route34_OfficerKeithScript_AfterScript::
	message Route34_OfficerKeithAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end





Route34_TrainerPokefanmBrandon::
	trainerbattle_single TRAINER_BRANDON, Route34_PokefanmBrandonSeenText, Route34_PokefanmBrandonBeatenText
	goto Route34_TrainerPokefanmBrandon_Script



Route34_TrainerPokefanmBrandon_Script::
	message Route34_PokefanmBrandonAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route34_DayCareManScript_Outside::
	lock
	faceplayer
	@ TODO: special DayCareManOutside
	waitbuttonpress
	closemessage
	compare VAR_RESULT, 1
	goto_if_eq Route34_DayCareManScript_Outside_end_fail
	clearflag FLAG_ENGINE_DAY_CARE_MAN_HAS_EGG
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 3
	goto_if_eq Route34_DayCareManScript_Outside_walk_around_player
	applymovement 7, Route34MovementData_DayCareManWalksBackInside
	waitmovement 0
	playse SE_DOOR
	removeobject 7
	goto Route34_DayCareManScript_Outside_end_fail

Route34_DayCareManScript_Outside_end_fail::
	releaseall
	end

Route34_DayCareManScript_Outside_walk_around_player::
	applymovement 7, Route34MovementData_DayCareManWalksBackInside_WalkAroundPlayer
	waitmovement 0
	playse SE_DOOR
	removeobject 7
	releaseall
	end

Route34MovementData_DayCareManWalksBackInside:
	walk_slow_left
	walk_slow_left
	walk_slow_up
	step_end

Route34MovementData_DayCareManWalksBackInside_WalkAroundPlayer:
	walk_slow_down
	walk_slow_left
	walk_slow_left
	walk_slow_up
	walk_slow_up
	step_end

Route34_DayCareMon1Script::
	lock
	@ TODO: special DayCareMon1
	closemessage
	releaseall
	end

Route34_DayCareMon2Script::
	lock
	@ TODO: special DayCareMon2
	closemessage
	releaseall
	end

Route34_TrainerCooltrainerfIrene::
	trainerbattle_single TRAINER_IRENE, Route34_CooltrainerfIreneSeenText, Route34_CooltrainerfIreneBeatenText
	goto Route34_TrainerCooltrainerfIrene_Script



Route34_TrainerCooltrainerfIrene_Script::
	goto_if_set FLAG_GOT_SOFT_SAND_FROM_KATE, Route34_TrainerCooltrainerfIrene_GotSoftSand
	message Route34_CooltrainerfIreneAfterText1
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route34_TrainerCooltrainerfIrene_GotSoftSand::
	message Route34_CooltrainerfIreneAfterText2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



Route34_TrainerCooltrainerfJenn::
	trainerbattle_single TRAINER_JENN, Route34_CooltrainerfJennSeenText, Route34_CooltrainerfJennBeatenText
	goto Route34_TrainerCooltrainerfJenn_Script



Route34_TrainerCooltrainerfJenn_Script::
	goto_if_set FLAG_GOT_SOFT_SAND_FROM_KATE, Route34_TrainerCooltrainerfJenn_GotSoftSand
	message Route34_CooltrainerfJennAfterText1
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route34_TrainerCooltrainerfJenn_GotSoftSand::
	message Route34_CooltrainerfJennAfterText2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



Route34_TrainerCooltrainerfKate::
	trainerbattle_single TRAINER_KATE, Route34_CooltrainerfKateSeenText, Route34_CooltrainerfKateBeatenText
	goto Route34_TrainerCooltrainerfKate_Script



Route34_TrainerCooltrainerfKate_Script::
	goto_if_set FLAG_GOT_SOFT_SAND_FROM_KATE, Route34_TrainerCooltrainerfKate_GotSoftSand
	message Route34_CooltrainerfKateOfferSoftSandText
	waitmessage
	waitbuttonpress
	giveitem ITEM_SOFT_SAND, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route34_TrainerCooltrainerfKate_BagFull
	setflag FLAG_GOT_SOFT_SAND_FROM_KATE
	goto Route34_TrainerCooltrainerfKate_GotSoftSand

Route34_TrainerCooltrainerfKate_GotSoftSand::
	message Route34_CooltrainerfKateAfterText
	waitmessage
	waitbuttonpress
	goto Route34_TrainerCooltrainerfKate_BagFull


Route34_TrainerCooltrainerfKate_BagFull::
	closemessage
	releaseall
	end
