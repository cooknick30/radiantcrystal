Route32_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route32FriedaCallback_Callback
	.byte 0


Route32GreatBall::
	finditem ITEM_GREAT_BALL
	return


Route32Repel::
	finditem ITEM_REPEL
	return


Route32Sign::
	msgbox Route32_Text_Route32SignText, MSGBOX_SIGN
	return


Route32RuinsSign::
	msgbox Route32_Text_Route32RuinsSignText, MSGBOX_SIGN
	return


Route32UnionCaveSign::
	msgbox Route32_Text_Route32UnionCaveSignText, MSGBOX_SIGN
	return


Route32PokecenterSign::
	msgbox Crystal_StdText_PokecenterSignText, MSGBOX_SIGN
	return


Route32FriedaCallback_Callback::
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 5
	goto_if_eq Route32FriedaCallback_FriedaAppears_Callback
	setflag FLAG_ROUTE_32_FRIEDA_OF_FRIDAY
	end

Route32FriedaCallback_FriedaAppears_Callback::
	clearflag FLAG_ROUTE_32_FRIEDA_OF_FRIDAY
	end

Route32_TrainerFisherJustin::
	trainerbattle_single TRAINER_JUSTIN, Route32_FisherJustinSeenText, Route32_FisherJustinBeatenText
	goto Route32_TrainerFisherJustin_Script



Route32_TrainerFisherJustin_Script::
	message Route32_FisherJustinAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route32_TrainerFisherRalph1::
	trainerbattle_single TRAINER_RALPH_1, Route32_FisherRalph1SeenText, Route32_FisherRalph1BeatenText
	goto Route32_TrainerFisherRalph1_Script



Route32_TrainerFisherRalph1_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_FISHER_RALPH
	goto_if_set FLAG_ENGINE_RALPH_READY_FOR_REMATCH, Route32_TrainerFisherRalph1_Rematch
	goto_if_set FLAG_ENGINE_QWILFISH_SWARM, Route32_TrainerFisherRalph1_Swarm
	@ TODO: checkcellnum PHONE_FISHER_RALPH
	goto_if_set FLAG_ENGINE_QWILFISH_SWARM, Route32_TrainerFisherRalph1_NumberAccepted
	goto_if_set FLAG_RALPH_ASKED_FOR_PHONE_NUMBER, Route32_TrainerFisherRalph1_AskAgain
	message Route32_FisherRalphAfterText
	waitmessage
	waitbuttonpress
	setflag FLAG_RALPH_ASKED_FOR_PHONE_NUMBER
	call Route32_TrainerFisherRalph1_AskNumber1_Call
	goto Route32_TrainerFisherRalph1_AskForNumber

Route32_TrainerFisherRalph1_Rematch::
	call Route32_TrainerFisherRalph1_RematchStd_Call
	@ TODO: readmem wRalphFightCount
	compare VAR_RESULT, 4
	goto_if_eq Route32_TrainerFisherRalph1_Fight4
	compare VAR_RESULT, 3
	goto_if_eq Route32_TrainerFisherRalph1_Fight3
	compare VAR_RESULT, 2
	goto_if_eq Route32_TrainerFisherRalph1_Fight2
	compare VAR_RESULT, 1
	goto_if_eq Route32_TrainerFisherRalph1_Fight1
	compare VAR_RESULT, 0
	goto_if_eq Route32_TrainerFisherRalph1_LoadFight0
	goto Route32_TrainerFisherRalph1_Fight4

Route32_TrainerFisherRalph1_Swarm::
	message Route32_FisherRalphSwarmText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route32_TrainerFisherRalph1_NumberAccepted::
	goto Crystal_Std_NumberAcceptedMScript

Route32_TrainerFisherRalph1_AskAgain::
	call Route32_TrainerFisherRalph1_AskNumber2_Call
	goto Route32_TrainerFisherRalph1_AskForNumber


Route32_TrainerFisherRalph1_AskNumber1_Call::
	goto Crystal_Std_AskNumber1MScript_Call

Route32_TrainerName_RALPH1:
	.string "RALPH$"

Route32_TrainerFisherRalph1_AskForNumber::
	@ TODO: askforphonenumber PHONE_FISHER_RALPH
	compare VAR_RESULT, 1
	goto_if_eq Route32_TrainerFisherRalph1_PhoneFull
	compare VAR_RESULT, 2
	goto_if_eq Route32_TrainerFisherRalph1_NumberDeclined
	bufferstring 0, Route32_TrainerName_RALPH1
	call Route32_TrainerFisherRalph1_RegisteredNumber_Call
	goto Route32_TrainerFisherRalph1_NumberAccepted

