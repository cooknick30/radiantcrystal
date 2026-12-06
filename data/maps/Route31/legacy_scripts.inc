@ The engine's own scripts for this map before it was reconverted from
@ pokecrystal. Kept because engine code and shared scripts call them.

Route31_LegacyMapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route31_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route31_LegacyMapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

Route31_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION:
	goto_if_set FLAG_TALKED_TO_MOM_AFTER_MYSTERY_EGG_QUEST, Route31_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION_1
	setvar VAR_ROUTE31_STATE, 0
	return

Route31_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION_1:
	setvar VAR_ROUTE31_STATE, 1
	return

Route31_LegacyMapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_ROUTE31_STATE, 0, Route31_LegacyMapScripts_MAP_SCRIPT_ON_FRAME_TABLE_0
	.2byte 0

Route31_LegacyMapScripts_MAP_SCRIPT_ON_FRAME_TABLE_0:
	lockall
	setflag FLAG_HIDE_MAP_NAME_POPUP
	pokegearcall PhoneScript_CrystalMomWorried, 0
	waitstate
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	setvar VAR_ROUTE31_STATE, 1
	releaseall
	return


Route31_EventScript_Explorer::
	msgbox Route31_EventScript_Explorer_Text_0, MSGBOX_NPC
	return


Route31_EventScript_SleepyMan::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_TM44_REST, Route31_EventScript_SleepyMan_2
	goto_if_set FLAG_GOT_KENYA_FROM_RANDY, Route31_EventScript_SleepyMan_3
	msgbox Route31_EventScript_SleepyMan_Text_7
Route31_EventScript_SleepyMan_1:
	release
	return

Route31_EventScript_SleepyMan_2:
	msgbox Route31_Text_SleepyMan_TMDescription
	goto Route31_EventScript_SleepyMan_1

Route31_EventScript_SleepyMan_3:
	msgbox Route31_EventScript_SleepyMan_Text_0
	special ChoosePartyMon
	waitstate
	lock
	faceplayer
	compare VAR_0x8004, 0xFF
	goto_if_ne Route31_EventScript_SleepyMan_7
	msgbox Route31_EventScript_SleepyMan_Text_6
	goto Route31_EventScript_SleepyMan_1

Route31_EventScript_SleepyMan_7:
	setvar VAR_0x8005, INGAME_TRADE_GIFT_SPEAROW
	special CheckForGiftMonAndTakeMail
	switch VAR_RESULT
	case GIFTMON_NO_MAIL, Route31_EventScript_SleepyMan_11
	case GIFTMON_LAST_MON, Route31_EventScript_SleepyMan_12
	case GIFTMON_WRONG_MAIL, Route31_EventScript_SleepyMan_13
	textcolor MSG_COLOR_SYS
	playfanfare MUS_OBTAIN_ITEM
	msgbox Route31_EventScript_SleepyMan_Text_4
	setflag FLAG_GAVE_KENYA_TO_RANDYS_FRIEND
	waitmessage
	waitfanfare
	textcolor MSG_COLOR_PREV
	msgbox Route31_EventScript_SleepyMan_Text_5
	call Route31_EventScript_SleepyMan_TryGiveTM
	goto Route31_EventScript_SleepyMan_1

Route31_EventScript_SleepyMan_11:
	msgbox Route31_EventScript_SleepyMan_Text_1
	goto Route31_EventScript_SleepyMan_1

Route31_EventScript_SleepyMan_12:
	msgbox Route31_EventScript_SleepyMan_Text_2
	goto Route31_EventScript_SleepyMan_1

Route31_EventScript_SleepyMan_13:
	msgbox Route31_EventScript_SleepyMan_Text_3
	goto Route31_EventScript_SleepyMan_1


Route31_EventScript_SleepyMan_TryGiveTM::
	giveitem ITEM_TM50_NIGHTMARE
	compare VAR_RESULT, 0
	goto_if_eq Route31_EventScript_SleepyMan_TryGiveTM_2
