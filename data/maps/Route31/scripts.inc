Route31_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route31CheckMomCallCallback_Callback
	.byte 0


Route31YoungsterScript::
	msgbox Route31_Text_Route31YoungsterText, MSGBOX_NPC
	return


Route31CooltrainerMScript::
	msgbox Route31_Text_Route31CooltrainerMText, MSGBOX_NPC
	return


Route31FruitTree::
	setvar VAR_0x8004, 7
	goto Crystal_EventScript_FruitTree
	return


Route31Potion::
	finditem ITEM_POTION
	return


Route31PokeBall::
	finditem ITEM_POKE_BALL
	return


Route31Sign::
	msgbox Route31_Text_Route31SignText, MSGBOX_SIGN
	return


DarkCaveSign::
	msgbox Route31_Text_DarkCaveSignText, MSGBOX_SIGN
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
	call Crystal_EventScript_CheckPokeMail
	compare VAR_RESULT, 0
	goto_if_eq Route31MailRecipientScript_WrongMail
	compare VAR_RESULT, 2
	goto_if_eq Route31MailRecipientScript_Refused
	compare VAR_RESULT, 3
	goto_if_eq Route31MailRecipientScript_NoMail
	compare VAR_RESULT, 4
	goto_if_eq Route31MailRecipientScript_LastMon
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



Route31MailRecipientScript_NoRoomForItems::
	closemessage
	releaseall
	end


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







Route31_TrainerBugCatcherWade1::
	trainerbattle_single TRAINER_WADE_1, Route31_BugCatcherWade1SeenText, Route31_BugCatcherWade1BeatenText
	goto Route31_TrainerBugCatcherWade1_Script



Route31_TrainerBugCatcherWade1_Script::
	setvar VAR_0x8008, 1
	call CrystalPhoneNpcScript
	releaseall
	end
