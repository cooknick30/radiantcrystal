Route31_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route31CheckMomCallCallback_Callback
	.byte 0


Route31YoungsterScript::
	msgbox Route31YoungsterScript_Text_0, MSGBOX_NPC
	return


Route31CooltrainerMScript::
	msgbox Route31CooltrainerMScript_Text_0, MSGBOX_NPC
	return


Route31Potion::
	finditem ITEM_POTION
	return


Route31PokeBall::
	finditem ITEM_POKE_BALL
	return


Route31Sign::
	msgbox Route31Sign_Text_0, MSGBOX_SIGN
	return


DarkCaveSign::
	msgbox DarkCaveSign_Text_0, MSGBOX_SIGN
	return


Route31CheckMomCallCallback_Callback::
	goto_if_unset FLAG_TALKED_TO_MOM_AFTER_MYSTERY_EGG_QUEST, Route31CheckMomCallCallback_DoMomCall_Callback
	end

Route31CheckMomCallCallback_DoMomCall_Callback::
	@ TODO: specialphonecall SPECIALCALL_WORRIED
	end

Route31MailRecipientScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_TM50_NIGHTMARE, Route31MailRecipientScript_DescribeNightmare
	goto_if_set FLAG_GOT_KENYA, Route31MailRecipientScript_TryGiveKenya
	message Route31_Text_Route31SleepyMan
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route31MailRecipientScript_DescribeNightmare::
	message Route31_Text_Route31DescribeNightmare
	waitmessage
	waitbuttonpress
	goto Route31MailRecipientScript_NoRoomForItems

Route31MailRecipientScript_TryGiveKenya::
	message Route31_Text_Route31SleepyManGotMail
	waitmessage
	waitbuttonpress
	@ TODO: checkpokemail ReceivedSpearowMailText
	goto_if_unset FLAG_GOT_KENYA, Route31MailRecipientScript_WrongMail
	goto_if_unset FLAG_GOT_KENYA, Route31MailRecipientScript_Refused
	goto_if_unset FLAG_GOT_KENYA, Route31MailRecipientScript_NoMail
	goto_if_unset FLAG_GOT_KENYA, Route31MailRecipientScript_LastMon
	message Route31_Text_Route31HandOverMailMon
	waitmessage
	waitbuttonpress
	message Route31_Text_Route31ReadingMail
	waitmessage
	waitbuttonpress
	setflag FLAG_GAVE_KENYA
	giveitem ITEM_TM50_NIGHTMARE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route31MailRecipientScript_NoRoomForItems
	setflag FLAG_GOT_TM50_NIGHTMARE
	goto Route31MailRecipientScript_DescribeNightmare

Route31_Text_Route31SleepyMan:
	.string "… Hnuurg… Huh?\p"
	.string "I walked too far\n"
	.string "today looking for\l"
	.string "POKéMON.\p"
	.string "My feet hurt and\n"
	.string "I'm sleepy…\p"
	.string "If I were a wild\n"
	.string "POKéMON, I'd be\l"
	.string "easy to catch…\p"
	.string "…Zzzz…$"

Route31_Text_Route31DescribeNightmare:
	.string "TM50 is NIGHTMARE.\p"
	.string "It's a wicked move\n"
	.string "that steadily cuts\p"
	.string "the HP of a sleep-\n"
	.string "ing enemy.\p"
	.string "Ooooh…\n"
	.string "That's scary…\p"
	.string "I don't want to\n"
	.string "have bad dreams.$"

Route31MailRecipientScript_NoRoomForItems::
	closemessage
	releaseall
	end

Route31_Text_Route31SleepyManGotMail:
	.string "…Zzzz… Huh?\p"
	.string "What's that? You\n"
	.string "have MAIL for me?$"

Route31MailRecipientScript_WrongMail::
	message Route31_Text_Route31WrongMail
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route31MailRecipientScript_Refused::
	message Route31_Text_Route31DeclinedToHandOverMail
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route31MailRecipientScript_NoMail::
	message Route31_Text_Route31MissingMail
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route31MailRecipientScript_LastMon::
	message Route31_Text_Route31CantTakeLastMon
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route31_Text_Route31HandOverMailMon:
	.string "{PLAYER} handed\n"
	.string "over the POKéMON\l"
	.string "holding the MAIL.$"

Route31_Text_Route31ReadingMail:
	.string "Let's see…\p"
	.string "…DARK CAVE leads\n"
	.string "to another road…\p"
	.string "That's good to\n"
	.string "know.\p"
	.string "Thanks for bring-\n"
	.string "ing this to me.\p"
	.string "My friend's a good\n"
	.string "guy, and you're\l"
	.string "swell too!\p"
	.string "I'd like to do\n"
	.string "something good in\l"
	.string "return too!\p"
	.string "I know! I want you\n"
	.string "to have this!$"

Route31_Text_Route31WrongMail:
	.string "This MAIL isn't\n"
	.string "for me.$"

Route31_Text_Route31DeclinedToHandOverMail:
	.string "What? You don't\n"
	.string "want anything?$"

