Route30_MapScripts::
	.byte 0


Route30CooltrainerFScript::
	msgbox Route30_Text_Route30CooltrainerFText, MSGBOX_NPC
	return


Route30Antidote::
	finditem ITEM_ANTIDOTE
	return


Route30Sign::
	msgbox Route30_Text_Route30SignText, MSGBOX_SIGN
	return


MrPokemonsHouseDirectionsSign::
	msgbox Route30_Text_MrPokemonsHouseDirectionsSignText, MSGBOX_SIGN
	return


MrPokemonsHouseSign::
	msgbox Route30_Text_MrPokemonsHouseSignText, MSGBOX_SIGN
	return


Route30TrainerTips::
	msgbox Route30_Text_Route30TrainerTipsText, MSGBOX_SIGN
	return


Route30_YoungsterJoey_ImportantBattleScript::
	lock
	waitse
	@ TODO: playmusic MUSIC_JOHTO_TRAINER_BATTLE
	message Route30_Text_UseTackle
	waitmessage
	delay 60
	closemessage
	playse SE_SELECT
	applymovement 7, Route30_JoeysRattataAttacksMovement
	waitmovement 0
	faceplayer
	message Route30_Text_ThisIsABigBattle
	waitmessage
	waitbuttonpress
	turnobject 1, DIR_NORTH
	closemessage
	playse SE_SELECT
	applymovement 6, Route30_MikeysRattataAttacksMovement
	waitmovement 0
	fadedefaultbgm
	releaseall
	end


Route30_JoeysRattataAttacksMovement:
	lock_facing_direction
	walk_fast_up
	walk_fast_down
	step_end


Route30_MikeysRattataAttacksMovement:
	lock_facing_direction
	walk_fast_down
	walk_fast_up
	step_end

Route30_TrainerYoungsterJoey::
	trainerbattle_single TRAINER_JOEY_1, Route30_YoungsterJoey1SeenText, Route30_YoungsterJoey1BeatenText
	goto Route30_TrainerYoungsterJoey_Script



Route30_TrainerYoungsterJoey_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_YOUNGSTER_JOEY
	goto_if_set FLAG_ENGINE_JOEY_READY_FOR_REMATCH, Route30_TrainerYoungsterJoey_Rematch
	@ TODO: checkcellnum PHONE_YOUNGSTER_JOEY
	goto_if_set FLAG_ENGINE_JOEY_READY_FOR_REMATCH, Route30_TrainerYoungsterJoey_NumberAccepted
	goto_if_set FLAG_JOEY_ASKED_FOR_PHONE_NUMBER, Route30_TrainerYoungsterJoey_AskAgain
	message Route30_YoungsterJoey1AfterText
	waitmessage
	waitbuttonpress
	setflag FLAG_JOEY_ASKED_FOR_PHONE_NUMBER
	call Route30_TrainerYoungsterJoey_AskNumber1_Call
	goto Route30_TrainerYoungsterJoey_RequestNumber

Route30_TrainerYoungsterJoey_Rematch::
	call Route30_TrainerYoungsterJoey_RematchStd_Call
	@ TODO: readmem wJoeyFightCount
	compare VAR_RESULT, 4
	goto_if_eq Route30_TrainerYoungsterJoey_Fight4
	compare VAR_RESULT, 3
	goto_if_eq Route30_TrainerYoungsterJoey_Fight3
	compare VAR_RESULT, 2
	goto_if_eq Route30_TrainerYoungsterJoey_Fight2
	compare VAR_RESULT, 1
	goto_if_eq Route30_TrainerYoungsterJoey_Fight1
	compare VAR_RESULT, 0
	goto_if_eq Route30_TrainerYoungsterJoey_LoadFight0
	goto Route30_TrainerYoungsterJoey_Fight4

Route30_TrainerYoungsterJoey_NumberAccepted::
	goto Crystal_Std_NumberAcceptedMScript

Route30_TrainerYoungsterJoey_AskAgain::
	call Route30_TrainerYoungsterJoey_AskNumber2_Call
	goto Route30_TrainerYoungsterJoey_RequestNumber


Route30_TrainerYoungsterJoey_AskNumber1_Call::
	goto Crystal_Std_AskNumber1MScript_Call

Route30_TrainerName_JOEY1:
	.string "JOEY$"

Route30_TrainerYoungsterJoey_RequestNumber::
	@ TODO: askforphonenumber PHONE_YOUNGSTER_JOEY
	compare VAR_RESULT, 1
	goto_if_eq Route30_TrainerYoungsterJoey_PhoneFull
	compare VAR_RESULT, 2
	goto_if_eq Route30_TrainerYoungsterJoey_NumberDeclined
	bufferstring 0, Route30_TrainerName_JOEY1
	call Route30_TrainerYoungsterJoey_RegisteredNumber_Call
	goto Route30_TrainerYoungsterJoey_NumberAccepted

Route30_TrainerYoungsterJoey_RematchStd_Call::
	goto Crystal_Std_RematchMScript_Call

Route30_TrainerYoungsterJoey_Fight4::
	goto_if_set FLAG_BEAT_ELITE_FOUR, Route30_TrainerYoungsterJoey_LoadFight4
	goto Route30_TrainerYoungsterJoey_Fight3