Route31_EventScript_SleepyMan_TryGiveTM_1:
	setflag FLAG_RECEIVED_TM44_REST
	msgbox Route31_Text_SleepyMan_TMDescription
	return

Route31_EventScript_SleepyMan_TryGiveTM_2:
	goto Common_EventScript_ShowBagIsFull
	goto Route31_EventScript_SleepyMan_TryGiveTM_1


Route31_EventScript_Youngster::
	msgbox Route31_EventScript_Youngster_Text_0, MSGBOX_NPC
	return


Route31_EventScript_Trainer_Wade::
	trainerbattle_single TRAINER_WADE_1, Trainer_Text_Wade_See, Trainer_Text_Wade_Beat
	setvar VAR_0x8008, 1
	call CrystalPhoneNpcScript
	release
	return


Route31_EventScript_Directions::
	msgbox Route31_EventScript_Directions_Text_0, MSGBOX_SIGN
	return


Route31_EventScript_DarkCave::
	msgbox Route31_EventScript_DarkCave_Text_0, MSGBOX_SIGN
	return


Route31_EventScript_Explorer_Text_0:
	.string "DARK CAVE…\p"
	.string "If POKéMON could light it up, I'd\n"
	.string "explore it.$"

Route31_EventScript_SleepyMan_Text_0:
	.string "…Zzzz…\n"
	.string "Huh?\p"
	.string "What's that?\n"
	.string "You have MAIL for me?$"

Route31_EventScript_SleepyMan_Text_1:
	.string "Why is this POKéMON so special?\n"
	.string "It doesn't have any MAIL.$"

Route31_EventScript_SleepyMan_Text_2:
	.string "If I take that POKéMON from you,\n"
	.string "what are you going to use in battle?$"

Route31_EventScript_SleepyMan_Text_3:
	.string "This MAIL isn't for me.$"

Route31_EventScript_SleepyMan_Text_4:
	.string "{PLAYER} handed over the POKéMON\n"
	.string "holding the MAIL.$"

Route31_EventScript_SleepyMan_Text_5:
	.string "Let's see…\p"
	.string "…DARK CAVE leads\n"
	.string "to another road…\p"
	.string "That's good to know.\p"
	.string "Thanks for bringing this to me.\p"
	.string "My friend's a good guy, and you're\n"
	.string "swell too!\p"
	.string "I'd like to do something good in\n"
	.string "return too!\p"
	.string "I know! I want you to have this!$"

Route31_EventScript_SleepyMan_Text_6:
	.string "What?\n"
	.string "You don't want anything?$"

Route31_EventScript_SleepyMan_Text_7:
	.string "… Hnuurg… Huh?\p"
	.string "I walked too far today looking\n"
	.string "for POKéMON.\p"
	.string "My feet hurt and I'm sleepy…\p"
	.string "If I were a wild POKéMON, I'd be\n"
	.string "easy to catch…\p"
	.string "…Zzzz…$"

Route31_EventScript_Youngster_Text_0:
	.string "I found a good POKéMON in\n"
	.string "DARK CAVE.\p"
	.string "I'm going to raise it to take on\n"
	.string "FALKNER, the leader of VIOLET\l"
	.string "CITY's GYM.$"

Route31_EventScript_Directions_Text_0:
	.string "ROUTE 31\n"
	.string "VIOLET CITY - CHERRYGROVE CITY$"

Route31_EventScript_DarkCave_Text_0:
	.string "DARK CAVE$"

Route31_Text_SleepyMan_TMDescription::
	.string "TM50 is NIGHTMARE.\p"
	.string "It's a wicked move that steadily\n"
	.string "cuts the HP of a sleeping enemy.\p"
	.string "Ooooh…\n"
	.string "That's scary…\p"
	.string "I don't want to have bad dreams.$"
