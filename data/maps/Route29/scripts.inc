Route29_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route29TuscanyCallback_Callback
	.byte 0


Route29YoungsterScript::
	msgbox Route29_Text_Route29YoungsterText, MSGBOX_NPC
	return


Route29TeacherScript::
	msgbox Route29_Text_Route29TeacherText, MSGBOX_NPC
	return


Route29FruitTree::
	setvar VAR_0x8004, 1
	goto Crystal_EventScript_FruitTree
	return


Route29FisherScript::
	msgbox Route29_Text_Route29FisherText, MSGBOX_NPC
	return


Route29Potion::
	finditem ITEM_POTION
	return


Route29Sign1::
	msgbox Route29_Text_Route29Sign1Text, MSGBOX_SIGN
	return


Route29Sign2::
	msgbox Route29_Text_Route29Sign2Text, MSGBOX_SIGN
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
	special StartDudeTutorialBattle
	waitstate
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


Route29_CatchingTutorialDudeScript_Declined::
	message Route29_CatchingTutorialDeclinedText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end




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



Route29_TuscanyDoneScript::
	closemessage
	releaseall
	end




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
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, OBJ_EVENT_ID_PLAYER
	special Crystal_StartFollow
	applymovement 1, Route29_DudeMovementData1b
	waitmovement 0
	special Crystal_StopFollow
	special StartDudeTutorialBattle
	waitstate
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
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, OBJ_EVENT_ID_PLAYER
	special Crystal_StartFollow
	applymovement 1, Route29_DudeMovementData2b
	waitmovement 0
	special Crystal_StopFollow
	special StartDudeTutorialBattle
	waitstate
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