Route31_Text_Route31MissingMail:
	.string "Why is this POKé-\n"
	.string "MON so special?\p"
	.string "It doesn't have\n"
	.string "any MAIL.$"

Route31_Text_Route31CantTakeLastMon:
	.string "If I take that\n"
	.string "POKéMON from you,\p"
	.string "what are you going\n"
	.string "to use in battle?$"

Route31_TrainerBugCatcherWade1::
	trainerbattle_single TRAINER_WADE_1, Route31_BugCatcherWade1SeenText, Route31_BugCatcherWade1BeatenText
	goto Route31_TrainerBugCatcherWade1_Script

Route31_BugCatcherWade1SeenText:
	.string "I caught a bunch\n"
	.string "of POKéMON. Let me\l"
	.string "battle with you!$"

Route31_BugCatcherWade1BeatenText:
	.string "Awwwww…$"

Route31_TrainerBugCatcherWade1_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_BUG_CATCHER_WADE
	goto_if_set FLAG_ENGINE_WADE_READY_FOR_REMATCH, Route31_TrainerBugCatcherWade1_WadeRematch
	goto_if_set FLAG_ENGINE_WADE_HAS_ITEM, Route31_TrainerBugCatcherWade1_WadeItem
	@ TODO: checkcellnum PHONE_BUG_CATCHER_WADE
	goto_if_set FLAG_ENGINE_WADE_HAS_ITEM, Route31_TrainerBugCatcherWade1_AcceptedNumberSTD
	goto_if_set FLAG_WADE_ASKED_FOR_PHONE_NUMBER, Route31_TrainerBugCatcherWade1_AskAgain
	message Route31_BugCatcherWade1AfterText
	waitmessage
	waitbuttonpress
	setflag FLAG_WADE_ASKED_FOR_PHONE_NUMBER
	call Route31_TrainerBugCatcherWade1_AskPhoneNumberSTD_Call
	goto Route31_TrainerBugCatcherWade1_Continue

Route31_TrainerBugCatcherWade1_WadeRematch::
	call Route31_TrainerBugCatcherWade1_RematchSTD_Call
	@ TODO: readmem wWadeFightCount
	compare VAR_RESULT, 4
	goto_if_eq Route31_TrainerBugCatcherWade1_Fight4
	compare VAR_RESULT, 3
	goto_if_eq Route31_TrainerBugCatcherWade1_Fight3
	compare VAR_RESULT, 2
	goto_if_eq Route31_TrainerBugCatcherWade1_Fight2
	compare VAR_RESULT, 1
	goto_if_eq Route31_TrainerBugCatcherWade1_Fight1
	compare VAR_RESULT, 0
	goto_if_eq Route31_TrainerBugCatcherWade1_LoadFight0
	goto Route31_TrainerBugCatcherWade1_Fight4

Route31_TrainerBugCatcherWade1_WadeItem::
	call Route31_TrainerBugCatcherWade1_ItemSTD_Call
	goto_if_set FLAG_WADE_HAS_BERRY, Route31_TrainerBugCatcherWade1_Berry
	goto_if_set FLAG_WADE_HAS_PSNCUREBERRY, Route31_TrainerBugCatcherWade1_Psncureberry
	goto_if_set FLAG_WADE_HAS_PRZCUREBERRY, Route31_TrainerBugCatcherWade1_Przcureberry
	goto_if_set FLAG_WADE_HAS_BITTER_BERRY, Route31_TrainerBugCatcherWade1_BitterBerry
	goto Route31_TrainerBugCatcherWade1_Berry

Route31_TrainerBugCatcherWade1_AcceptedNumberSTD::
	goto Crystal_Std_NumberAcceptedMScript

Route31_TrainerBugCatcherWade1_AskAgain::
	call Route31_TrainerBugCatcherWade1_AskAgainSTD_Call
	goto Route31_TrainerBugCatcherWade1_Continue

Route31_BugCatcherWade1AfterText:
	.string "You can catch\n"
	.string "POKéMON even if\p"
	.string "you have six with\n"
	.string "you.\p"
	.string "If you catch one,\n"
	.string "it'll go to your\l"
	.string "BOX automatically.$"

Route31_TrainerBugCatcherWade1_AskPhoneNumberSTD_Call::
	goto Crystal_Std_AskNumber1MScript_Call

Route31_TrainerName_WADE1:
	.string "WADE$"

Route31_TrainerBugCatcherWade1_Continue::
	@ TODO: askforphonenumber PHONE_BUG_CATCHER_WADE
	compare VAR_RESULT, 1
	goto_if_eq Route31_TrainerBugCatcherWade1_PhoneFullSTD
	compare VAR_RESULT, 2
	goto_if_eq Route31_TrainerBugCatcherWade1_DeclinedNumberSTD
	bufferstring 0, Route31_TrainerName_WADE1
	call Route31_TrainerBugCatcherWade1_RegisterNumberSTD_Call
	goto Route31_TrainerBugCatcherWade1_AcceptedNumberSTD

Route31_TrainerBugCatcherWade1_RematchSTD_Call::
	goto Crystal_Std_RematchMScript_Call

