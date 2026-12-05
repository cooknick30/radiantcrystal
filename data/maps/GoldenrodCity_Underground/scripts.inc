GoldenrodCity_Underground_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodUnderground_MAP_SCRIPT_ON_TRANSITION_Chain
	map_script MAP_SCRIPT_ON_LOAD, GoldenrodUndergroundCheckBasementKeyCallback_Callback
	.byte 0


GoldenrodUndergroundCoinCase::
	finditem ITEM_COIN_CASE
	return


GoldenrodUndergroundNoEntrySign::
	msgbox GoldenrodUndergroundNoEntrySign_Text_0, MSGBOX_SIGN
	return


GoldenrodUndergroundResetSwitchesCallback_Callback::
	clearflag FLAG_SWITCH_1
	clearflag FLAG_SWITCH_2
	clearflag FLAG_SWITCH_3
	clearflag FLAG_EMERGENCY_SWITCH
	clearflag FLAG_DOOR_1_OPEN
	clearflag FLAG_DOOR_2_OPEN
	clearflag FLAG_DOOR_3_OPEN
	clearflag FLAG_DOOR_4_OPEN
	clearflag FLAG_DOOR_5_OPEN
	clearflag FLAG_DOOR_6_OPEN
	clearflag FLAG_DOOR_7_OPEN
	clearflag FLAG_DOOR_8_OPEN
	clearflag FLAG_DOOR_9_OPEN
	clearflag FLAG_DOOR_10_OPEN
	clearflag FLAG_DOOR_11_OPEN
	setvar VAR_RESULT, 0
	copyvar VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS, VAR_RESULT
	end

GoldenrodUndergroundCheckBasementKeyCallback_Callback::
	goto_if_unset FLAG_USED_BASEMENT_KEY, GoldenrodUndergroundCheckBasementKeyCallback_LockBasementDoor_Callback
	end

GoldenrodUndergroundCheckBasementKeyCallback_LockBasementDoor_Callback::
	setmetatile 18, 6, 691, TRUE
	setmetatile 19, 6, 690, TRUE
	setmetatile 18, 7, 643, FALSE
	setmetatile 19, 7, 643, FALSE
	end

GoldenrodUndergroundCheckDayOfWeekCallback_Callback::
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 1
	goto_if_eq GoldenrodUndergroundCheckDayOfWeekCallback_Monday_Callback
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodUndergroundCheckDayOfWeekCallback_Tuesday_Callback
	compare VAR_RESULT, 3
	goto_if_eq GoldenrodUndergroundCheckDayOfWeekCallback_Wednesday_Callback
	compare VAR_RESULT, 4
	goto_if_eq GoldenrodUndergroundCheckDayOfWeekCallback_Thursday_Callback
	compare VAR_RESULT, 5
	goto_if_eq GoldenrodUndergroundCheckDayOfWeekCallback_Friday_Callback
	compare VAR_RESULT, 6
	goto_if_eq GoldenrodUndergroundCheckDayOfWeekCallback_Saturday_Callback
	setflag FLAG_GOLDENROD_UNDERGROUND_GRAMPS
	setflag FLAG_GOLDENROD_UNDERGROUND_OLDER_HAIRCUT_BROTHER
	clearflag FLAG_GOLDENROD_UNDERGROUND_YOUNGER_HAIRCUT_BROTHER
	clearflag FLAG_GOLDENROD_UNDERGROUND_GRANNY
	end

GoldenrodUndergroundCheckDayOfWeekCallback_Monday_Callback::
	setflag FLAG_GOLDENROD_UNDERGROUND_GRAMPS
	specialvar VAR_RESULT, Crystal_GetTimeOfDay
	compare VAR_RESULT, TIME_MORNING
	goto_if_ne GoldenrodUndergroundCheckDayOfWeekCallback_NotMondayMorning_Callback
	clearflag FLAG_GOLDENROD_UNDERGROUND_GRAMPS
	goto GoldenrodUndergroundCheckDayOfWeekCallback_NotMondayMorning_Callback

GoldenrodUndergroundCheckDayOfWeekCallback_Tuesday_Callback::
	setflag FLAG_GOLDENROD_UNDERGROUND_GRAMPS
	clearflag FLAG_GOLDENROD_UNDERGROUND_OLDER_HAIRCUT_BROTHER
	setflag FLAG_GOLDENROD_UNDERGROUND_YOUNGER_HAIRCUT_BROTHER
	setflag FLAG_GOLDENROD_UNDERGROUND_GRANNY
	end

