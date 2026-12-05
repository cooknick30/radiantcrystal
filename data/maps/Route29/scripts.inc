Route29_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route29TuscanyCallback_Callback
	.byte 0


Route29YoungsterScript::
	msgbox Route29YoungsterScript_Text_0, MSGBOX_NPC
	return


Route29TeacherScript::
	msgbox Route29TeacherScript_Text_0, MSGBOX_NPC
	return


Route29FisherScript::
	msgbox Route29FisherScript_Text_0, MSGBOX_NPC
	return


Route29Potion::
	finditem ITEM_POTION
	return


Route29Sign1::
	msgbox Route29Sign1_Text_0, MSGBOX_SIGN
	return


Route29Sign2::
	msgbox Route29Sign1_Text_0, MSGBOX_SIGN
	return


Route29TuscanyCallback_Callback::
	goto_if_set FLAG_BADGE01_GET, Route29TuscanyCallback_DoesTuscanyAppear_Callback
	goto Route29TuscanyCallback_TuscanyDisappears_Callback

Route29TuscanyCallback_DoesTuscanyAppear_Callback::
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 2
	goto_if_ne Route29TuscanyCallback_TuscanyDisappears_Callback
	clearflag FLAG_ROUTE_29_TUSCANY_OF_TUESDAY
	end

Route29TuscanyCallback_TuscanyDisappears_Callback::
	setflag FLAG_ROUTE_29_TUSCANY_OF_TUESDAY
	end

Route29_CatchingTutorialDudeScript::
	lock
	faceplayer
	specialvar VAR_RESULT, Crystal_GetBoxSpace
	compare VAR_RESULT, 0
	goto_if_eq Route29_CatchingTutorialDudeScript_BoxFull
	goto_if_set FLAG_LEARNED_TO_CATCH_POKEMON, Route29_CatchingTutorialDudeScript_BoxFull
	goto_if_unset FLAG_GAVE_MYSTERY_EGG_TO_ELM, Route29_CatchingTutorialDudeScript_BoxFull
	message Route29_CatchingTutorialRepeatText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq Route29_CatchingTutorialDudeScript_Declined
	closemessage
	@ TODO: catchtutorial BATTLETYPE_TUTORIAL
	message Route29_CatchingTutorialDebriefText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_LEARNED_TO_CATCH_POKEMON
	releaseall
	end

Route29_CatchingTutorialDudeScript_BoxFull::
	message Route29_CatchingTutorialBoxFullText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route29_CatchingTutorialRepeatText:
	.string "Huh? You want me\n"
	.string "to show you how to\l"
	.string "catch POKéMON?$"

Route29_CatchingTutorialDudeScript_Declined::
	message Route29_CatchingTutorialDeclinedText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route29_CatchingTutorialDebriefText:
	.string "That's how you do\n"
	.string "it.\p"
	.string "If you weaken them\n"
	.string "first, POKéMON are\l"
	.string "easier to catch.$"

Route29_CatchingTutorialBoxFullText:
	.string "POKéMON hide in\n"
	.string "the grass. Who\p"
	.string "knows when they'll\n"
	.string "pop out…$"

Route29_CatchingTutorialDeclinedText:
	.string "Oh. Fine, then.\p"
	.string "Anyway, if you\n"
	.string "want to catch\p"
	.string "POKéMON, you have\n"
	.string "to walk a lot.$"

Route29CooltrainerMScript::
	lock
	faceplayer
	specialvar VAR_RESULT, Crystal_GetTimeOfDay
	compare VAR_RESULT, TIME_DAY
	goto_if_eq Route29CooltrainerMScript_day_morn
	specialvar VAR_RESULT, Crystal_GetTimeOfDay
	compare VAR_RESULT, TIME_NIGHT
	goto_if_eq Route29CooltrainerMScript_nite
	goto Route29CooltrainerMScript_day_morn

Route29CooltrainerMScript_day_morn::
	message Route29CooltrainerMText_WaitingForNight
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route29CooltrainerMScript_nite::
	message Route29CooltrainerMText_WaitingForMorning
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route29CooltrainerMText_WaitingForNight:
	.string "I'm waiting for\n"
	.string "POKéMON that\p"
	.string "appear only at\n"
	.string "night.$"

Route29CooltrainerMText_WaitingForMorning:
	.string "I'm waiting for\n"
	.string "POKéMON that\p"
	.string "appear only in the\n"
	.string "morning.$"

Route29_TuscanyScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_PINK_BOW_FROM_TUSCANY, Route29_TuscanyTuesdayScript
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 2
	goto_if_ne Route29_TuscanyNotTuesdayScript
	goto_if_set FLAG_MET_TUSCANY_OF_TUESDAY, Route29_TuscanyScript_MetTuscany
	message Route29_MeetTuscanyText
	waitmessage
	waitbuttonpress
	setflag FLAG_MET_TUSCANY_OF_TUESDAY
	goto Route29_TuscanyScript_MetTuscany

Route29_TuscanyTuesdayScript::
	message Route29_TuscanyTuesdayText
	waitmessage
	waitbuttonpress
	goto Route29_TuscanyDoneScript

