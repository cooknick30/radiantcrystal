Route35_MapScripts::
	.byte 0


Route35TMRollout::
	finditem ITEM_TM04_ROLLOUT
	return


Route35Sign::
	msgbox Route35_Text_Route35SignText, MSGBOX_SIGN
	return


Route35_TrainerCamperIvan::
	trainerbattle_single TRAINER_IVAN, Route35_CamperIvanSeenText, Route35_CamperIvanBeatenText
	goto Route35_TrainerCamperIvan_Script



Route35_TrainerCamperIvan_Script::
	message Route35_CamperIvanAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route35_TrainerCamperElliot::
	trainerbattle_single TRAINER_ELLIOT, Route35_CamperElliotSeenText, Route35_CamperElliotBeatenText
	goto Route35_TrainerCamperElliot_Script



Route35_TrainerCamperElliot_Script::
	message Route35_CamperElliotAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route35_TrainerPicnickerBrooke::
	trainerbattle_single TRAINER_BROOKE, Route35_PicnickerBrookeSeenText, Route35_PicnickerBrookeBeatenText
	goto Route35_TrainerPicnickerBrooke_Script



Route35_TrainerPicnickerBrooke_Script::
	message Route35_PicnickerBrookeAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route35_TrainerPicnickerKim::
	trainerbattle_single TRAINER_KIM, Route35_PicnickerKimSeenText, Route35_PicnickerKimBeatenText
	goto Route35_TrainerPicnickerKim_Script



Route35_TrainerPicnickerKim_Script::
	message Route35_PicnickerKimAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route35_TrainerBirdKeeperBryan::
	trainerbattle_single TRAINER_BRYAN, Route35_BirdKeeperBryanSeenText, Route35_BirdKeeperBryanBeatenText
	goto Route35_TrainerBirdKeeperBryan_Script



Route35_TrainerBirdKeeperBryan_Script::
	message Route35_BirdKeeperBryanAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route35_TrainerFirebreatherWalt::
	trainerbattle_single TRAINER_WALT, Route35_FirebreatherWaltSeenText, Route35_FirebreatherWaltBeatenText
	goto Route35_TrainerFirebreatherWalt_Script



Route35_TrainerFirebreatherWalt_Script::
	message Route35_FirebreatherWaltAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route35_TrainerBugCatcherArnie::
	trainerbattle_single TRAINER_ARNIE, Route35_BugCatcherArnieSeenText, Route35_BugCatcherArnieBeatenText
	goto Route35_TrainerBugCatcherArnie_Script



Route35_TrainerBugCatcherArnie_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_BUG_CATCHER_ARNIE
	goto_if_set FLAG_ENGINE_ARNIE_READY_FOR_REMATCH, Route35_TrainerBugCatcherArnie_WantsBattle
	goto_if_set FLAG_ENGINE_YANMA_SWARM, Route35_TrainerBugCatcherArnie_YanmaSwarming
	@ TODO: checkcellnum PHONE_BUG_CATCHER_ARNIE
	goto_if_set FLAG_ENGINE_YANMA_SWARM, Route35NumberAcceptedM
	goto_if_set FLAG_ARNIE_ASKED_FOR_PHONE_NUMBER, Route35_TrainerBugCatcherArnie_AskedAlready
	message Route35_BugCatcherArnieAfterBattleText
	waitmessage
	waitbuttonpress
	setflag FLAG_ARNIE_ASKED_FOR_PHONE_NUMBER
	call Route35AskNumber1M_Call
	goto Route35_TrainerBugCatcherArnie_AskForNumber

Route35_TrainerBugCatcherArnie_WantsBattle::
	call Route35RematchM_Call
	@ TODO: readmem wArnieFightCount
	compare VAR_RESULT, 4
	goto_if_eq Route35_TrainerBugCatcherArnie_Fight4
	compare VAR_RESULT, 3
	goto_if_eq Route35_TrainerBugCatcherArnie_Fight3
	compare VAR_RESULT, 2
	goto_if_eq Route35_TrainerBugCatcherArnie_Fight2
	compare VAR_RESULT, 1
	goto_if_eq Route35_TrainerBugCatcherArnie_Fight1
	compare VAR_RESULT, 0
	goto_if_eq Route35_TrainerBugCatcherArnie_LoadFight0
	goto Route35_TrainerBugCatcherArnie_Fight4

Route35_TrainerBugCatcherArnie_YanmaSwarming::
	message Route35_BugCatcherArnieYanmaText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route35NumberAcceptedM::
	goto Crystal_Std_NumberAcceptedMScript

Route35_TrainerBugCatcherArnie_AskedAlready::
	call Route35AskNumber2M_Call
	goto Route35_TrainerBugCatcherArnie_AskForNumber


Route35AskNumber1M_Call::
	goto Crystal_Std_AskNumber1MScript_Call

Route35_TrainerName_ARNIE1:
	.string "ARNIE$"

Route35_TrainerBugCatcherArnie_AskForNumber::
	@ TODO: askforphonenumber PHONE_BUG_CATCHER_ARNIE
	compare VAR_RESULT, 1
	goto_if_eq Route35PhoneFullM
	compare VAR_RESULT, 2
	goto_if_eq Route35NumberDeclinedM
	bufferstring 0, Route35_TrainerName_ARNIE1
	call Route35RegisteredNumberM_Call
	goto Route35NumberAcceptedM

Route35RematchM_Call::
	goto Crystal_Std_RematchMScript_Call

