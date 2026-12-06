NewBarkTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, NewBarkTownFlypointCallback_Callback
	.byte 0


NewBarkTownFisherScript::
	msgbox NewBarkTown_Text_Text_ElmDiscoveredNewMon, MSGBOX_NPC
	return


NewBarkTownSign::
	msgbox NewBarkTown_Text_NewBarkTownSignText, MSGBOX_SIGN
	return


NewBarkTownPlayersHouseSign::
	msgbox NewBarkTown_Text_NewBarkTownPlayersHouseSignText, MSGBOX_SIGN
	return


NewBarkTownElmsLabSign::
	msgbox NewBarkTown_Text_NewBarkTownElmsLabSignText, MSGBOX_SIGN
	return


NewBarkTownElmsHouseSign::
	msgbox NewBarkTown_Text_NewBarkTownElmsHouseSignText, MSGBOX_SIGN
	return


NewBarkTownFlypointCallback_Callback::
	setflag FLAG_VISITED_NEW_BARK_TOWN
	setflag FLAG_TEMP_1 @ keep the Running Shoes scene's Mom hidden
	clearflag FLAG_FIRST_TIME_BANKING_WITH_MOM
	end

NewBarkTownTeacherScript::
	lock
	faceplayer
	goto_if_set FLAG_TALKED_TO_MOM_AFTER_MYSTERY_EGG_QUEST, NewBarkTownTeacherScript_CallMom
	goto_if_set FLAG_GAVE_MYSTERY_EGG_TO_ELM, NewBarkTownTeacherScript_TellMomYoureLeaving
	goto_if_set FLAG_GOT_A_POKEMON_FROM_ELM, NewBarkTownTeacherScript_MonIsAdorable
	message NewBarkTown_Text_GearIsImpressive
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

NewBarkTownTeacherScript_CallMom::
	message NewBarkTown_Text_CallMomOnGear
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

NewBarkTownTeacherScript_TellMomYoureLeaving::
	message NewBarkTown_Text_TellMomIfLeaving
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

NewBarkTownTeacherScript_MonIsAdorable::
	message NewBarkTown_Text_YourMonIsAdorable
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end





NewBarkTownRivalScript::
	lock
	message NewBarkTownRivalText1
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 3, DIR_WEST
	message NewBarkTownRivalText2
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_0x8004, OBJ_EVENT_ID_PLAYER
	setvar VAR_0x8005, 3
	special Crystal_StartFollow
	applymovement OBJ_EVENT_ID_PLAYER, NewBarkTown_RivalPushesYouAwayMovement
	waitmovement 0
	special Crystal_StopFollow
	delay 10
	turnobject 3, DIR_SOUTH
	delay 10
	playse SE_SELECT
	applymovement OBJ_EVENT_ID_PLAYER, NewBarkTown_RivalShovesYouOutMovement
	waitmovement 0
	applymovement 3, NewBarkTown_RivalReturnsToTheShadowsMovement
	waitmovement 0
	releaseall
	end



NewBarkTown_RivalPushesYouAwayMovement:
	face_up
	walk_down
	step_end

NewBarkTown_RivalShovesYouOutMovement:
	face_up
	lock_facing_direction
	jump_2_down
	unlock_facing_direction
	step_end

NewBarkTown_RivalReturnsToTheShadowsMovement:
	walk_right
	step_end

NewBarkTown_TeacherStopsYouScene1::
	lockall
	playbgm MUS_MOMS_THEME, FALSE
	turnobject 1, DIR_WEST
	message NewBarkTown_Text_WaitPlayer
	waitmessage
	waitbuttonpress
	closemessage
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	applymovement 1, NewBarkTown_TeacherRunsToYouMovement1
	waitmovement 0
	message NewBarkTown_Text_WhatDoYouThinkYoureDoing
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, OBJ_EVENT_ID_PLAYER
	special Crystal_StartFollow
	applymovement 1, NewBarkTown_TeacherBringsYouBackMovement1
	waitmovement 0
	special Crystal_StopFollow
	message NewBarkTown_Text_ItsDangerousToGoAlone
	waitmessage
	waitbuttonpress
	closemessage
	fadedefaultbgm
	releaseall
	end


NewBarkTown_TeacherRunsToYouMovement1:
	walk_left
	walk_left
	walk_left
	walk_left
	step_end


NewBarkTown_TeacherBringsYouBackMovement1:
	walk_right
	walk_right
	walk_right
	walk_right
	face_left
	step_end


