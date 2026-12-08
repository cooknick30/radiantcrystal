LakeOfRage_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LakeOfRage_MAP_SCRIPT_ON_TRANSITION_Chain
	.byte 0


LakeOfRageSuperNerdScript::
	msgbox LakeOfRage_Text_LakeOfRageSuperNerdText, MSGBOX_NPC
	return


LakeOfRageCooltrainerFScript::
	msgbox LakeOfRage_Text_LakeOfRageCooltrainerFText, MSGBOX_NPC
	return


LakeOfRageElixer::
	finditem ITEM_ELIXIR
	return


LakeOfRageTMDetect::
	finditem ITEM_TM43_DETECT
	return


LakeOfRageSign::
	msgbox LakeOfRage_Text_LakeOfRageSignText, MSGBOX_SIGN
	return


LakeOfRageFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_LAKE_OF_RAGE
	end

LakeOfRageWesleyCallback_Callback::
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 3
	goto_if_eq LakeOfRageWesleyCallback_WesleyAppears_Callback
	setflag FLAG_LAKE_OF_RAGE_WESLEY_OF_WEDNESDAY
	end

LakeOfRageWesleyCallback_WesleyAppears_Callback::
	clearflag FLAG_LAKE_OF_RAGE_WESLEY_OF_WEDNESDAY
	end

LakeOfRageFlypointCallback_Call::
	setflag FLAG_ENGINE_FLYPOINT_LAKE_OF_RAGE
	return

LakeOfRage_MAP_SCRIPT_ON_TRANSITION_Chain::
	call LakeOfRageFlypointCallback_Call
	goto LakeOfRageWesleyCallback_Callback

LakeOfRageLanceScript::
	lock
	goto_if_set FLAG_REFUSED_TO_HELP_LANCE_AT_LAKE_OF_RAGE, LakeOfRageLanceScript_AskAgainForHelp
	message LakeOfRageLanceForcedToEvolveText
	waitmessage
	waitbuttonpress
	faceplayer
	message LakeOfRageLanceIntroText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq LakeOfRageLanceScript_RefusedToHelp
	goto LakeOfRageLanceScript_AgreedToHelp

LakeOfRageLanceScript_AskAgainForHelp::
	faceplayer
	message LakeOfRageLanceAskHelpText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq LakeOfRageLanceScript_RefusedToHelp
	goto LakeOfRageLanceScript_AgreedToHelp



LakeOfRageLanceScript_RefusedToHelp::
	message LakeOfRageLanceRefusedText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_REFUSED_TO_HELP_LANCE_AT_LAKE_OF_RAGE
	releaseall
	end

LakeOfRageLanceScript_AgreedToHelp::
	message LakeOfRageLanceRadioSignalText
	waitmessage
	waitbuttonpress
	closemessage
	playse SE_WARP_IN
	applymovement 1, LakeOfRageLanceTeleportIntoSkyMovement
	waitmovement 0
	removeobject 1
	clearflag FLAG_MAHOGANY_MART_LANCE_AND_DRAGONITE
	setflag FLAG_DECIDED_TO_HELP_LANCE
	setvar VAR_SCENE_MAHOGANY_MART_1F, SCENE_MAHOGANYMART1F_LANCE_UNCOVERS_STAIRS
	releaseall
	end




LakeOfRageLanceTeleportIntoSkyMovement:
	@ teleport_from: spin, then rise out of sight
	face_down
	delay_2
	face_right
	delay_2
	face_up
	delay_2
	face_left
	delay_2
	face_down
	delay_2
	face_right
	delay_2
	face_up
	delay_2
	face_left
	delay_2
	fly_up
	step_end

LakeOfRageGrampsScript::
	lock
	faceplayer
	goto_if_set FLAG_CLEARED_ROCKET_HIDEOUT, LakeOfRageGrampsScript_ClearedRocketHideout
	message LakeOfRageGrampsText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

LakeOfRageGrampsScript_ClearedRocketHideout::
	message LakeOfRageGrampsText_ClearedRocketHideout
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



LakeOfRage_TrainerFisherAndre::
	trainerbattle_single TRAINER_FISHER_ANDRE, LakeOfRage_FisherAndreSeenText, LakeOfRage_FisherAndreBeatenText
	goto LakeOfRage_TrainerFisherAndre_Script



LakeOfRage_TrainerFisherAndre_Script::
	message LakeOfRage_FisherAndreAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