Route35_TrainerBugCatcherArnie_Fight4::
	goto_if_set FLAG_RESTORED_POWER_TO_KANTO, Route35_TrainerBugCatcherArnie_LoadFight4
	goto Route35_TrainerBugCatcherArnie_Fight3

Route35_TrainerBugCatcherArnie_Fight3::
	goto_if_set FLAG_BEAT_ELITE_FOUR, Route35_TrainerBugCatcherArnie_LoadFight3
	goto Route35_TrainerBugCatcherArnie_Fight2

Route35_TrainerBugCatcherArnie_Fight2::
	goto_if_set FLAG_ENGINE_FLYPOINT_BLACKTHORN, Route35_TrainerBugCatcherArnie_LoadFight2
	goto Route35_TrainerBugCatcherArnie_Fight1

Route35_TrainerBugCatcherArnie_Fight1::
	goto_if_set FLAG_ENGINE_FLYPOINT_LAKE_OF_RAGE, Route35_TrainerBugCatcherArnie_LoadFight1
	goto Route35_TrainerBugCatcherArnie_LoadFight0

Route35_TrainerBugCatcherArnie_LoadFight0::
	trainerbattle_no_intro TRAINER_ARNIE, Crystal_Text_Empty
	@ TODO: loadmem wArnieFightCount, 1
	clearflag FLAG_ENGINE_ARNIE_READY_FOR_REMATCH
	releaseall
	end


Route35AskNumber2M_Call::
	goto Crystal_Std_AskNumber2MScript_Call

Route35PhoneFullM::
	goto Crystal_Std_PhoneFullMScript

Route35NumberDeclinedM::
	goto Crystal_Std_NumberDeclinedMScript

Route35RegisteredNumberM_Call::
	goto Crystal_Std_RegisteredNumberMScript_Call

Route35_TrainerBugCatcherArnie_LoadFight4::
	trainerbattle_no_intro TRAINER_BUG_CATCHER_ARNIE_5, Crystal_Text_Empty
	clearflag FLAG_ENGINE_ARNIE_READY_FOR_REMATCH
	releaseall
	end

Route35_TrainerBugCatcherArnie_LoadFight3::
	trainerbattle_no_intro TRAINER_BUG_CATCHER_ARNIE_4, Crystal_Text_Empty
	@ TODO: loadmem wArnieFightCount, 4
	clearflag FLAG_ENGINE_ARNIE_READY_FOR_REMATCH
	releaseall
	end

Route35_TrainerBugCatcherArnie_LoadFight2::
	trainerbattle_no_intro TRAINER_BUG_CATCHER_ARNIE_3, Crystal_Text_Empty
	@ TODO: loadmem wArnieFightCount, 3
	clearflag FLAG_ENGINE_ARNIE_READY_FOR_REMATCH
	releaseall
	end

Route35_TrainerBugCatcherArnie_LoadFight1::
	trainerbattle_no_intro TRAINER_BUG_CATCHER_ARNIE_2, Crystal_Text_Empty
	@ TODO: loadmem wArnieFightCount, 2
	clearflag FLAG_ENGINE_ARNIE_READY_FOR_REMATCH
	releaseall
	end

Route35_TrainerJugglerIrwin::
	trainerbattle_single TRAINER_IRWIN, Route35_JugglerIrwin1SeenText, Route35_JugglerIrwin1BeatenText
	goto Route35_TrainerJugglerIrwin_Script



Route35_TrainerJugglerIrwin_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_JUGGLER_IRWIN
	@ TODO: checkcellnum PHONE_JUGGLER_IRWIN
	compare VAR_RESULT, FALSE
	goto_if_ne Route35NumberAcceptedM
	goto_if_set FLAG_IRWIN_ASKED_FOR_PHONE_NUMBER, Route35_TrainerJugglerIrwin_AskedAlready
	message Route35_JugglerIrwinAfterBattleText
	waitmessage
	waitbuttonpress
	setflag FLAG_IRWIN_ASKED_FOR_PHONE_NUMBER
	call Route35AskNumber1M_Call
	goto Route35_TrainerJugglerIrwin_AskForNumber

Route35_TrainerJugglerIrwin_AskedAlready::
	call Route35AskNumber2M_Call
	goto Route35_TrainerJugglerIrwin_AskForNumber


Route35_TrainerName_IRWIN1:
	.string "IRWIN$"

Route35_TrainerJugglerIrwin_AskForNumber::
	@ TODO: askforphonenumber PHONE_JUGGLER_IRWIN
	compare VAR_RESULT, 1
	goto_if_eq Route35PhoneFullM
	compare VAR_RESULT, 2
	goto_if_eq Route35NumberDeclinedM
	bufferstring 0, Route35_TrainerName_IRWIN1
	call Route35RegisteredNumberM_Call
	goto Route35NumberAcceptedM

Route35_TrainerOfficerDirk::
	lock
	faceplayer
	specialvar VAR_RESULT, Crystal_GetTimeOfDay
	compare VAR_RESULT, TIME_NIGHT
	goto_if_ne Route35_TrainerOfficerDirk_NotNight
	goto_if_set FLAG_BEAT_OFFICER_DIRK, Route35_TrainerOfficerDirk_AfterBattle
	playbgm MUS_ENCOUNTER_OFFICER, FALSE
	message Route35_OfficerDirkSeenText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_DIRK, Route35_OfficerDirkBeatenText
	setflag FLAG_BEAT_OFFICER_DIRK
	closemessage
	releaseall
	end

Route35_TrainerOfficerDirk_NotNight::
	message Route35_OfficerDirkPrettyToughText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route35_TrainerOfficerDirk_AfterBattle::
	message Route35_OfficerDirkAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
