ViridianCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ViridianCityFlypointCallback_Callback
	.byte 0


ViridianCityYoungsterScript::
	msgbox ViridianCity_Text_ViridianCityYoungsterText, MSGBOX_NPC
	return


ViridianCitySign::
	msgbox ViridianCity_Text_ViridianCitySignText, MSGBOX_SIGN
	return


ViridianGymSign::
	msgbox ViridianCity_Text_ViridianGymSignText, MSGBOX_SIGN
	return


ViridianCityWelcomeSign::
	msgbox ViridianCity_Text_ViridianCityWelcomeSignText, MSGBOX_SIGN
	return


TrainerHouseSign::
	msgbox ViridianCity_Text_TrainerHouseSignText, MSGBOX_SIGN
	return


ViridianCityPokecenterSign::
	msgbox Crystal_StdText_PokecenterSignText, MSGBOX_SIGN
	return


ViridianCityMartSign::
	msgbox Crystal_StdText_MartSignText, MSGBOX_SIGN
	return


ViridianCityFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_VIRIDIAN
	end

ViridianCityCoffeeGramps::
	lock
	faceplayer
	message ViridianCityCoffeeGrampsQuestionText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq ViridianCityCoffeeGramps_no
	message ViridianCityCoffeeGrampsBelievedText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


ViridianCityCoffeeGramps_no::
	message ViridianCityCoffeeGrampsDoubtedText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



ViridianCityGrampsNearGym::
	lock
	faceplayer
	goto_if_set FLAG_BLUE_IN_CINNABAR, ViridianCityGrampsNearGym_BlueReturned
	message ViridianCityGrampsNearGymText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ViridianCityGrampsNearGym_BlueReturned::
	message ViridianCityGrampsNearGymBlueReturnedText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



ViridianCityDreamEaterFisher::
	lock
	faceplayer
	goto_if_set FLAG_GOT_TM42_DREAM_EATER, ViridianCityDreamEaterFisher_GotDreamEater
	message ViridianCityDreamEaterFisherText
	waitmessage
	waitbuttonpress
	giveitem ITEM_TM42_DREAM_EATER, 1
	compare VAR_RESULT, FALSE
	goto_if_eq ViridianCityDreamEaterFisher_NoRoomForDreamEater
	setflag FLAG_GOT_TM42_DREAM_EATER
	goto ViridianCityDreamEaterFisher_GotDreamEater

ViridianCityDreamEaterFisher_GotDreamEater::
	message ViridianCityDreamEaterFisherGotDreamEaterText
	waitmessage
	waitbuttonpress
	goto ViridianCityDreamEaterFisher_NoRoomForDreamEater


ViridianCityDreamEaterFisher_NoRoomForDreamEater::
	closemessage
	releaseall
	end