GoldenrodUndergroundCheckDayOfWeekCallback_Wednesday_Callback::
	setflag FLAG_GOLDENROD_UNDERGROUND_GRAMPS
	setflag FLAG_GOLDENROD_UNDERGROUND_OLDER_HAIRCUT_BROTHER
	clearflag FLAG_GOLDENROD_UNDERGROUND_YOUNGER_HAIRCUT_BROTHER
	setflag FLAG_GOLDENROD_UNDERGROUND_GRANNY
	end

GoldenrodUndergroundCheckDayOfWeekCallback_Thursday_Callback::
	setflag FLAG_GOLDENROD_UNDERGROUND_GRAMPS
	clearflag FLAG_GOLDENROD_UNDERGROUND_OLDER_HAIRCUT_BROTHER
	setflag FLAG_GOLDENROD_UNDERGROUND_YOUNGER_HAIRCUT_BROTHER
	setflag FLAG_GOLDENROD_UNDERGROUND_GRANNY
	end

GoldenrodUndergroundCheckDayOfWeekCallback_Friday_Callback::
	setflag FLAG_GOLDENROD_UNDERGROUND_GRAMPS
	setflag FLAG_GOLDENROD_UNDERGROUND_OLDER_HAIRCUT_BROTHER
	clearflag FLAG_GOLDENROD_UNDERGROUND_YOUNGER_HAIRCUT_BROTHER
	setflag FLAG_GOLDENROD_UNDERGROUND_GRANNY
	end

GoldenrodUndergroundCheckDayOfWeekCallback_Saturday_Callback::
	setflag FLAG_GOLDENROD_UNDERGROUND_GRAMPS
	clearflag FLAG_GOLDENROD_UNDERGROUND_OLDER_HAIRCUT_BROTHER
	setflag FLAG_GOLDENROD_UNDERGROUND_YOUNGER_HAIRCUT_BROTHER
	clearflag FLAG_GOLDENROD_UNDERGROUND_GRANNY
	end

GoldenrodUndergroundCheckDayOfWeekCallback_NotMondayMorning_Callback::
	setflag FLAG_GOLDENROD_UNDERGROUND_OLDER_HAIRCUT_BROTHER
	setflag FLAG_GOLDENROD_UNDERGROUND_YOUNGER_HAIRCUT_BROTHER
	setflag FLAG_GOLDENROD_UNDERGROUND_GRANNY
	end

GoldenrodUnderground_MAP_SCRIPT_ON_TRANSITION_Chain::
	call GoldenrodUndergroundResetSwitchesCallback_Callback_Ret
	goto GoldenrodUndergroundCheckDayOfWeekCallback_Callback

GoldenrodUndergroundResetSwitchesCallback_Callback_Ret::
	call GoldenrodUndergroundResetSwitchesCallback_Callback
	return

GoldenrodUnderground_TrainerSupernerdEric::
	trainerbattle_single TRAINER_ERIC, GoldenrodUnderground_SupernerdEricSeenText, GoldenrodUnderground_SupernerdEricBeatenText
	goto GoldenrodUnderground_TrainerSupernerdEric_Script

GoldenrodUnderground_SupernerdEricSeenText:
	.string "I got booted out\n"
	.string "of the GAME COR-\l"
	.string "NER.\p"
	.string "I was trying to\n"
	.string "cheat using my\l"
	.string "POKéMON…$"

GoldenrodUnderground_SupernerdEricBeatenText:
	.string "…Grumble…$"

GoldenrodUnderground_TrainerSupernerdEric_Script::
	message GoldenrodUnderground_SupernerdEricAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUnderground_SupernerdEricAfterBattleText:
	.string "I guess I have to\n"
	.string "do things fair and\l"
	.string "square…$"

GoldenrodUnderground_TrainerSupernerdTeru::
	trainerbattle_single TRAINER_TERU, GoldenrodUnderground_SupernerdTeruSeenText, GoldenrodUnderground_SupernerdTeruBeatenText
	goto GoldenrodUnderground_TrainerSupernerdTeru_Script

GoldenrodUnderground_SupernerdTeruSeenText:
	.string "Do you consider\n"
	.string "type alignments in\l"
	.string "battle?\p"
	.string "If you know your\n"
	.string "type advantages,\p"
	.string "you'll do better\n"
	.string "in battle.$"