Route32_TrainerFisherRalph1_RematchStd_Call::
	goto Crystal_Std_RematchMScript_Call

Route32_TrainerFisherRalph1_Fight4::
	goto_if_set FLAG_RESTORED_POWER_TO_KANTO, Route32_TrainerFisherRalph1_LoadFight4
	goto Route32_TrainerFisherRalph1_Fight3

Route32_TrainerFisherRalph1_Fight3::
	goto_if_set FLAG_BEAT_ELITE_FOUR, Route32_TrainerFisherRalph1_LoadFight3
	goto Route32_TrainerFisherRalph1_Fight2

Route32_TrainerFisherRalph1_Fight2::
	goto_if_set FLAG_ENGINE_FLYPOINT_LAKE_OF_RAGE, Route32_TrainerFisherRalph1_LoadFight2
	goto Route32_TrainerFisherRalph1_Fight1

Route32_TrainerFisherRalph1_Fight1::
	goto_if_set FLAG_ENGINE_FLYPOINT_ECRUTEAK, Route32_TrainerFisherRalph1_LoadFight1
	goto Route32_TrainerFisherRalph1_LoadFight0

Route32_TrainerFisherRalph1_LoadFight0::
	trainerbattle_no_intro TRAINER_RALPH_1, Crystal_Text_Empty
	@ TODO: loadmem wRalphFightCount, 1
	clearflag FLAG_ENGINE_RALPH_READY_FOR_REMATCH
	releaseall
	end


Route32_TrainerFisherRalph1_AskNumber2_Call::
	goto Crystal_Std_AskNumber2MScript_Call

Route32_TrainerFisherRalph1_PhoneFull::
	goto Crystal_Std_PhoneFullMScript

Route32_TrainerFisherRalph1_NumberDeclined::
	goto Crystal_Std_NumberDeclinedMScript

Route32_TrainerFisherRalph1_RegisteredNumber_Call::
	goto Crystal_Std_RegisteredNumberMScript_Call

Route32_TrainerFisherRalph1_LoadFight4::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_RALPH_4, Crystal_Text_Empty
	clearflag FLAG_ENGINE_RALPH_READY_FOR_REMATCH
	releaseall
	end

Route32_TrainerFisherRalph1_LoadFight3::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_RALPH_3, Crystal_Text_Empty
	@ TODO: loadmem wRalphFightCount, 4
	clearflag FLAG_ENGINE_RALPH_READY_FOR_REMATCH
	releaseall
	end

Route32_TrainerFisherRalph1_LoadFight2::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_RALPH_2, Crystal_Text_Empty
	@ TODO: loadmem wRalphFightCount, 3
	clearflag FLAG_ENGINE_RALPH_READY_FOR_REMATCH
	releaseall
	end

Route32_TrainerFisherRalph1_LoadFight1::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_RALPH_1, Crystal_Text_Empty
	@ TODO: loadmem wRalphFightCount, 2
	clearflag FLAG_ENGINE_RALPH_READY_FOR_REMATCH
	releaseall
	end

Route32_TrainerFisherHenry::
	trainerbattle_single TRAINER_HENRY, Route32_FisherHenrySeenText, Route32_FisherHenryBeatenText
	goto Route32_TrainerFisherHenry_Script



Route32_TrainerFisherHenry_Script::
	message Route32_FisherHenryAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route32_TrainerYoungsterAlbert::
	trainerbattle_single TRAINER_ALBERT, Route32_YoungsterAlbertSeenText, Route32_YoungsterAlbertBeatenText
	goto Route32_TrainerYoungsterAlbert_Script



Route32_TrainerYoungsterAlbert_Script::
	message Route32_YoungsterAlbertAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route32_TrainerYoungsterGordon::
	trainerbattle_single TRAINER_GORDON, Route32_YoungsterGordonSeenText, Route32_YoungsterGordonBeatenText
	goto Route32_TrainerYoungsterGordon_Script



Route32_TrainerYoungsterGordon_Script::
	message Route32_YoungsterGordonAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route32_TrainerCamperRoland::
	trainerbattle_single TRAINER_ROLAND, Route32_CamperRolandSeenText, Route32_CamperRolandBeatenText
	goto Route32_TrainerCamperRoland_Script



Route32_TrainerCamperRoland_Script::
	message Route32_CamperRolandAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route32_TrainerPicnickerLiz1::
	trainerbattle_single TRAINER_LIZ_1, Route32_PicnickerLiz1SeenText, Route32_PicnickerLiz1BeatenText
	goto Route32_TrainerPicnickerLiz1_Script



