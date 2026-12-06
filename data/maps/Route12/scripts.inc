Route12_MapScripts::
	.byte 0


Route12Calcium::
	finditem ITEM_CALCIUM
	return


Route12Nugget::
	finditem ITEM_NUGGET
	return


Route12Sign::
	msgbox Route12_Text_Route12SignText, MSGBOX_SIGN
	return


FishingSpotSign::
	msgbox Route12_Text_FishingSpotSignText, MSGBOX_SIGN
	return


Route12_TrainerFisherMartin::
	trainerbattle_single TRAINER_FISHER_MARTIN, Route12_FisherMartinSeenText, Route12_FisherMartinBeatenText
	goto Route12_TrainerFisherMartin_Script



Route12_TrainerFisherMartin_Script::
	message Route12_FisherMartinAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route12_TrainerFisherStephen::
	trainerbattle_single TRAINER_FISHER_STEPHEN, Route12_FisherStephenSeenText, Route12_FisherStephenBeatenText
	goto Route12_TrainerFisherStephen_Script



Route12_TrainerFisherStephen_Script::
	message Route12_FisherStephenAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route12_TrainerFisherBarney::
	trainerbattle_single TRAINER_FISHER_BARNEY, Route12_FisherBarneySeenText, Route12_FisherBarneyBeatenText
	goto Route12_TrainerFisherBarney_Script



Route12_TrainerFisherBarney_Script::
	message Route12_FisherBarneyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route12_TrainerFisherKyle::
	trainerbattle_single TRAINER_FISHER_KYLE, Route12_FisherKyleSeenText, Route12_FisherKyleBeatenText
	goto Route12_TrainerFisherKyle_Script



Route12_TrainerFisherKyle_Script::
	message Route12_FisherKyleAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