GoldenrodUnderground_SupernerdTeruBeatenText:
	.string "Ow, ow, ow!$"

GoldenrodUnderground_TrainerSupernerdTeru_Script::
	message GoldenrodUnderground_SupernerdTeruAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUnderground_SupernerdTeruAfterBattleText:
	.string "I know my POKéMON\n"
	.string "type alignments.\p"
	.string "But I only use one\n"
	.string "type of POKéMON.$"

GoldenrodUnderground_TrainerPokemaniacIssac::
	trainerbattle_single TRAINER_ISAAC, GoldenrodUnderground_PokemaniacIssacSeenText, GoldenrodUnderground_PokemaniacIssacBeatenText
	goto GoldenrodUnderground_TrainerPokemaniacIssac_Script

GoldenrodUnderground_PokemaniacIssacSeenText:
	.string "My POKéMON just\n"
	.string "got a haircut!\p"
	.string "I'll show you how\n"
	.string "strong it is!$"

GoldenrodUnderground_PokemaniacIssacBeatenText:
	.string "Aiyeeee!$"

GoldenrodUnderground_TrainerPokemaniacIssac_Script::
	message GoldenrodUnderground_PokemaniacIssacAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUnderground_PokemaniacIssacAfterBattleText:
	.string "Your POKéMON will\n"
	.string "like you more if\p"
	.string "you give them\n"
	.string "haircuts.$"

GoldenrodUnderground_TrainerPokemaniacDonald::
	trainerbattle_single TRAINER_DONALD, GoldenrodUnderground_PokemaniacDonaldSeenText, GoldenrodUnderground_PokemaniacDonaldBeatenText
	goto GoldenrodUnderground_TrainerPokemaniacDonald_Script

GoldenrodUnderground_PokemaniacDonaldSeenText:
	.string "I think you have\n"
	.string "some rare POKéMON\l"
	.string "with you.\p"
	.string "Let me see them!$"

GoldenrodUnderground_PokemaniacDonaldBeatenText:
	.string "Gaah! I lost!\n"
	.string "That makes me mad!$"

GoldenrodUnderground_TrainerPokemaniacDonald_Script::
	message GoldenrodUnderground_PokemaniacDonaldAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUnderground_PokemaniacDonaldAfterBattleText:
	.string "Are you making a\n"
	.string "POKéDEX? Here's a\l"
	.string "hot tip.\p"
	.string "The HIKER on ROUTE\n"
	.string "33, ANTHONY, is a\l"
	.string "good guy.\p"
	.string "He'll phone you if\n"
	.string "he sees any rare\l"
	.string "POKéMON.$"

GoldenrodUnderground_BargainMerchantScript::
	lock
	goto_if_set FLAG_ENGINE_GOLDENROD_UNDERGROUND_MERCHANT_CLOSED, GoldenrodUndergroundScript_ShopClosed
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 1
	goto_if_eq GoldenrodUnderground_BargainMerchantScript_CheckMorn
	goto GoldenrodUndergroundScript_ShopClosed

GoldenrodUndergroundScript_ShopClosed::
	message GoldenrodUndergroundWeAreNotOpenTodayText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUnderground_BargainMerchantScript_CheckMorn::
	specialvar VAR_RESULT, Crystal_GetTimeOfDay
	compare VAR_RESULT, TIME_MORNING
	goto_if_ne GoldenrodUndergroundScript_ShopClosed
	@ TODO: pokemart MARTTYPE_BARGAIN, 0
	closemessage
	releaseall
	end

GoldenrodUndergroundWeAreNotOpenTodayText:
	.string "We're not open\n"
	.string "today.$"

GoldenrodUnderground_OlderHaircutBrotherScript::
	lock
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodUnderground_OlderHaircutBrotherScript_DoHaircut
	compare VAR_RESULT, 4
	goto_if_eq GoldenrodUnderground_OlderHaircutBrotherScript_DoHaircut
	compare VAR_RESULT, 6
	goto_if_eq GoldenrodUnderground_OlderHaircutBrotherScript_DoHaircut
	goto GoldenrodUndergroundScript_ShopClosed

