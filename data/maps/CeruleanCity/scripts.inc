CeruleanCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CeruleanCityFlypointCallback_Callback
	.byte 0


CeruleanCitySuperNerdScript::
	msgbox CeruleanCity_Text_CeruleanCitySuperNerdText, MSGBOX_NPC
	return


CeruleanCitySign::
	msgbox CeruleanCity_Text_CeruleanCitySignText, MSGBOX_SIGN
	return


CeruleanGymSign::
	msgbox CeruleanCity_Text_CeruleanGymSignText, MSGBOX_SIGN
	return


CeruleanBikeShopSign::
	msgbox CeruleanCity_Text_CeruleanBikeShopSignText, MSGBOX_SIGN
	return


CeruleanPoliceSign::
	msgbox CeruleanCity_Text_CeruleanPoliceSignText, MSGBOX_SIGN
	return


CeruleanCapeSign::
	msgbox CeruleanCity_Text_CeruleanCapeSignText, MSGBOX_SIGN
	return


CeruleanLockedDoor::
	msgbox CeruleanCity_Text_CeruleanLockedDoorText, MSGBOX_SIGN
	return


CeruleanCityPokecenterSign::
	msgbox Crystal_StdText_PokecenterSignText, MSGBOX_SIGN
	return


CeruleanCityMartSign::
	msgbox Crystal_StdText_MartSignText, MSGBOX_SIGN
	return


CeruleanCityFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_CERULEAN
	end

CeruleanCityCooltrainerMScript::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_MACHINE_PART, CeruleanCityCooltrainerMScript_ReturnedMachinePart
	message CeruleanCityCooltrainerMText1
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeruleanCityCooltrainerMScript_ReturnedMachinePart::
	message CeruleanCityCooltrainerMText2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



CeruleanCitySlowbro::
	lock
	message CeruleanCitySlowbroText
	waitmessage
	playmoncry SPECIES_SLOWBRO, 0
	waitbuttonpress
	closemessage
	releaseall
	end


CeruleanCityCooltrainerFScript::
	lock
	faceplayer
	message CeruleanCityCooltrainerFText1
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 4, DIR_WEST
	message CeruleanCityCooltrainerFText2
	waitmessage
	waitbuttonpress
	closemessage
	message CeruleanCitySlowbroText
	waitmessage
	playmoncry SPECIES_SLOWBRO, 0
	waitbuttonpress
	closemessage
	message CeruleanCityCooltrainerFText3
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end




CeruleanCityFisherScript::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_MACHINE_PART, CeruleanCityFisherScript_ReturnedMachinePart
	goto_if_set FLAG_MET_ROCKET_GRUNT_AT_CERULEAN_GYM, CeruleanCityFisherScript_MetCeruleanRocket
	goto CeruleanCityFisherScript_ReturnedMachinePart

CeruleanCityFisherScript_ReturnedMachinePart::
	message CeruleanCityFisherText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeruleanCityFisherScript_MetCeruleanRocket::
	message CeruleanCityFisherRocketTipText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



CeruleanCityYoungsterScript::
	lock
	faceplayer
	message CeruleanCityYoungsterText1
	waitmessage
	waitbuttonpress
	closemessage
	goto_if_unset FLAG_FOUND_BERSERK_GENE_IN_CERULEAN_CITY, CeruleanCityYoungsterScript_BerserkGenePingsItemfinder
	releaseall
	end


CeruleanCityYoungsterScript_BerserkGenePingsItemfinder::
	waitse
	playse SE_SELECT
	waitse
	playse SE_SHOP
	waitse
	playse SE_SELECT
	waitse
	playse SE_SHOP
	waitse
	playse SE_SELECT
	waitse
	playse SE_SHOP
	waitse
	playse SE_SELECT
	waitse
	playse SE_SHOP
	waitse
	applymovement 6, Crystal_Movement_EmoteShock
	waitmovement 0
	turnobject 6, DIR_WEST
	message CeruleanCityYoungsterText2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
