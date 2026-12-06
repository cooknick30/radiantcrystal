Route9_MapScripts::
	.byte 0


Route9Sign::
	msgbox Route9_Text_Route9SignText, MSGBOX_SIGN
	return


Route9_TrainerCamperDean::
	trainerbattle_single TRAINER_CAMPER_DEAN, Route9_CamperDeanSeenText, Route9_CamperDeanBeatenText
	goto Route9_TrainerCamperDean_Script



Route9_TrainerCamperDean_Script::
	message Route9_CamperDeanAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route9_TrainerPicnickerHeidi::
	trainerbattle_single TRAINER_PICNICKER_HEIDI, Route9_PicnickerHeidiSeenText, Route9_PicnickerHeidiBeatenText
	goto Route9_TrainerPicnickerHeidi_Script



Route9_TrainerPicnickerHeidi_Script::
	message Route9_PicnickerHeidiAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route9_TrainerCamperSid::
	trainerbattle_single TRAINER_CAMPER_SID, Route9_CamperSidSeenText, Route9_CamperSidBeatenText
	goto Route9_TrainerCamperSid_Script



Route9_TrainerCamperSid_Script::
	message Route9_CamperSidAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route9_TrainerPicnickerEdna::
	trainerbattle_single TRAINER_PICNICKER_EDNA, Route9_PicnickerEdnaSeenText, Route9_PicnickerEdnaBeatenText
	goto Route9_TrainerPicnickerEdna_Script



Route9_TrainerPicnickerEdna_Script::
	message Route9_PicnickerEdnaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route9_TrainerHikerTim::
	trainerbattle_single TRAINER_HIKER_TIM, Route9_HikerTimSeenText, Route9_HikerTimBeatenText
	goto Route9_TrainerHikerTim_Script



Route9_TrainerHikerTim_Script::
	message Route9_HikerTimAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route9_TrainerHikerSidney::
	trainerbattle_single TRAINER_HIKER_SIDNEY, Route9_HikerSidneySeenText, Route9_HikerSidneyBeatenText
	goto Route9_TrainerHikerSidney_Script



Route9_TrainerHikerSidney_Script::
	message Route9_HikerSidneyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