LakeOfRage_TrainerFisherRaymond::
	trainerbattle_single TRAINER_FISHER_RAYMOND, LakeOfRage_FisherRaymondSeenText, LakeOfRage_FisherRaymondBeatenText
	goto LakeOfRage_TrainerFisherRaymond_Script



LakeOfRage_TrainerFisherRaymond_Script::
	message LakeOfRage_FisherRaymondAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


LakeOfRage_TrainerCooltrainermAaron::
	trainerbattle_single TRAINER_COOLTRAINER_M_AARON, LakeOfRage_CooltrainermAaronSeenText, LakeOfRage_CooltrainermAaronBeatenText
	goto LakeOfRage_TrainerCooltrainermAaron_Script



LakeOfRage_TrainerCooltrainermAaron_Script::
	message LakeOfRage_CooltrainermAaronAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


LakeOfRage_TrainerCooltrainerfLois::
	trainerbattle_single TRAINER_COOLTRAINER_F_LOIS, LakeOfRage_CooltrainerfLoisSeenText, LakeOfRage_CooltrainerfLoisBeatenText
	goto LakeOfRage_TrainerCooltrainerfLois_Script



LakeOfRage_TrainerCooltrainerfLois_Script::
	message LakeOfRage_CooltrainerfLoisAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


LakeOfRage_RedGyarados::
	lock
	message LakeOfRageGyaradosCryText
	waitmessage
	delay 30
	playmoncry SPECIES_GYARADOS, 0
	closemessage
	setwildbattle SPECIES_GYARADOS, 30, ITEM_NONE
	special Crystal_MakeScriptedWildMonShiny
	dowildbattle
	special Crystal_GetBattleResult
	compare VAR_RESULT, 1
	goto_if_eq LakeOfRage_RedGyarados_NotBeaten
	removeobject 9
	goto LakeOfRage_RedGyarados_NotBeaten


LakeOfRage_RedGyarados_NotBeaten::
	additem ITEM_RED_SCALE, 1
	waitse
	message LakeOfRageGotRedScaleText
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	setvar VAR_0x8000, ITEM_RED_SCALE
	call Crystal_EventScript_ItemNotify
	closemessage
	setvar VAR_RESULT, 0
	clearflag FLAG_LAKE_OF_RAGE_LANCE
	addobject 1
	releaseall
	end


LakeOfRage_WesleyScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_BLACKBELT_FROM_WESLEY, LakeOfRage_WesleyWednesdayScript
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 3
	goto_if_ne LakeOfRage_WesleyNotWednesdayScript
	goto_if_set FLAG_MET_WESLEY_OF_WEDNESDAY, LakeOfRage_WesleyScript_MetWesley
	message LakeOfRage_MeetWesleyText
	waitmessage
	waitbuttonpress
	setflag FLAG_MET_WESLEY_OF_WEDNESDAY
	goto LakeOfRage_WesleyScript_MetWesley

LakeOfRage_WesleyWednesdayScript::
	message LakeOfRage_WesleyWednesdayText
	waitmessage
	waitbuttonpress
	goto LakeOfRage_WesleyDoneScript

LakeOfRage_WesleyNotWednesdayScript::
	message LakeOfRage_WesleyNotWednesdayText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

LakeOfRage_WesleyScript_MetWesley::
	message LakeOfRage_WesleyGivesGiftText
	waitmessage
	waitbuttonpress
	giveitem ITEM_BLACKBELT_I, 1
	compare VAR_RESULT, FALSE
	goto_if_eq LakeOfRage_WesleyDoneScript
	setflag FLAG_GOT_BLACKBELT_FROM_WESLEY
	message LakeOfRage_WesleyGaveGiftText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



LakeOfRage_WesleyDoneScript::
	closemessage
	releaseall
	end




LakeOfRage_MagikarpHouseSignScript::
	lockall
	message LakeOfRage_FishingGurusHouseSignText
	waitmessage
	goto_if_set FLAG_CLEARED_ROCKET_HIDEOUT, LakeOfRage_MagikarpHouseSignScript_MagikarpLengthRecord
	waitbuttonpress
	closemessage
	releaseall
	end


LakeOfRage_MagikarpHouseSignScript_MagikarpLengthRecord::
	waitbuttonpress
	call Crystal_EventScript_MagikarpHouseSign
	closemessage
	releaseall
	end
