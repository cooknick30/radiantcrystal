SaffronCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SaffronCityFlypointCallback_Callback
	.byte 0


SaffronCityCooltrainerMScript::
	msgbox SaffronCity_Text_SaffronCityCooltrainerMText, MSGBOX_NPC
	return


SaffronCityCooltrainerFScript::
	msgbox SaffronCity_Text_SaffronCityCooltrainerFText, MSGBOX_NPC
	return


SaffronCityYoungster1Script::
	msgbox SaffronCity_Text_SaffronCityYoungster1Text, MSGBOX_NPC
	return


SaffronCityYoungster2Script::
	msgbox SaffronCity_Text_SaffronCityYoungster2Text, MSGBOX_NPC
	return


SaffronCityLass2Script::
	msgbox SaffronCity_Text_SaffronCityLass2Text, MSGBOX_NPC
	return


SaffronCitySign::
	msgbox SaffronCity_Text_SaffronCitySignText, MSGBOX_SIGN
	return


SaffronGymSign::
	msgbox SaffronCity_Text_SaffronGymSignText, MSGBOX_SIGN
	return


FightingDojoSign::
	msgbox SaffronCity_Text_FightingDojoSignText, MSGBOX_SIGN
	return


SilphCoSign::
	msgbox SaffronCity_Text_SilphCoSignText, MSGBOX_SIGN
	return


MrPsychicsHouseSign::
	msgbox SaffronCity_Text_MrPsychicsHouseSignText, MSGBOX_SIGN
	return


SaffronCityMagnetTrainStationSign::
	msgbox SaffronCity_Text_SaffronCityMagnetTrainStationSignText, MSGBOX_SIGN
	return


SaffronCityPokecenterSign::
	msgbox Crystal_StdText_PokecenterSignText, MSGBOX_SIGN
	return


SaffronCityMartSign::
	msgbox Crystal_StdText_MartSignText, MSGBOX_SIGN
	return


SaffronCityFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_SAFFRON
	end

SaffronCityLass1Script::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_MACHINE_PART, SaffronCityLass1Script_ReturnedMachinePart
	message SaffronCityLass1Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronCityLass1Script_ReturnedMachinePart::
	message SaffronCityLass1Text_ReturnedMachinePart
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



SaffronCityPokefanMScript::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_MACHINE_PART, SaffronCityPokefanMScript_ReturnedMachinePart
	message SaffronCityPokefanMText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronCityPokefanMScript_ReturnedMachinePart::
	message SaffronCityPokefanMText_ReturnedMachinePart
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



SaffronCityFisherScript::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_MACHINE_PART, SaffronCityFisherScript_ReturnedMachinePart
	message SaffronCityFisherText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronCityFisherScript_ReturnedMachinePart::
	message SaffronCityFisherText_ReturnedMachinePart
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
