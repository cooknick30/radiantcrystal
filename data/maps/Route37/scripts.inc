Route37_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route37SunnyCallback_Callback
	.byte 0


Route37Sign::
	msgbox Route37Sign_Text_0, MSGBOX_SIGN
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

Route37_TwinsAnnandanne1SeenText:
	.string "ANN: ANNE and I\n"
	.string "are in this to-\l"
	.string "gether!$"

Route37_TwinsAnnandanne1BeatenText:
	.string "ANN & ANNE: Nnn… A\n"
	.string "little too strong.$"

Route37_TrainerTwinsAnnandanne1_Script::
	message Route37_TwinsAnnandanne1AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route37_TwinsAnnandanne1AfterBattleText:
	.string "ANN: I can tell\n"
	.string "what my sister and\p"
	.string "my POKéMON are\n"
	.string "thinking.$"

Route37_TrainerTwinsAnnandanne2::
	trainerbattle_single TRAINER_TWINS_ANNANDANNE_2, Route37_TwinsAnnandanne2SeenText, Route37_TwinsAnnandanne2BeatenText
	goto Route37_TrainerTwinsAnnandanne2_Script

Route37_TwinsAnnandanne2SeenText:
	.string "ANNE: ANN and I\n"
	.string "are in this to-\l"
	.string "gether!$"

Route37_TwinsAnnandanne2BeatenText:
	.string "ANN & ANNE: Nnn… A\n"
	.string "little too strong.$"

Route37_TrainerTwinsAnnandanne2_Script::
	message Route37_TwinsAnnandanne2AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route37_TwinsAnnandanne2AfterBattleText:
	.string "ANNE: We share the\n"
	.string "same feelings as\l"
	.string "our POKéMON.$"

Route37_TrainerPsychicGreg::
	trainerbattle_single TRAINER_PSYCHIC_GREG, Route37_PsychicGregSeenText, Route37_PsychicGregBeatenText
	goto Route37_TrainerPsychicGreg_Script

Route37_PsychicGregSeenText:
	.string "POKéMON can't do a\n"
	.string "thing if they are\l"
	.string "asleep.\p"
	.string "I'll show you how\n"
	.string "scary that is!$"

Route37_PsychicGregBeatenText:
	.string "I lost. That's\n"
	.string "pretty sad…$"

Route37_TrainerPsychicGreg_Script::
	message Route37_PsychicGregAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route37_PsychicGregAfterBattleText:
	.string "Putting POKéMON to\n"
	.string "sleep or paralyz-\l"
	.string "ing them are good\l"
	.string "battle techniques.$"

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

Route37_MeetSunnyText:
	.string "SUNNY: Hi!\p"
	.string "I'm SUNNY of Sun-\n"
	.string "day, meaning it's\l"
	.string "Sunday today!$"

Route37_SunnySundayText:
	.string "SUNNY: My sisters\n"
	.string "and brothers are\l"
	.string "MONICA, TUSCANY,\l"
	.string "WESLEY, ARTHUR,\l"
	.string "FRIEDA and SANTOS.\p"
	.string "They're all older\n"
	.string "than me!$"

Route37_SunnyDoneScript::
	closemessage
	releaseall
	end

Route37_SunnyNotSundayText:
	.string "SUNNY: Isn't today\n"
	.string "Sunday?\l"
	.string "Um… I forgot!$"

Route37_SunnyScript_Kris::
	message Route37_SunnyGivesGiftText2
	waitmessage
	waitbuttonpress
	goto Route37_SunnyScript_next

Route37_SunnyGivesGiftText1:
	.string "I was told to give\n"
	.string "you this if I saw\l"
	.string "you!$"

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

Route37_SunnyGivesGiftText2:
	.string "I was told to give\n"
	.string "you this if I saw\l"
	.string "you!$"

Route37_SunnyGaveGiftText:
	.string "SUNNY: That thing…\p"
	.string "Um…\p"
	.string "… What was it now…\p"
	.string "…\p"
	.string "Oh! I remember\n"
	.string "now!\p"
	.string "A POKéMON that\n"
	.string "knows electric\p"
	.string "moves should hold\n"
	.string "it.\p"
	.string "My sis MONICA said\n"
	.string "it powers up\l"
	.string "electric moves!$"

Route37Sign_Text_0:
	.string "ROUTE 37$"
