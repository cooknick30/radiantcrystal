FuchsiaCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FuchsiaCityFlypointCallback_Callback
	.byte 0


FuchsiaCityYoungster::
	msgbox FuchsiaCity_Text_FuchsiaCityYoungsterText, MSGBOX_NPC
	return


FuchsiaCityPokefanM::
	msgbox FuchsiaCity_Text_FuchsiaCityPokefanMText, MSGBOX_NPC
	return


FuchsiaCityTeacher::
	msgbox FuchsiaCity_Text_FuchsiaCityTeacherText, MSGBOX_NPC
	return


FuchsiaCityFruitTree::
	setvar VAR_0x8004, 30
	goto Crystal_EventScript_FruitTree
	return


FuchsiaCitySign::
	msgbox FuchsiaCity_Text_FuchsiaCitySignText, MSGBOX_SIGN
	return


FuchsiaGymSign::
	msgbox FuchsiaCity_Text_FuchsiaGymSignText, MSGBOX_SIGN
	return


SafariZoneOfficeSign::
	msgbox FuchsiaCity_Text_SafariZoneOfficeSignText, MSGBOX_SIGN
	return


WardensHomeSign::
	msgbox FuchsiaCity_Text_WardensHomeSignText, MSGBOX_SIGN
	return


SafariZoneClosedSign::
	msgbox FuchsiaCity_Text_SafariZoneClosedSignText, MSGBOX_SIGN
	return


NoLitteringSign::
	msgbox FuchsiaCity_Text_NoLitteringSignText, MSGBOX_SIGN
	return


FuchsiaCityPokecenterSign::
	msgbox Crystal_StdText_PokecenterSignText, MSGBOX_SIGN
	return


FuchsiaCityMartSign::
	msgbox Crystal_StdText_MartSignText, MSGBOX_SIGN
	return


FuchsiaCityFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_FUCHSIA
	end