Route32_TrainerPicnickerLiz1_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_PICNICKER_LIZ
	goto_if_set FLAG_ENGINE_LIZ_READY_FOR_REMATCH, Route32_TrainerPicnickerLiz1_Rematch
	@ TODO: checkcellnum PHONE_PICNICKER_LIZ
	goto_if_set FLAG_ENGINE_LIZ_READY_FOR_REMATCH, Route32_TrainerPicnickerLiz1_NumberAccepted
	goto_if_set FLAG_LIZ_ASKED_FOR_PHONE_NUMBER, Route32_TrainerPicnickerLiz1_AskAgain
	message Route32_PicnickerLiz1AfterText
	waitmessage
	waitbuttonpress
	setflag FLAG_LIZ_ASKED_FOR_PHONE_NUMBER
	call Route32_TrainerPicnickerLiz1_AskNumber1_Call
	goto Route32_TrainerPicnickerLiz1_AskForNumber

Route32_TrainerPicnickerLiz1_Rematch::
	call Route32_TrainerPicnickerLiz1_RematchStd_Call
	@ TODO: readmem wLizFightCount
	compare VAR_RESULT, 4
	goto_if_eq Route32_TrainerPicnickerLiz1_Fight4
	compare VAR_RESULT, 3
	goto_if_eq Route32_TrainerPicnickerLiz1_Fight3
	compare VAR_RESULT, 2
	goto_if_eq Route32_TrainerPicnickerLiz1_Fight2
	compare VAR_RESULT, 1
	goto_if_eq Route32_TrainerPicnickerLiz1_Fight1
	compare VAR_RESULT, 0
	goto_if_eq Route32_TrainerPicnickerLiz1_LoadFight0
	goto Route32_TrainerPicnickerLiz1_Fight4

Route32_TrainerPicnickerLiz1_NumberAccepted::
	goto Crystal_Std_NumberAcceptedFScript

Route32_TrainerPicnickerLiz1_AskAgain::
	call Route32_TrainerPicnickerLiz1_AskNumber2_Call
	goto Route32_TrainerPicnickerLiz1_AskForNumber


Route32_TrainerPicnickerLiz1_AskNumber1_Call::
	goto Crystal_Std_AskNumber1FScript_Call

Route32_TrainerName_LIZ1:
	.string "LIZ$"

Route32_TrainerPicnickerLiz1_AskForNumber::
	@ TODO: askforphonenumber PHONE_PICNICKER_LIZ
	compare VAR_RESULT, 1
	goto_if_eq Route32_TrainerPicnickerLiz1_PhoneFull
	compare VAR_RESULT, 2
	goto_if_eq Route32_TrainerPicnickerLiz1_NumberDeclined
	bufferstring 0, Route32_TrainerName_LIZ1
	call Route32_TrainerPicnickerLiz1_RegisteredNumber_Call
	goto Route32_TrainerPicnickerLiz1_NumberAccepted

Route32_TrainerPicnickerLiz1_RematchStd_Call::
	goto Crystal_Std_RematchFScript_Call

Route32_TrainerPicnickerLiz1_Fight4::
	goto_if_set FLAG_BEAT_ELITE_FOUR, Route32_TrainerPicnickerLiz1_LoadFight4
	goto Route32_TrainerPicnickerLiz1_Fight3

Route32_TrainerPicnickerLiz1_Fight3::
	goto_if_set FLAG_CLEARED_RADIO_TOWER, Route32_TrainerPicnickerLiz1_LoadFight3
	goto Route32_TrainerPicnickerLiz1_Fight2

Route32_TrainerPicnickerLiz1_Fight2::
	goto_if_set FLAG_CLEARED_ROCKET_HIDEOUT, Route32_TrainerPicnickerLiz1_LoadFight2
	goto Route32_TrainerPicnickerLiz1_Fight1

Route32_TrainerPicnickerLiz1_Fight1::
	goto_if_set FLAG_ENGINE_FLYPOINT_ECRUTEAK, Route32_TrainerPicnickerLiz1_LoadFight1
	goto Route32_TrainerPicnickerLiz1_LoadFight0

Route32_TrainerPicnickerLiz1_LoadFight0::
	trainerbattle_no_intro TRAINER_LIZ_1, Crystal_Text_Empty
	@ TODO: loadmem wLizFightCount, 1
	clearflag FLAG_ENGINE_LIZ_READY_FOR_REMATCH
	releaseall
	end