GoldenrodUnderground_OlderHaircutBrotherScript_DoHaircut::
	goto_if_set FLAG_ENGINE_GOLDENROD_UNDERGROUND_GOT_HAIRCUT, GoldenrodUnderground_OlderHaircutBrotherScript_AlreadyGotHaircut
	showmoneybox 0, 0, 0
	message GoldenrodUndergroundOlderHaircutBrotherOfferHaircutText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodUnderground_OlderHaircutBrotherScript_Refused
	checkmoney 500, 0
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodUnderground_OlderHaircutBrotherScript_NotEnoughMoney
	message GoldenrodUndergroundOlderHaircutBrotherAskWhichMonText
	waitmessage
	waitbuttonpress
	@ TODO: special OlderHaircutBrother
	compare VAR_RESULT, 0
	goto_if_eq GoldenrodUnderground_OlderHaircutBrotherScript_Refused
	compare VAR_RESULT, 1
	goto_if_eq GoldenrodUnderground_OlderHaircutBrotherScript_Refused
	setflag FLAG_ENGINE_GOLDENROD_UNDERGROUND_GOT_HAIRCUT
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodUnderground_OlderHaircutBrotherScript_two
	compare VAR_RESULT, 3
	goto_if_eq GoldenrodUnderground_OlderHaircutBrotherScript_three
	goto GoldenrodUnderground_OlderHaircutBrotherScript_else

GoldenrodUnderground_OlderHaircutBrotherScript_AlreadyGotHaircut::
	message GoldenrodUndergroundOlderHaircutBrotherOneHaircutADayText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUndergroundOlderHaircutBrotherOfferHaircutText:
	.string "Welcome!\p"
	.string "I run the POKéMON\n"
	.string "SALON!\p"
	.string "I'm the older and\n"
	.string "better of the two\l"
	.string "HAIRCUT BROTHERS.\p"
	.string "I can make your\n"
	.string "POKéMON beautiful\l"
	.string "for just ¥500.\p"
	.string "Would you like me\n"
	.string "to do that?$"

GoldenrodUnderground_OlderHaircutBrotherScript_Refused::
	message GoldenrodUndergroundOlderHaircutBrotherThatsAShameText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUnderground_OlderHaircutBrotherScript_NotEnoughMoney::
	message GoldenrodUndergroundOlderHaircutBrotherYoullNeedMoreMoneyText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUndergroundOlderHaircutBrotherAskWhichMonText:
	.string "Which POKéMON\n"
	.string "should I work on?$"

GoldenrodUnderground_OlderHaircutBrotherScript_two::
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1
	clearflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2
	clearflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_3
	goto GoldenrodUnderground_OlderHaircutBrotherScript_then

GoldenrodUnderground_OlderHaircutBrotherScript_three::
	clearflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2
	clearflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_3
	goto GoldenrodUnderground_OlderHaircutBrotherScript_then

GoldenrodUnderground_OlderHaircutBrotherScript_else::
	clearflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1
	clearflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_3
	goto GoldenrodUnderground_OlderHaircutBrotherScript_then

GoldenrodUndergroundOlderHaircutBrotherOneHaircutADayText:
	.string "I do only one\n"
	.string "haircut a day. I'm\l"
	.string "done for today.$"

GoldenrodUndergroundOlderHaircutBrotherThatsAShameText:
	.string "Is that right?\n"
	.string "That's a shame!$"

GoldenrodUndergroundOlderHaircutBrotherYoullNeedMoreMoneyText:
	.string "You'll need more\n"
	.string "money than that.$"

GoldenrodUnderground_OlderHaircutBrotherScript_then::
	removemoney 500, 0
	showmoneybox 0, 0, 0
	message GoldenrodUndergroundOlderHaircutBrotherWatchItBecomeBeautifulText
	waitmessage
	waitbuttonpress
	closemessage
	hidemoneybox
	fadescreen FADE_TO_WHITE
	playbgm MUS_HEAL, FALSE
	delay 120
	fadescreen FADE_FROM_WHITE
	fadedefaultbgm
	message GoldenrodUndergroundOlderHaircutBrotherAllDoneText
	waitmessage
	waitbuttonpress
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, GoldenrodUnderground_EitherHaircutBrotherScript_SlightlyHappier
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2, GoldenrodUnderground_EitherHaircutBrotherScript_Happier
	goto GoldenrodUnderground_EitherHaircutBrotherScript_MuchHappier

GoldenrodUndergroundOlderHaircutBrotherWatchItBecomeBeautifulText:
	.string "OK! Watch it\n"
	.string "become beautiful!$"

GoldenrodUndergroundOlderHaircutBrotherAllDoneText:
	.string "There! All done!$"