Route31_TrainerBugCatcherWade1_Fight4::
	goto_if_set FLAG_BEAT_ELITE_FOUR, Route31_TrainerBugCatcherWade1_LoadFight4
	goto Route31_TrainerBugCatcherWade1_Fight3

Route31_TrainerBugCatcherWade1_Fight3::
	goto_if_set FLAG_CLEARED_RADIO_TOWER, Route31_TrainerBugCatcherWade1_LoadFight3
	goto Route31_TrainerBugCatcherWade1_Fight2

Route31_TrainerBugCatcherWade1_Fight2::
	goto_if_set FLAG_ENGINE_FLYPOINT_MAHOGANY, Route31_TrainerBugCatcherWade1_LoadFight2
	goto Route31_TrainerBugCatcherWade1_Fight1

Route31_TrainerBugCatcherWade1_Fight1::
	goto_if_set FLAG_VISITED_GOLDENROD_CITY, Route31_TrainerBugCatcherWade1_LoadFight1
	goto Route31_TrainerBugCatcherWade1_LoadFight0

Route31_TrainerBugCatcherWade1_LoadFight0::
	trainerbattle_no_intro TRAINER_WADE_1, Crystal_Text_Empty
	@ TODO: loadmem wWadeFightCount, 1
	clearflag FLAG_ENGINE_WADE_READY_FOR_REMATCH
	releaseall
	end

Route31_TrainerBugCatcherWade1_ItemSTD_Call::
	goto Crystal_Std_GiftMScript_Call

Route31_TrainerBugCatcherWade1_Berry::
	giveitem ITEM_BERRY, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route31_TrainerBugCatcherWade1_PackFull
	goto Route31_TrainerBugCatcherWade1_Done

Route31_TrainerBugCatcherWade1_Psncureberry::
	giveitem ITEM_PSNCUREBERRY, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route31_TrainerBugCatcherWade1_PackFull
	goto Route31_TrainerBugCatcherWade1_Done

Route31_TrainerBugCatcherWade1_Przcureberry::
	giveitem ITEM_PRZCUREBERRY, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route31_TrainerBugCatcherWade1_PackFull
	goto Route31_TrainerBugCatcherWade1_Done

Route31_TrainerBugCatcherWade1_BitterBerry::
	giveitem ITEM_BITTER_BERRY, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route31_TrainerBugCatcherWade1_PackFull
	goto Route31_TrainerBugCatcherWade1_Done

Route31_TrainerBugCatcherWade1_AskAgainSTD_Call::
	goto Crystal_Std_AskNumber2MScript_Call

Route31_TrainerBugCatcherWade1_PhoneFullSTD::
	goto Crystal_Std_PhoneFullMScript

Route31_TrainerBugCatcherWade1_DeclinedNumberSTD::
	goto Crystal_Std_NumberDeclinedMScript

Route31_TrainerBugCatcherWade1_RegisterNumberSTD_Call::
	goto Crystal_Std_RegisteredNumberMScript_Call

Route31_TrainerBugCatcherWade1_LoadFight4::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_WADE_4, Crystal_Text_Empty
	clearflag FLAG_ENGINE_WADE_READY_FOR_REMATCH
	releaseall
	end

Route31_TrainerBugCatcherWade1_LoadFight3::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_WADE_3, Crystal_Text_Empty
	@ TODO: loadmem wWadeFightCount, 4
	clearflag FLAG_ENGINE_WADE_READY_FOR_REMATCH
	releaseall
	end

Route31_TrainerBugCatcherWade1_LoadFight2::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_WADE_2, Crystal_Text_Empty
	@ TODO: loadmem wWadeFightCount, 3
	clearflag FLAG_ENGINE_WADE_READY_FOR_REMATCH
	releaseall
	end

Route31_TrainerBugCatcherWade1_LoadFight1::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_WADE_1, Crystal_Text_Empty
	@ TODO: loadmem wWadeFightCount, 2
	clearflag FLAG_ENGINE_WADE_READY_FOR_REMATCH
	releaseall
	end

Route31_TrainerBugCatcherWade1_PackFull::
	goto Route31_TrainerBugCatcherWade1_PackFullSTD

Route31_TrainerBugCatcherWade1_Done::
	clearflag FLAG_ENGINE_WADE_HAS_ITEM
	goto Route31_TrainerBugCatcherWade1_AcceptedNumberSTD

Route31_TrainerBugCatcherWade1_PackFullSTD::
	goto Crystal_Std_PackFullMScript

Route31YoungsterScript_Text_0:
	.string "I found a good\n"
	.string "POKéMON in DARK\l"
	.string "CAVE.\p"
	.string "I'm going to raise\n"
	.string "it to take on\l"
	.string "FALKNER.\p"
	.string "He's the leader of\n"
	.string "VIOLET CITY's GYM.$"

Route31CooltrainerMScript_Text_0:
	.string "DARK CAVE…\p"
	.string "If POKéMON could\n"
	.string "light it up, I'd\l"
	.string "explore it.$"

Route31Sign_Text_0:
	.string "ROUTE 31\p"
	.string "VIOLET CITY -\n"
	.string "CHERRYGROVE CITY$"

DarkCaveSign_Text_0:
	.string "DARK CAVE$"
