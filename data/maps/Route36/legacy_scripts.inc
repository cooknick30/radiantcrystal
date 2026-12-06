@ The engine's own scripts for this map before it was reconverted from
@ pokecrystal. Kept because engine code and shared scripts call them.

Route36_LegacyMapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route36_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION
	map_script MAP_SCRIPT_ON_RESUME, Route36_LegacyMapScripts_MAP_SCRIPT_ON_RESUME
	.byte 0

Route36_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION:
	gettime
	compare VAR_0x8003, DAY_THURSDAY
	goto_if_eq Route36_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION_1
	setflag FLAG_HIDE_ROUTE_36_ARTHUR
	return

Route36_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION_1:
	clearflag FLAG_HIDE_ROUTE_36_ARTHUR
	return

Route36_LegacyMapScripts_MAP_SCRIPT_ON_RESUME:
	goto_if_set FLAG_SYS_CTRL_OBJ_DELETE, Route36_LegacyMapScripts_MAP_SCRIPT_ON_RESUME_1
	return

Route36_LegacyMapScripts_MAP_SCRIPT_ON_RESUME_1:
	specialvar VAR_RESULT, GetBattleOutcome
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq Route36_LegacyMapScripts_MAP_SCRIPT_ON_RESUME_3
	return

Route36_LegacyMapScripts_MAP_SCRIPT_ON_RESUME_3:
	removeobject VAR_LAST_TALKED
	return


Route36_EventScript_Arthur::
	lock
	faceplayer
	goto_if_unset FLAG_RECEIVED_HARD_STONE_FROM_ARTHUR, Route36_EventScript_Arthur_2
	msgbox Route36_EventScript_Arthur_Text_4
Route36_EventScript_Arthur_1:
	release
	return

Route36_EventScript_Arthur_2:
	gettime
	compare VAR_0x8003, DAY_THURSDAY
	goto_if_eq Route36_EventScript_Arthur_5
	msgbox Route36_EventScript_Arthur_Text_3
	goto Route36_EventScript_Arthur_1

Route36_EventScript_Arthur_5:
	goto_if_unset FLAG_MET_ARTHUR_OF_THURSDAY, Route36_EventScript_Arthur_9
	msgbox Route36_EventScript_Arthur_Text_1
Route36_EventScript_Arthur_8:
	giveitem ITEM_HARD_STONE
	compare VAR_RESULT, 0
	goto_if_eq Route36_EventScript_Arthur_13
Route36_EventScript_Arthur_12:
	setflag FLAG_RECEIVED_HARD_STONE_FROM_ARTHUR
	msgbox Route36_EventScript_Arthur_Text_2
	goto Route36_EventScript_Arthur_1

Route36_EventScript_Arthur_9:
	msgbox Route36_EventScript_Arthur_Text_0
	setflag FLAG_MET_ARTHUR_OF_THURSDAY
	goto Route36_EventScript_Arthur_8

Route36_EventScript_Arthur_13:
	goto Common_EventScript_ShowBagIsFull
	goto Route36_EventScript_Arthur_12


Route36_EventScript_BlockedGirl::
	lock
	faceplayer
	goto_if_unset FLAG_DEFEATED_SUDOWOODO, Route36_EventScript_BlockedGirl_2
	msgbox Route36_EventScript_BlockedGirl_Text_1
Route36_EventScript_BlockedGirl_1:
	release
	return

Route36_EventScript_BlockedGirl_2:
	msgbox Route36_EventScript_BlockedGirl_Text_0
	goto Route36_EventScript_BlockedGirl_1


Route36_EventScript_RockSmashGuy::
	lock
	faceplayer
	goto_if_unset FLAG_RECEIVED_TM08_ROCK_SMASH, Route36_EventScript_RockSmashGuy_2
	msgbox Route36_Text_RockSmashGuy_PostHM
Route36_EventScript_RockSmashGuy_1:
	release
	return

Route36_EventScript_RockSmashGuy_2:
	goto_if_unset FLAG_DEFEATED_SUDOWOODO, Route36_EventScript_RockSmashGuy_5
	msgbox Route36_EventScript_RockSmashGuy_Text_1
	giveitem ITEM_TM08_ROCK_SMASH
	compare VAR_RESULT, 0
	goto_if_eq Route36_EventScript_RockSmashGuy_9
Route36_EventScript_RockSmashGuy_8:
	setflag FLAG_RECEIVED_TM08_ROCK_SMASH
	msgbox Route36_Text_RockSmashGuy_PostHM
	goto Route36_EventScript_RockSmashGuy_1

Route36_EventScript_RockSmashGuy_5:
	msgbox Route36_EventScript_RockSmashGuy_Text_0
	release
	end

Route36_EventScript_RockSmashGuy_9:
	goto Common_EventScript_ShowBagIsFull
	goto Route36_EventScript_RockSmashGuy_8


Route36_EventScript_Sudowoodo::
	lock
	checkitem ITEM_SQUIRTBOTTLE, 1
	compare VAR_RESULT, TRUE
	goto_if_eq Route36_EventScript_Sudowoodo_2
	waitse
	playse SE_SUDOWOODO_SHAKE
	applymovement 3, Route36_Movement_Sudowoodo
	waitmovement 0
