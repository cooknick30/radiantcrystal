CeladonCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CeladonCityFlypointCallback_Callback
	.byte 0


CeladonCityFisherScript::
	msgbox CeladonCity_Text_CeladonCityFisherText, MSGBOX_NPC
	return


CeladonCityGramps1Script::
	msgbox CeladonCity_Text_CeladonCityGramps1Text, MSGBOX_NPC
	return


CeladonCityGramps2Script::
	msgbox CeladonCity_Text_CeladonCityGramps2Text, MSGBOX_NPC
	return


CeladonCityYoungster1Script::
	msgbox CeladonCity_Text_CeladonCityYoungster1Text, MSGBOX_NPC
	return


CeladonCityYoungster2Script::
	msgbox CeladonCity_Text_CeladonCityYoungster2Text, MSGBOX_NPC
	return


CeladonCityTeacher2Script::
	msgbox CeladonCity_Text_CeladonCityTeacher2Text, MSGBOX_NPC
	return


CeladonCityLassScript::
	msgbox CeladonCity_Text_CeladonCityLassText, MSGBOX_NPC
	return


CeladonCitySign::
	msgbox CeladonCity_Text_CeladonCitySignText, MSGBOX_SIGN
	return


CeladonGymSign::
	msgbox CeladonCity_Text_CeladonGymSignText, MSGBOX_SIGN
	return


CeladonCityDeptStoreSign::
	msgbox CeladonCity_Text_CeladonCityDeptStoreSignText, MSGBOX_SIGN
	return


CeladonCityMansionSign::
	msgbox CeladonCity_Text_CeladonCityMansionSignText, MSGBOX_SIGN
	return


CeladonCityTrainerTips::
	msgbox CeladonCity_Text_CeladonCityTrainerTipsText, MSGBOX_SIGN
	return


CeladonCityPokecenterSign::
	msgbox Crystal_StdText_PokecenterSignText, MSGBOX_SIGN
	return


CeladonCityFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_CELADON
	end

CeladonCityPoliwrath::
	lock
	message CeladonCityPoliwrathText
	waitmessage
	playmoncry SPECIES_POLIWRATH, 0
	waitbuttonpress
	closemessage
	releaseall
	end


CeladonCityTeacher1Script::
	lock
	faceplayer
	message CeladonCityTeacher1Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


CeladonCityGameCornerSign::
	lockall
	message CeladonCityGameCornerSignText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