Route30_TrainerYoungsterJoey_Fight3::
	goto_if_set FLAG_CLEARED_RADIO_TOWER, Route30_TrainerYoungsterJoey_LoadFight3
	goto Route30_TrainerYoungsterJoey_Fight2

Route30_TrainerYoungsterJoey_Fight2::
	goto_if_set FLAG_ENGINE_FLYPOINT_OLIVINE, Route30_TrainerYoungsterJoey_LoadFight2
	goto Route30_TrainerYoungsterJoey_Fight1

Route30_TrainerYoungsterJoey_Fight1::
	goto_if_set FLAG_VISITED_GOLDENROD_CITY, Route30_TrainerYoungsterJoey_LoadFight1
	goto Route30_TrainerYoungsterJoey_LoadFight0

Route30_TrainerYoungsterJoey_LoadFight0::
	trainerbattle_no_intro TRAINER_JOEY_1, Crystal_Text_Empty
	@ TODO: loadmem wJoeyFightCount, 1
	clearflag FLAG_ENGINE_JOEY_READY_FOR_REMATCH
	releaseall
	end

Route30_TrainerYoungsterJoey_AskNumber2_Call::
	goto Crystal_Std_AskNumber2MScript_Call

Route30_TrainerYoungsterJoey_PhoneFull::
	goto Crystal_Std_PhoneFullMScript

Route30_TrainerYoungsterJoey_NumberDeclined::
	goto Crystal_Std_NumberDeclinedMScript

Route30_TrainerYoungsterJoey_RegisteredNumber_Call::
	goto Crystal_Std_RegisteredNumberMScript_Call

Route30_TrainerYoungsterJoey_LoadFight4::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_JOEY_4, Crystal_Text_Empty
	clearflag FLAG_ENGINE_JOEY_READY_FOR_REMATCH
	goto_if_set FLAG_JOEY_HP_UP, Route30_TrainerYoungsterJoey_GiveHPUp
	goto_if_set FLAG_GOT_HP_UP_FROM_JOEY, Route30_TrainerYoungsterJoey_done
	call Route30_TrainerYoungsterJoey_RematchGift_Call
	giveitem ITEM_HP_UP, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route30_TrainerYoungsterJoey_PackFull
	setflag FLAG_GOT_HP_UP_FROM_JOEY
	goto Route30_TrainerYoungsterJoey_NumberAccepted

Route30_TrainerYoungsterJoey_LoadFight3::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_JOEY_3, Crystal_Text_Empty
	@ TODO: loadmem wJoeyFightCount, 4
	clearflag FLAG_ENGINE_JOEY_READY_FOR_REMATCH
	releaseall
	end

Route30_TrainerYoungsterJoey_LoadFight2::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_JOEY_2, Crystal_Text_Empty
	@ TODO: loadmem wJoeyFightCount, 3
	clearflag FLAG_ENGINE_JOEY_READY_FOR_REMATCH
	releaseall
	end

Route30_TrainerYoungsterJoey_LoadFight1::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_JOEY_1, Crystal_Text_Empty
	@ TODO: loadmem wJoeyFightCount, 2
	clearflag FLAG_ENGINE_JOEY_READY_FOR_REMATCH
	releaseall
	end

Route30_TrainerYoungsterJoey_GiveHPUp::
	message Route30_YoungsterJoeyText_GiveHPUpAfterBattle
	waitmessage
	waitbuttonpress
	giveitem ITEM_HP_UP, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route30_TrainerYoungsterJoey_PackFull
	clearflag FLAG_JOEY_HP_UP
	setflag FLAG_GOT_HP_UP_FROM_JOEY
	goto Route30_TrainerYoungsterJoey_NumberAccepted

Route30_TrainerYoungsterJoey_done::
	releaseall
	end

Route30_TrainerYoungsterJoey_RematchGift_Call::
	goto Crystal_Std_RematchGiftMScript_Call

Route30_TrainerYoungsterJoey_PackFull::
	setflag FLAG_JOEY_HP_UP
	goto Crystal_Std_PackFullMScript


Route30_TrainerYoungsterMikey::
	trainerbattle_single TRAINER_MIKEY, Route30_YoungsterMikeySeenText, Route30_YoungsterMikeyBeatenText
	goto Route30_TrainerYoungsterMikey_Script



Route30_TrainerYoungsterMikey_Script::
	message Route30_YoungsterMikeyAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route30_TrainerBugCatcherDon::
	trainerbattle_single TRAINER_DON, Route30_BugCatcherDonSeenText, Route30_BugCatcherDonBeatenText
	goto Route30_TrainerBugCatcherDon_Script



Route30_TrainerBugCatcherDon_Script::
	message Route30_BugCatcherDonAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route30YoungsterScript::
	lock
	faceplayer
	goto_if_set FLAG_GAVE_MYSTERY_EGG_TO_ELM, Route30YoungsterScript_CompletedEggQuest
	message Route30YoungsterText_DirectionsToMrPokemonsHouse
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route30YoungsterScript_CompletedEggQuest::
	message Route30YoungsterText_EveryoneIsBattling
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



Route30_ObjectEvent::
	lock
	faceplayer
	message Route30_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