Route36_EventScript_Sudowoodo_1:
	release
	return

Route36_EventScript_Sudowoodo_2:
	msgbox Route36_EventScript_Sudowoodo_Text_0, MSGBOX_YESNO
	compare VAR_RESULT, YES
	goto_if_eq Route36_EventScript_Sudowoodo_5
	goto Route36_EventScript_Sudowoodo_1

Route36_EventScript_Sudowoodo_5:
	goto Route36_EventScript_UseSquirtbottleOnSudowoodo
	goto Route36_EventScript_Sudowoodo_1


Route36_EventScript_UseSquirtbottleOnSudowoodo::
	lock
	msgbox Route36_EventScript_UseSquirtbottleOnSudowoodo_Text_0
	closemessage
	waitse
	playse SE_SUDOWOODO_SHAKE
	applymovement 3, Route36_Movement_Sudowoodo
	waitmovement 0
	msgbox Route36_EventScript_UseSquirtbottleOnSudowoodo_Text_1
	closemessage
	waitse
	playmoncry SPECIES_SUDOWOODO, 2
	delay 40
	waitmoncry
	setvar VAR_LAST_TALKED, 3
	setwildbattle SPECIES_SUDOWOODO, 20, ITEM_NONE
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	switch VAR_RESULT
	case B_OUTCOME_WON, Route36_EventScript_UseSquirtbottleOnSudowoodo_3
	case B_OUTCOME_RAN, Route36_EventScript_UseSquirtbottleOnSudowoodo_3
	case B_OUTCOME_PLAYER_TELEPORTED, Route36_EventScript_UseSquirtbottleOnSudowoodo_3
	case B_OUTCOME_CAUGHT, Route36_EventScript_UseSquirtbottleOnSudowoodo_4
Route36_EventScript_UseSquirtbottleOnSudowoodo_1:
	release
	return

Route36_EventScript_UseSquirtbottleOnSudowoodo_3:
	call Common_EventScript_RemoveStaticPokemon
	call Route36_EventScript_RecordSudowoodoResolution
	goto Route36_EventScript_UseSquirtbottleOnSudowoodo_1

Route36_EventScript_UseSquirtbottleOnSudowoodo_4:
	call Route36_EventScript_RecordSudowoodoResolution
	goto Route36_EventScript_UseSquirtbottleOnSudowoodo_1


Route36_EventScript_RecordSudowoodoResolution::
	setflag FLAG_HIDE_ROUTE_36_SUDOWOODO
	setflag FLAG_DEFEATED_SUDOWOODO
	return


Route36_Movement_Sudowoodo:
	face_right
	delay_8
	face_down
	delay_8
	face_left
	delay_8
	face_down
	delay_8
	face_right
	delay_8
	face_down
	delay_8
	face_left
	delay_8
	face_down
	step_end

Route36_EventScript_DirectionsSign::
	msgbox Route36_EventScript_DirectionsSign_Text_0, MSGBOX_SIGN
	return


Route36_EventScript_RuinsOfAlphSign::
	msgbox Route36_EventScript_RuinsOfAlphSign_Text_0, MSGBOX_SIGN
	return


Route36_EventScript_TrainerTipsStatsSign::
	msgbox Route36_EventScript_TrainerTipsStatsSign_Text_0, MSGBOX_SIGN
	return


Route36_EventScript_Mark::
	trainerbattle_single TRAINER_MARK, Route36_Text_MarkIntro, Route36_Text_MarkDefeated
	msgbox Route36_Text_MarkPostBattle, MSGBOX_AUTOCLOSE
	return


Route36_EventScript_Alan::
	trainerbattle_single TRAINER_ALAN, Route36_Text_AlanIntro, Route36_Text_AlanDefeated
	msgbox Route36_Text_AlanPostBattle, MSGBOX_AUTOCLOSE
	return


Route36_EventScript_Floria::
	lock
	faceplayer
	goto_if_set FLAG_TALKED_TO_FLORIA_FLOWER_SHOP, Route36_EventScript_Floria_2
	msgbox Route36_EventScript_Floria_Text_1
	closemessage
	switch VAR_FACING
	case DIR_EAST, Route36_EventScript_Floria_7
	case DIR_WEST, Route36_EventScript_Floria_8
	applymovement OBJ_EVENT_ID_PLAYER, Route36_Movement_PlayerWatchFloriaFromBelow
	applymovement 7, Route36_Movement_FloriaLeaveFromBelow
Route36_EventScript_Floria_5:
	waitmovement 0
	clearflag FLAG_FLORIA_WENT_TO_ROUTE_36
	setflag FLAG_MET_FLORIA_ROUTE_36
	removeobject 7
Route36_EventScript_Floria_1:
	release
	return

Route36_EventScript_Floria_2:
	msgbox Route36_EventScript_Floria_Text_0
	goto Route36_EventScript_Floria_1

