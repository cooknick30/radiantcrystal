Route37_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route37SunnyCallback_Callback
	.byte 0


Route37FruitTree1::
	setvar VAR_0x8004, 17
	goto Crystal_EventScript_FruitTree
	return


Route37FruitTree2::
	setvar VAR_0x8004, 18
	goto Crystal_EventScript_FruitTree
	return


Route37FruitTree3::
	setvar VAR_0x8004, 19
	goto Crystal_EventScript_FruitTree
	return


Route37Sign::
	msgbox Route37_Text_Route37SignText, MSGBOX_SIGN
	return


Route37SunnyCallback_Callback::
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 0
	goto_if_eq Route37SunnyCallback_SunnyAppears_Callback
	setflag FLAG_ROUTE_37_SUNNY_OF_SUNDAY
	end

Route37SunnyCallback_SunnyAppears_Callback::
	clearflag FLAG_ROUTE_37_SUNNY_OF_SUNDAY
	end

Route37_TrainerTwinsAnnandanne1::
	trainerbattle_single TRAINER_TWINS_ANNANDANNE_1, Route37_TwinsAnnandanne1SeenText, Route37_TwinsAnnandanne1BeatenText
	goto Route37_TrainerTwinsAnnandanne1_Script



Route37_TrainerTwinsAnnandanne1_Script::
	message Route37_TwinsAnnandanne1AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route37_TrainerTwinsAnnandanne2::
	trainerbattle_single TRAINER_TWINS_ANNANDANNE_2, Route37_TwinsAnnandanne2SeenText, Route37_TwinsAnnandanne2BeatenText
	goto Route37_TrainerTwinsAnnandanne2_Script



Route37_TrainerTwinsAnnandanne2_Script::
	message Route37_TwinsAnnandanne2AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route37_TrainerPsychicGreg::
	trainerbattle_single TRAINER_PSYCHIC_GREG, Route37_PsychicGregSeenText, Route37_PsychicGregBeatenText
	goto Route37_TrainerPsychicGreg_Script



Route37_TrainerPsychicGreg_Script::
	message Route37_PsychicGregAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route37_SunnyScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_MAGNET_FROM_SUNNY, Route37_SunnySundayScript
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 0
	goto_if_ne Route37_SunnyNotSundayScript
	goto_if_set FLAG_MET_SUNNY_OF_SUNDAY, Route37_SunnyScript_MetSunny
	message Route37_MeetSunnyText
	waitmessage
	waitbuttonpress
	setflag FLAG_MET_SUNNY_OF_SUNDAY
	goto Route37_SunnyScript_MetSunny

Route37_SunnySundayScript::
	message Route37_SunnySundayText
	waitmessage
	waitbuttonpress
	goto Route37_SunnyDoneScript

Route37_SunnyNotSundayScript::
	message Route37_SunnyNotSundayText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route37_SunnyScript_MetSunny::
	checkplayergender
	compare VAR_RESULT, FALSE
	goto_if_ne Route37_SunnyScript_Kris
	message Route37_SunnyGivesGiftText1
	waitmessage
	waitbuttonpress
	goto Route37_SunnyScript_next



Route37_SunnyDoneScript::
	closemessage
	releaseall
	end


Route37_SunnyScript_Kris::
	message Route37_SunnyGivesGiftText2
	waitmessage
	waitbuttonpress
	goto Route37_SunnyScript_next


Route37_SunnyScript_next::
	giveitem ITEM_MAGNET, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route37_SunnyDoneScript
	setflag FLAG_GOT_MAGNET_FROM_SUNNY
	message Route37_SunnyGaveGiftText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
