EcruteakCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EcruteakCityFlypointCallback_Callback
	.byte 0


EcruteakCityGramps1Script::
	msgbox EcruteakCity_Text_EcruteakCityGramps1Text, MSGBOX_NPC
	return


EcruteakCityGramps2Script::
	msgbox EcruteakCity_Text_EcruteakCityGramps2Text, MSGBOX_NPC
	return


EcruteakCityLass1Script::
	msgbox EcruteakCity_Text_EcruteakCityLass1Text, MSGBOX_NPC
	return


EcruteakCityYoungsterScript::
	msgbox EcruteakCity_Text_EcruteakCityYoungsterText, MSGBOX_NPC
	return


EcruteakCityGramps3Script::
	msgbox EcruteakCity_Text_EcruteakCityGramps3Text, MSGBOX_NPC
	return


EcruteakCitySign::
	msgbox EcruteakCity_Text_EcruteakCitySignText, MSGBOX_SIGN
	return


TinTowerSign::
	msgbox EcruteakCity_Text_TinTowerSignText, MSGBOX_SIGN
	return


EcruteakGymSign::
	msgbox EcruteakCity_Text_EcruteakGymSignText, MSGBOX_SIGN
	return


EcruteakDanceTheaterSign::
	msgbox EcruteakCity_Text_EcruteakDanceTheaterSignText, MSGBOX_SIGN
	return


BurnedTowerSign::
	msgbox EcruteakCity_Text_BurnedTowerSignText, MSGBOX_SIGN
	return


EcruteakCityPokecenterSign::
	msgbox Crystal_StdText_PokecenterSignText, MSGBOX_SIGN
	return


EcruteakCityMartSign::
	msgbox Crystal_StdText_MartSignText, MSGBOX_SIGN
	return


EcruteakCityFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_ECRUTEAK
	end

EcruteakCityLass2Script::
	lock
	faceplayer
	goto_if_set FLAG_RELEASED_THE_BEASTS, EcruteakCityLass2Script_ReleasedBeasts
	message EcruteakCityLass2Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

EcruteakCityLass2Script_ReleasedBeasts::
	message EcruteakCityLass2Text_ReleasedBeasts
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



EcruteakCityFisherScript::
	lock
	faceplayer
	goto_if_set FLAG_JASMINE_RETURNED_TO_GYM, EcruteakCityFisherScript_JasmineReturned
	message EcruteakCityFisherText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

EcruteakCityFisherScript_JasmineReturned::
	message EcruteakCityFisherText_JasmineReturned
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