Route32_TrainerPicnickerLiz1_AskNumber2_Call::
	goto Crystal_Std_AskNumber2FScript_Call

Route32_TrainerPicnickerLiz1_PhoneFull::
	goto Crystal_Std_PhoneFullFScript

Route32_TrainerPicnickerLiz1_NumberDeclined::
	goto Crystal_Std_NumberDeclinedFScript

Route32_TrainerPicnickerLiz1_RegisteredNumber_Call::
	goto Crystal_Std_RegisteredNumberFScript_Call

Route32_TrainerPicnickerLiz1_LoadFight4::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_LIZ_4, Crystal_Text_Empty
	clearflag FLAG_ENGINE_LIZ_READY_FOR_REMATCH
	releaseall
	end

Route32_TrainerPicnickerLiz1_LoadFight3::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_LIZ_3, Crystal_Text_Empty
	@ TODO: loadmem wLizFightCount, 4
	clearflag FLAG_ENGINE_LIZ_READY_FOR_REMATCH
	releaseall
	end

Route32_TrainerPicnickerLiz1_LoadFight2::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_LIZ_2, Crystal_Text_Empty
	@ TODO: loadmem wLizFightCount, 3
	clearflag FLAG_ENGINE_LIZ_READY_FOR_REMATCH
	releaseall
	end

Route32_TrainerPicnickerLiz1_LoadFight1::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_LIZ_1, Crystal_Text_Empty
	@ TODO: loadmem wLizFightCount, 2
	clearflag FLAG_ENGINE_LIZ_READY_FOR_REMATCH
	releaseall
	end

Route32CooltrainerMScript::
	lock
	faceplayer
	goto Route32CooltrainerMContinueScene

Route32CooltrainerMContinueScene::
	goto_if_set FLAG_GOT_MIRACLE_SEED_IN_ROUTE_32, Route32CooltrainerMContinueScene_GotMiracleSeed
	goto_if_unset FLAG_BADGE01_GET, Route32CooltrainerMContinueScene_DontHaveZephyrBadge
	goto_if_set FLAG_GOT_TOGEPI_EGG_FROM_ELMS_AIDE, Route32CooltrainerMContinueScene_GiveMiracleSeed
	message Route32CooltrainerMText_AideIsWaiting
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route32CooltrainerMContinueScene_GotMiracleSeed::
	message Route32CooltrainerMText_ExperiencesShouldBeUseful
	waitmessage
	waitbuttonpress
	goto Route32CooltrainerMContinueScene_BagFull

Route32CooltrainerMContinueScene_DontHaveZephyrBadge::
	message Route32CooltrainerMText_VioletGym
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route32CooltrainerMContinueScene_GiveMiracleSeed::
	message Route32CooltrainerMText_HaveThisSeed
	waitmessage
	waitbuttonpress
	giveitem ITEM_MIRACLE_SEED, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route32CooltrainerMContinueScene_BagFull
	setflag FLAG_GOT_MIRACLE_SEED_IN_ROUTE_32
	goto Route32CooltrainerMContinueScene_GotMiracleSeed



Route32CooltrainerMContinueScene_BagFull::
	closemessage
	releaseall
	end



Route32_TrainerBirdKeeperPeter::
	trainerbattle_single TRAINER_PETER, Route32_BirdKeeperPeterSeenText, Route32_BirdKeeperPeterBeatenText
	goto Route32_TrainerBirdKeeperPeter_Script



Route32_TrainerBirdKeeperPeter_Script::
	message Route32_BirdKeeperPeterAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route32_SlowpokeTailSalesmanScript::
	lock
	faceplayer
	goto Route32__OfferToSellSlowpokeTail

Route32__OfferToSellSlowpokeTail::
	setvar VAR_SCENE_ROUTE_32, SCENE_ROUTE32_NOOP
	message Route32_Text_MillionDollarSlowpokeTail
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq Route32__OfferToSellSlowpokeTail_refused
	message Route32_Text_ThoughtKidsWereLoaded
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route32__OfferToSellSlowpokeTail_refused::
	message Route32_Text_RefusedToBuySlowpokeTail
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



Route32RoarTMGuyScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_TM05_ROAR, Route32RoarTMGuyScript_AlreadyHaveRoar
	message Route32_Text_RoarIntro
	waitmessage
	waitbuttonpress
	giveitem ITEM_TM05_ROAR, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route32RoarTMGuyScript_Finish
	setflag FLAG_GOT_TM05_ROAR
	goto Route32RoarTMGuyScript_AlreadyHaveRoar