Route29_TuscanyNotTuesdayScript::
	message Route29_TuscanyNotTuesdayText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route29_TuscanyScript_MetTuscany::
	message Route29_TuscanyGivesGiftText
	waitmessage
	waitbuttonpress
	giveitem ITEM_PINK_BOW, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route29_TuscanyDoneScript
	setflag FLAG_GOT_PINK_BOW_FROM_TUSCANY
	message Route29_TuscanyGaveGiftText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route29_MeetTuscanyText:
	.string "TUSCANY: I do be-\n"
	.string "lieve that this is\p"
	.string "the first time\n"
	.string "we've met?\p"
	.string "Please allow me to\n"
	.string "introduce myself.\p"
	.string "I am TUSCANY of\n"
	.string "Tuesday.$"

Route29_TuscanyTuesdayText:
	.string "TUSCANY: Have you\n"
	.string "met MONICA, my\l"
	.string "older sister?\p"
	.string "Or my younger\n"
	.string "brother, WESLEY?\p"
	.string "I am the second of\n"
	.string "seven children.$"

Route29_TuscanyDoneScript::
	closemessage
	releaseall
	end

Route29_TuscanyNotTuesdayText:
	.string "TUSCANY: Today is\n"
	.string "not Tuesday. That\l"
	.string "is unfortunate…$"

Route29_TuscanyGivesGiftText:
	.string "By way of intro-\n"
	.string "duction, please\p"
	.string "accept this gift,\n"
	.string "a PINK BOW.$"

Route29_TuscanyGaveGiftText:
	.string "TUSCANY: Wouldn't\n"
	.string "you agree that it\l"
	.string "is most adorable?\p"
	.string "It strengthens\n"
	.string "normal-type moves.\p"
	.string "I am certain it\n"
	.string "will be of use.$"

Route29Tutorial1::
	lockall
	turnobject 1, DIR_NORTH
	applymovement 1, Crystal_Movement_EmoteShock
	waitmovement 0
	applymovement 1, Route29_DudeMovementData1a
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	setflag FLAG_DUDE_TALKED_TO_YOU
	message Route29_CatchingTutorialIntroText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq Route29_Script_RefusedTutorial1
	closemessage
	@ TODO: follow ROUTE29_COOLTRAINER_M1, PLAYER (no follow in this engine yet)
	applymovement 1, Route29_DudeMovementData1b
	waitmovement 0
	@ TODO: stopfollow (no follow in this engine yet)
	@ TODO: catchtutorial BATTLETYPE_TUTORIAL
	turnobject 1, DIR_NORTH
	message Route29_CatchingTutorialDebriefText
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_SCENE_ROUTE_29, SCENE_ROUTE29_NOOP
	setflag FLAG_LEARNED_TO_CATCH_POKEMON
	releaseall
	end

Route29_DudeMovementData1a:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	step_end

Route29_CatchingTutorialIntroText:
	.string "I've seen you a\n"
	.string "couple times. How\p"
	.string "many POKéMON have\n"
	.string "you caught?\p"
	.string "Would you like me\n"
	.string "to show you how to\l"
	.string "catch POKéMON?$"

Route29_Script_RefusedTutorial1::
	message Route29_CatchingTutorialDeclinedText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 1, Route29_DudeMovementData1b
	waitmovement 0
	setvar VAR_SCENE_ROUTE_29, SCENE_ROUTE29_NOOP
	releaseall
	end

Route29_DudeMovementData1b:
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

Route29Tutorial2::
	lockall
	turnobject 1, DIR_NORTH
	applymovement 1, Crystal_Movement_EmoteShock
	waitmovement 0
	applymovement 1, Route29_DudeMovementData2a
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	setflag FLAG_DUDE_TALKED_TO_YOU
	message Route29_CatchingTutorialIntroText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq Route29_Script_RefusedTutorial2
	closemessage
	@ TODO: follow ROUTE29_COOLTRAINER_M1, PLAYER (no follow in this engine yet)
	applymovement 1, Route29_DudeMovementData2b
	waitmovement 0
	@ TODO: stopfollow (no follow in this engine yet)
	@ TODO: catchtutorial BATTLETYPE_TUTORIAL
	turnobject 1, DIR_NORTH
	message Route29_CatchingTutorialDebriefText
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_SCENE_ROUTE_29, SCENE_ROUTE29_NOOP
	setflag FLAG_LEARNED_TO_CATCH_POKEMON
	releaseall
	end

Route29_DudeMovementData2a:
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	step_end

Route29_Script_RefusedTutorial2::
	message Route29_CatchingTutorialDeclinedText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 1, Route29_DudeMovementData2b
	waitmovement 0
	setvar VAR_SCENE_ROUTE_29, SCENE_ROUTE29_NOOP
	releaseall
	end

Route29_DudeMovementData2b:
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	step_end

Route29YoungsterScript_Text_0:
	.string "Yo. How are your\n"
	.string "POKéMON?\p"
	.string "If they're weak\n"
	.string "and not ready for\p"
	.string "battle, keep out\n"
	.string "of the grass.$"

Route29TeacherScript_Text_0:
	.string "See those ledges?\n"
	.string "It's scary to jump\l"
	.string "off them.\p"
	.string "But you can go to\n"
	.string "NEW BARK without\p"
	.string "walking through\n"
	.string "the grass.$"

Route29FisherScript_Text_0:
	.string "I wanted to take a\n"
	.string "break, so I saved\p"
	.string "to record my\n"
	.string "progress.$"

Route29Sign1_Text_0:
	.string "ROUTE 29\p"
	.string "CHERRYGROVE CITY -\n"
	.string "NEW BARK TOWN$"
