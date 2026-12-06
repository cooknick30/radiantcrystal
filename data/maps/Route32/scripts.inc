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
	setvar VAR_0x8008, 2
	call CrystalPhoneNpcScript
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
	setvar VAR_0x8008, 3
	call CrystalPhoneNpcScript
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
