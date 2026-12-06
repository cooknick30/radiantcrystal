Route35_MapScripts::
	.byte 0


Route35FruitTree::
	setvar VAR_0x8004, 11
	goto Crystal_EventScript_FruitTree
	return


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
	setvar VAR_0x8008, CRYSTAL_PHONE_GIFT_IRWIN
	call CrystalPhoneGiftNpcScript
	releaseall
	end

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