Route32RoarTMGuyScript_AlreadyHaveRoar::
	message Route32_Text_RoarOutro
	waitmessage
	waitbuttonpress
	goto Route32RoarTMGuyScript_Finish


Route32RoarTMGuyScript_Finish::
	closemessage
	releaseall
	end


Route32_FriedaScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_POISON_BARB_FROM_FRIEDA, Route32_FriedaScript_Friday
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 5
	goto_if_ne Route32_FriedaScript_NotFriday
	goto_if_set FLAG_MET_FRIEDA_OF_FRIDAY, Route32_FriedaScript_MetFrieda
	message Route32_MeetFriedaText
	waitmessage
	waitbuttonpress
	setflag FLAG_MET_FRIEDA_OF_FRIDAY
	goto Route32_FriedaScript_MetFrieda

Route32_FriedaScript_Friday::
	message Route32_FriedaFridayText
	waitmessage
	waitbuttonpress
	goto Route32_FriedaScript_Done

Route32_FriedaScript_NotFriday::
	message Route32_FriedaNotFridayText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route32_FriedaScript_MetFrieda::
	message Route32_FriedaGivesGiftText
	waitmessage
	waitbuttonpress
	giveitem ITEM_POISON_BARB, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route32_FriedaScript_Done
	setflag FLAG_GOT_POISON_BARB_FROM_FRIEDA
	message Route32_FriedaGaveGiftText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



Route32_FriedaScript_Done::
	closemessage
	releaseall
	end




Route32CooltrainerMStopsYouScene::
	lockall
	turnobject 8, DIR_WEST
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	message Route32CooltrainerMText_WhatsTheHurry
	waitmessage
	waitbuttonpress
	closemessage
	@ TODO: follow PLAYER, ROUTE32_COOLTRAINER_M (no follow in this engine yet)
	applymovement OBJ_EVENT_ID_PLAYER, Route32_Movement_Route32CooltrainerMPushesYouBackToViolet
	waitmovement 0
	@ TODO: stopfollow (no follow in this engine yet)
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	call Route32CooltrainerMContinueScene_Call
	applymovement 8, Route32_Movement_Route32CooltrainerMReset1
	waitmovement 0
	applymovement 8, Route32_Movement_Route32CooltrainerMReset2
	waitmovement 0
	releaseall
	end


Route32_Movement_Route32CooltrainerMPushesYouBackToViolet:
	walk_up
	walk_up
	step_end

Route32CooltrainerMContinueScene_Call::
	goto_if_set FLAG_GOT_MIRACLE_SEED_IN_ROUTE_32, Route32CooltrainerMContinueScene_GotMiracleSeed_Call
	goto_if_unset FLAG_BADGE01_GET, Route32CooltrainerMContinueScene_DontHaveZephyrBadge_Call
	goto_if_set FLAG_GOT_TOGEPI_EGG_FROM_ELMS_AIDE, Route32CooltrainerMContinueScene_GiveMiracleSeed_Call
	message Route32CooltrainerMText_AideIsWaiting
	waitmessage
	waitbuttonpress
	closemessage
	return

Route32_Movement_Route32CooltrainerMReset1:
	walk_down
	step_end

Route32_Movement_Route32CooltrainerMReset2:
	walk_right
	step_end

Route32CooltrainerMContinueScene_GotMiracleSeed_Call::
	message Route32CooltrainerMText_ExperiencesShouldBeUseful
	waitmessage
	waitbuttonpress
	goto Route32CooltrainerMContinueScene_BagFull_Call

Route32CooltrainerMContinueScene_DontHaveZephyrBadge_Call::
	message Route32CooltrainerMText_VioletGym
	waitmessage
	waitbuttonpress
	closemessage
	return

Route32CooltrainerMContinueScene_GiveMiracleSeed_Call::
	message Route32CooltrainerMText_HaveThisSeed
	waitmessage
	waitbuttonpress
	giveitem ITEM_MIRACLE_SEED, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route32CooltrainerMContinueScene_BagFull_Call
	setflag FLAG_GOT_MIRACLE_SEED_IN_ROUTE_32
	goto Route32CooltrainerMContinueScene_GotMiracleSeed_Call

Route32CooltrainerMContinueScene_BagFull_Call::
	closemessage
	return

Route32WannaBuyASlowpokeTailScript::
	lockall
	turnobject 10, DIR_SOUTH
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	goto Route32__OfferToSellSlowpokeTail
