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
	@ TODO: follow PLAYER, NEWBARKTOWN_RIVAL (no follow in this engine yet)
	applymovement OBJ_EVENT_ID_PLAYER, NewBarkTown_RivalPushesYouAwayMovement
	waitmovement 0
	@ TODO: stopfollow (no follow in this engine yet)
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
	@ TODO: follow NEWBARKTOWN_TEACHER, PLAYER (no follow in this engine yet)
	applymovement 1, NewBarkTown_TeacherBringsYouBackMovement1
	waitmovement 0
	@ TODO: stopfollow (no follow in this engine yet)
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
	@ TODO: follow NEWBARKTOWN_TEACHER, PLAYER (no follow in this engine yet)
	applymovement 1, NewBarkTown_TeacherBringsYouBackMovement2
	waitmovement 0
	@ TODO: stopfollow (no follow in this engine yet)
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