GoldenrodUnderground_EitherHaircutBrotherScript_SlightlyHappier::
	message GoldenrodUnderground_HaircutBrosText_SlightlyHappier
	waitmessage
	@ TODO: special PlayCurMonCry
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUnderground_EitherHaircutBrotherScript_Happier::
	message GoldenrodUnderground_HaircutBrosText_Happier
	waitmessage
	@ TODO: special PlayCurMonCry
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUnderground_EitherHaircutBrotherScript_MuchHappier::
	message GoldenrodUnderground_HaircutBrosText_MuchHappier
	waitmessage
	@ TODO: special PlayCurMonCry
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUnderground_HaircutBrosText_SlightlyHappier:
	.string "{STR_VAR_1} looks a\n"
	.string "little happier.$"

GoldenrodUnderground_HaircutBrosText_Happier:
	.string "{STR_VAR_1} looks\n"
	.string "happy.$"

GoldenrodUnderground_HaircutBrosText_MuchHappier:
	.string "{STR_VAR_1} looks\n"
	.string "delighted!$"

GoldenrodUnderground_YoungerHaircutBrotherScript::
	lock
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 0
	goto_if_eq GoldenrodUnderground_YoungerHaircutBrotherScript_DoHaircut
	compare VAR_RESULT, 3
	goto_if_eq GoldenrodUnderground_YoungerHaircutBrotherScript_DoHaircut
	compare VAR_RESULT, 5
	goto_if_eq GoldenrodUnderground_YoungerHaircutBrotherScript_DoHaircut
	goto GoldenrodUndergroundScript_ShopClosed

GoldenrodUnderground_YoungerHaircutBrotherScript_DoHaircut::
	goto_if_set FLAG_ENGINE_GOLDENROD_UNDERGROUND_GOT_HAIRCUT, GoldenrodUnderground_YoungerHaircutBrotherScript_AlreadyGotHaircut
	showmoneybox 0, 0, 0
	message GoldenrodUndergroundYoungerHaircutBrotherOfferHaircutText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodUnderground_YoungerHaircutBrotherScript_Refused
	checkmoney 300, 0
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodUnderground_YoungerHaircutBrotherScript_NotEnoughMoney
	message GoldenrodUndergroundYoungerHaircutBrotherAskWhichMonText
	waitmessage
	waitbuttonpress
	@ TODO: special YoungerHaircutBrother
	compare VAR_RESULT, 0
	goto_if_eq GoldenrodUnderground_YoungerHaircutBrotherScript_Refused
	compare VAR_RESULT, 1
	goto_if_eq GoldenrodUnderground_YoungerHaircutBrotherScript_Refused
	setflag FLAG_ENGINE_GOLDENROD_UNDERGROUND_GOT_HAIRCUT
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodUnderground_YoungerHaircutBrotherScript_two
	compare VAR_RESULT, 3
	goto_if_eq GoldenrodUnderground_YoungerHaircutBrotherScript_three
	goto GoldenrodUnderground_YoungerHaircutBrotherScript_else

GoldenrodUnderground_YoungerHaircutBrotherScript_AlreadyGotHaircut::
	message GoldenrodUndergroundYoungerHaircutBrotherOneHaircutADayText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUndergroundYoungerHaircutBrotherOfferHaircutText:
	.string "Welcome to the\n"
	.string "POKéMON SALON!\p"
	.string "I'm the younger\n"
	.string "and less expen-\l"
	.string "sive of the two\l"
	.string "HAIRCUT BROTHERS.\p"
	.string "I'll spiff up your\n"
	.string "POKéMON for just\l"
	.string "¥300.\p"
	.string "So? How about it?$"

GoldenrodUnderground_YoungerHaircutBrotherScript_Refused::
	message GoldenrodUndergroundYoungerHaircutBrotherHowDisappointingText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUnderground_YoungerHaircutBrotherScript_NotEnoughMoney::
	message GoldenrodUndergroundYoungerHaircutBrotherShortOnFundsText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUndergroundYoungerHaircutBrotherAskWhichMonText:
	.string "OK, which POKéMON\n"
	.string "should I do?$"

GoldenrodUnderground_YoungerHaircutBrotherScript_two::
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1
	clearflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2
	clearflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_3
	goto GoldenrodUnderground_YoungerHaircutBrotherScript_then