NewBarkTown_TeacherStopsYouScene2::
	lockall
	playbgm MUS_MOMS_THEME, FALSE
	turnobject 1, DIR_WEST
	message NewBarkTown_Text_WaitPlayer
	waitmessage
	waitbuttonpress
	closemessage
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	applymovement 1, NewBarkTown_TeacherRunsToYouMovement2
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	message NewBarkTown_Text_WhatDoYouThinkYoureDoing
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, OBJ_EVENT_ID_PLAYER
	special Crystal_StartFollow
	applymovement 1, NewBarkTown_TeacherBringsYouBackMovement2
	waitmovement 0
	special Crystal_StopFollow
	message NewBarkTown_Text_ItsDangerousToGoAlone
	waitmessage
	waitbuttonpress
	closemessage
	fadedefaultbgm
	releaseall
	end

NewBarkTown_TeacherRunsToYouMovement2:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	face_down
	step_end

NewBarkTown_TeacherBringsYouBackMovement2:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	face_left
	step_end


@ Radiant Crystal: the first time the player heads for Route 29 with a
@ POKéMON, Mom runs out after them with the Running Shoes. Mom (object 4)
@ waits off-screen at (10,7) until the scene adds her.
NewBarkTown_MomRunningShoesScene1::
	lockall
	call NewBarkTown_MomRunningShoes_CallOut
	applymovement 4, NewBarkTown_MomRunsToYouMovement1
	waitmovement 0
	call NewBarkTown_MomRunningShoes_Give
	applymovement 4, NewBarkTown_MomRunsHomeMovement1
	waitmovement 0
	goto NewBarkTown_MomRunningShoes_End

NewBarkTown_MomRunningShoesScene2::
	lockall
	call NewBarkTown_MomRunningShoes_CallOut
	applymovement 4, NewBarkTown_MomRunsToYouMovement2
	waitmovement 0
	call NewBarkTown_MomRunningShoes_Give
	applymovement 4, NewBarkTown_MomRunsHomeMovement2
	waitmovement 0
	goto NewBarkTown_MomRunningShoes_End

NewBarkTown_MomRunningShoes_CallOut::
	playbgm MUS_MOMS_THEME, FALSE
	message NewBarkTown_Text_MomWaitUp
	waitmessage
	waitbuttonpress
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFastestRight
	waitmovement 0
	clearflag FLAG_TEMP_1
	addobject 4
	return

NewBarkTown_MomRunningShoes_Give::
	message NewBarkTown_Text_MomBroughtRunningShoes
	waitmessage
	waitbuttonpress
	playfanfare MUS_OBTAIN_ITEM
	message NewBarkTown_Text_PutOnRunningShoes
	waitmessage
	waitfanfare
	setflag FLAG_SYS_B_DASH
	setflag FLAG_RECEIVED_RUNNING_SHOES
	message NewBarkTown_Text_MomExplainsRunningShoes
	waitmessage
	waitbuttonpress
	closemessage
	return

NewBarkTown_MomRunningShoes_End::
	removeobject 4
	setvar VAR_SCENE_NEW_BARK_TOWN, SCENE_NEWBARKTOWN_GOT_RUNNING_SHOES
	fadedefaultbgm
	releaseall
	end

NewBarkTown_MomRunsToYouMovement1:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	face_left
	step_end

NewBarkTown_MomRunsToYouMovement2:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	face_left
	step_end

NewBarkTown_MomRunsHomeMovement1:
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

NewBarkTown_MomRunsHomeMovement2:
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

NewBarkTown_Text_MomWaitUp:
	.string "{PLAYER}!\n"
	.string "Wait up!$"

NewBarkTown_Text_MomBroughtRunningShoes:
	.string "Phew… I was afraid I'd\n"
	.string "missed you!\p"
	.string "You can't head out on PROF. ELM's\n"
	.string "errand in those old shoes.\p"
	.string "Here, put these on. I bought them\n"
	.string "for your big day!$"

NewBarkTown_Text_PutOnRunningShoes:
	.string "{PLAYER} put on the\n"
	.string "RUNNING SHOES!$"

NewBarkTown_Text_MomExplainsRunningShoes:
	.string "They're RUNNING SHOES!\n"
	.string "Hold the B Button and you'll run.\p"
	.string "If your thumb gets tired, pick\n"
	.string "RUN in the START menu, and you'll\l"
	.string "run without holding anything.\p"
	.string "Now go on, {PLAYER}!\n"
	.string "And don't forget to call home!$"
