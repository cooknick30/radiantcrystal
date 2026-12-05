NewBarkTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, NewBarkTownFlypointCallback_Callback
	.byte 0


NewBarkTownFisherScript::
	msgbox NewBarkTownFisherScript_Text_0, MSGBOX_NPC
	return


NewBarkTownSign::
	msgbox NewBarkTownSign_Text_0, MSGBOX_SIGN
	return


NewBarkTownPlayersHouseSign::
	msgbox NewBarkTownPlayersHouseSign_Text_0, MSGBOX_SIGN
	return


NewBarkTownElmsLabSign::
	msgbox NewBarkTownElmsLabSign_Text_0, MSGBOX_SIGN
	return


NewBarkTownElmsHouseSign::
	msgbox NewBarkTownElmsHouseSign_Text_0, MSGBOX_SIGN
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

NewBarkTown_Text_GearIsImpressive:
	.string "Wow, your POKéGEAR\n"
	.string "is impressive!\p"
	.string "Did your mom get\n"
	.string "it for you?$"

NewBarkTown_Text_CallMomOnGear:
	.string "Call your mom on\n"
	.string "your POKéGEAR to\p"
	.string "let her know how\n"
	.string "you're doing.$"

NewBarkTown_Text_TellMomIfLeaving:
	.string "Hi, {PLAYER}!\n"
	.string "Leaving again?\p"
	.string "You should tell\n"
	.string "your mom if you\l"
	.string "are leaving.$"

NewBarkTown_Text_YourMonIsAdorable:
	.string "Oh! Your POKéMON\n"
	.string "is adorable!\l"
	.string "I wish I had one!$"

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

NewBarkTownRivalText1:
	.string "……\p"
	.string "So this is the\n"
	.string "famous ELM POKéMON\l"
	.string "LAB…$"

NewBarkTownRivalText2:
	.string "…What are you\n"
	.string "staring at?$"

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

NewBarkTown_Text_WaitPlayer:
	.string "Wait, {PLAYER}!$"

NewBarkTown_TeacherRunsToYouMovement1:
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

NewBarkTown_Text_WhatDoYouThinkYoureDoing:
	.string "What do you think\n"
	.string "you're doing?$"

NewBarkTown_TeacherBringsYouBackMovement1:
	walk_right
	walk_right
	walk_right
	walk_right
	face_left
	step_end

NewBarkTown_Text_ItsDangerousToGoAlone:
	.string "It's dangerous to\n"
	.string "go out without a\l"
	.string "POKéMON!\p"
	.string "Wild POKéMON\n"
	.string "jump out of the\p"
	.string "grass on the way\n"
	.string "to the next town.$"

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

NewBarkTownFisherScript_Text_0:
	.string "Yo, {PLAYER}!\p"
	.string "I hear PROF.ELM\n"
	.string "discovered some\l"
	.string "new POKéMON.$"

NewBarkTownSign_Text_0:
	.string "NEW BARK TOWN\p"
	.string "The Town Where the\n"
	.string "Winds of a New\l"
	.string "Beginning Blow$"

NewBarkTownPlayersHouseSign_Text_0:
	.string "{PLAYER}'s House$"

NewBarkTownElmsLabSign_Text_0:
	.string "ELM POKéMON LAB$"

NewBarkTownElmsHouseSign_Text_0:
	.string "ELM'S HOUSE$"