GoldenrodUnderground_YoungerHaircutBrotherScript_three::
	clearflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2
	clearflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_3
	goto GoldenrodUnderground_YoungerHaircutBrotherScript_then

GoldenrodUnderground_YoungerHaircutBrotherScript_else::
	clearflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1
	clearflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_3
	goto GoldenrodUnderground_YoungerHaircutBrotherScript_then

GoldenrodUndergroundYoungerHaircutBrotherOneHaircutADayText:
	.string "I can do only one\n"
	.string "haircut a day.\p"
	.string "Sorry, but I'm all\n"
	.string "done for today.$"

GoldenrodUndergroundYoungerHaircutBrotherHowDisappointingText:
	.string "No? \n"
	.string "How disappointing!$"

GoldenrodUndergroundYoungerHaircutBrotherShortOnFundsText:
	.string "You're a little\n"
	.string "short on funds.$"

GoldenrodUnderground_YoungerHaircutBrotherScript_then::
	removemoney 300, 0
	showmoneybox 0, 0, 0
	message GoldenrodUndergroundYoungerHaircutBrotherIllMakeItLookCoolText
	waitmessage
	waitbuttonpress
	closemessage
	hidemoneybox
	fadescreen FADE_TO_WHITE
	playbgm MUS_HEAL, FALSE
	delay 120
	fadescreen FADE_FROM_WHITE
	fadedefaultbgm
	message GoldenrodUndergroundYoungerHaircutBrotherAllDoneText
	waitmessage
	waitbuttonpress
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, GoldenrodUnderground_EitherHaircutBrotherScript_SlightlyHappier
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2, GoldenrodUnderground_EitherHaircutBrotherScript_Happier
	goto GoldenrodUnderground_EitherHaircutBrotherScript_MuchHappier

GoldenrodUndergroundYoungerHaircutBrotherIllMakeItLookCoolText:
	.string "OK! I'll make it\n"
	.string "look cool!$"

GoldenrodUndergroundYoungerHaircutBrotherAllDoneText:
	.string "There we go!\n"
	.string "All done!$"

GoldenrodUnderground_BitterMerchantScript::
	lock
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 0
	goto_if_eq GoldenrodUnderground_BitterMerchantScript_Open
	compare VAR_RESULT, 6
	goto_if_eq GoldenrodUnderground_BitterMerchantScript_Open
	goto GoldenrodUndergroundScript_ShopClosed

	.align 2
GoldenrodUnderground_MartUnderground:
	.2byte ITEM_ENERGY_POWDER
	.2byte ITEM_ENERGY_ROOT
	.2byte ITEM_HEAL_POWDER
	.2byte ITEM_REVIVAL_HERB
	.2byte ITEM_NONE

GoldenrodUnderground_BitterMerchantScript_Open::
	message gText_HowMayIHelpYou
	waitmessage
	pokemart GoldenrodUnderground_MartUnderground
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

GoldenrodUnderground_BasementDoorScript::
	lockall
	goto_if_set FLAG_USED_BASEMENT_KEY, GoldenrodUnderground_BasementDoorScript_Open
	checkitem ITEM_BASEMENT_KEY, 1
	compare VAR_RESULT, FALSE
	goto_if_ne GoldenrodUnderground_BasementDoorScript_Unlock
	message GoldenrodUndergroundTheDoorsLockedText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUnderground_BasementDoorScript_Open::
	message GoldenrodUndergroundTheDoorIsOpenText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUnderground_BasementDoorScript_Unlock::
	playse SE_SHOP
	message GoldenrodUndergroundBasementKeyOpenedDoorText
	waitmessage
	waitbuttonpress
	closemessage
	setmetatile 18, 6, 645, FALSE
	setmetatile 19, 6, 690, TRUE
	setmetatile 18, 7, 643, FALSE
	setmetatile 19, 7, 643, FALSE
	special DrawWholeMapView
	closemessage
	setflag FLAG_USED_BASEMENT_KEY
	releaseall
	end

GoldenrodUndergroundTheDoorsLockedText:
	.string "The door's locked…$"

GoldenrodUndergroundTheDoorIsOpenText:
	.string "The door is open.$"

GoldenrodUndergroundBasementKeyOpenedDoorText:
	.string "The BASEMENT KEY\n"
	.string "opened the door.$"

GoldenrodUndergroundNoEntrySign_Text_0:
	.string "NO ENTRY BEYOND\n"
	.string "THIS POINT$"