Route36_EventScript_Floria_7:
	applymovement OBJ_EVENT_ID_PLAYER, Route36_Movement_PlayerWatchFloriaLeftRight
	applymovement 7, Route36_Movement_FloriaLeaveFromLeft
	goto Route36_EventScript_Floria_5

Route36_EventScript_Floria_8:
	applymovement OBJ_EVENT_ID_PLAYER, Route36_Movement_PlayerWatchFloriaLeftRight
	applymovement 7, Route36_Movement_FloriaLeaveFromRight
	goto Route36_EventScript_Floria_5


Route36_Movement_PlayerWatchFloriaLeftRight:
	walk_in_place_fastest_down
	step_end

Route36_Movement_FloriaLeaveFromLeft:
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

Route36_Movement_FloriaLeaveFromRight:
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

Route36_Movement_PlayerWatchFloriaFromBelow:
	walk_in_place_fastest_left
	delay_16
	delay_16
	walk_in_place_fastest_down
	step_end

Route36_Movement_FloriaLeaveFromBelow:
	walk_left
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

Route36_EventScript_Arthur_Text_0:
	.string "ARTHUR: Who are you?\n"
	.string "I'm ARTHUR of THURSDAY.\p"
	.string "Here.\n"
	.string "You can have this.$"

Route36_EventScript_Arthur_Text_1:
	.string "ARTHUR: Here.\n"
	.string "You can have this.$"

Route36_EventScript_Arthur_Text_2:
	.string "ARTHUR: A POKéMON that uses ROCK-\n"
	.string "type moves should hold onto that.\p"
	.string "It pumps up ROCK-type attacks.$"

Route36_EventScript_Arthur_Text_3:
	.string "ARTHUR: Today's not THURSDAY.\n"
	.string "How disappointing.$"

Route36_EventScript_Arthur_Text_4:
	.string "ARTHUR: I'm ARTHUR of THURSDAY.\n"
	.string "I'm the second son out of\l"
	.string "seven children.$"

Route36_EventScript_BlockedGirl_Text_0:
	.string "An odd tree is blocking the way\n"
	.string "to GOLDENROD CITY.\p"
	.string "I wanted to go see the huge\n"
	.string "POKéMON CENTER they just opened…$"

Route36_EventScript_BlockedGirl_Text_1:
	.string "That odd tree disappeared without\n"
	.string "a trace.\p"
	.string "Oh!\n"
	.string "That tree was really a POKéMON?$"

Route36_EventScript_RockSmashGuy_Text_0:
	.string "Wa-hey!\p"
	.string "I was going to snap that tree with\n"
	.string "my straight-arm punch.\p"
	.string "But I couldn't!\n"
	.string "I'm a failure!$"

Route36_EventScript_RockSmashGuy_Text_1:
	.string "Did you clear that wretched tree?\n"
	.string "I'm impressed!\l"
	.string "I want you to have this.$"

Route36_EventScript_Sudowoodo_Text_0:
	.string "It's a weird tree.\n"
	.string "Use the SQUIRTBOTTLE?$"

Route36_EventScript_UseSquirtbottleOnSudowoodo_Text_0:
	.string "{PLAYER} used the SQUIRTBOTTLE.$"

Route36_EventScript_UseSquirtbottleOnSudowoodo_Text_1:
	.string "The weird tree doesn't like the\n"
	.string "SQUIRTBOTTLE!\p"
	.string "The weird tree attacked!$"

Route36_EventScript_DirectionsSign_Text_0:
	.string "ROUTE 36$"

Route36_EventScript_RuinsOfAlphSign_Text_0:
	.string "RUINS OF ALPH\n"
	.string "NORTH ENTRANCE$"

Route36_EventScript_TrainerTipsStatsSign_Text_0:
	.string "TRAINER TIPS\p"
	.string "POKéMON stats vary--even within\n"
	.string "the same species.\p"
	.string "Their stats may appear to be similar\n"
	.string "at first.\p"
	.string "However, differences will become\n"
	.string "pronounced as the POKéMON grow.$"

Route36_EventScript_Floria_Text_0:
	.string "When I told my sis about the jiggly\n"
	.string "tree, she said it's dangerous.\p"
	.string "If I beat WHITNEY, I wonder if\n"
	.string "she'll lend me her water bottle…$"

Route36_EventScript_Floria_Text_1:
	.string "I'm the FLOWER SHOP's FLORIA!\n"
	.string "Listen, listen!\p"
	.string "When I sprinkled water on that\n"
	.string "wiggly tree, it jumped right up!\l"
	.string "It just has to be a POKéMON.\p"
	.string "I bet it would be shocked out of\n"
	.string "its disguise if you soaked it!\p"
	.string "I know! I'll tell my sis and borrow\n"
	.string "her water bottle!$"

Route36_Text_RockSmashGuy_PostHM::
	.string "That TM happens to be ROCK SMASH.\n"
	.string "You can shatter rocks with just a\l"
	.string "single well-aimed smack.\p"
	.string "If any rocks are in your way, just\n"
	.string "smash 'em up!$"
