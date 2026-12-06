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
	setvar VAR_0x8008, 6
	call CrystalPhoneRematchNpcScript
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

Route35NumberAcceptedM::
	goto Crystal_Std_NumberAcceptedMScript

Route35_TrainerJugglerIrwin_AskedAlready::
	call Route35AskNumber2M_Call
	goto Route35_TrainerJugglerIrwin_AskForNumber


Route35AskNumber1M_Call::
	goto Crystal_Std_AskNumber1MScript_Call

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

Route35AskNumber2M_Call::
	goto Crystal_Std_AskNumber2MScript_Call

Route35PhoneFullM::
	goto Crystal_Std_PhoneFullMScript

Route35NumberDeclinedM::
	goto Crystal_Std_NumberDeclinedMScript

Route35RegisteredNumberM_Call::
	goto Crystal_Std_RegisteredNumberMScript_Call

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
