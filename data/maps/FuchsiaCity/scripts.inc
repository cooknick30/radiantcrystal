FuchsiaCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FuchsiaCityFlypointCallback_Callback
	.byte 0


FuchsiaCityYoungster::
	msgbox FuchsiaCityYoungster_Text_0, MSGBOX_NPC
	return


FuchsiaCityPokefanM::
	msgbox FuchsiaCityPokefanM_Text_0, MSGBOX_NPC
	return


FuchsiaCityTeacher::
	msgbox FuchsiaCityTeacher_Text_0, MSGBOX_NPC
	return


FuchsiaCitySign::
	msgbox FuchsiaCitySign_Text_0, MSGBOX_SIGN
	return


FuchsiaGymSign::
	msgbox FuchsiaGymSign_Text_0, MSGBOX_SIGN
	return


SafariZoneOfficeSign::
	msgbox SafariZoneOfficeSign_Text_0, MSGBOX_SIGN
	return


WardensHomeSign::
	msgbox WardensHomeSign_Text_0, MSGBOX_SIGN
	return


SafariZoneClosedSign::
	msgbox SafariZoneClosedSign_Text_0, MSGBOX_SIGN
	return


NoLitteringSign::
	msgbox NoLitteringSign_Text_0, MSGBOX_SIGN
	return


FuchsiaCityPokecenterSign::
	msgbox FuchsiaCityPokecenterSign_Text_0, MSGBOX_SIGN
	return


FuchsiaCityMartSign::
	msgbox FuchsiaCityMartSign_Text_0, MSGBOX_SIGN
	return


FuchsiaCityFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_FUCHSIA
	end

FuchsiaCityYoungster_Text_0:
	.string "One of the ELITE\n"
	.string "FOUR used to be\p"
	.string "the LEADER of\n"
	.string "FUCHSIA's GYM.$"

FuchsiaCityPokefanM_Text_0:
	.string "KOGA's daughter\n"
	.string "succeeded him as\p"
	.string "the GYM LEADER\n"
	.string "after he joined\l"
	.string "the ELITE FOUR.$"

FuchsiaCityTeacher_Text_0:
	.string "The SAFARI ZONE is\n"
	.string "closed… It's sad,\p"
	.string "considering it's\n"
	.string "FUCHSIA's main\l"
	.string "attraction.$"

FuchsiaCitySign_Text_0:
	.string "FUCHSIA CITY\p"
	.string "Behold! It's\n"
	.string "Passion Pink!$"

FuchsiaGymSign_Text_0:
	.string "FUCHSIA CITY\n"
	.string "POKéMON GYM\l"
	.string "LEADER: JANINE\p"
	.string "The Poisonous\n"
	.string "Ninja Master$"

SafariZoneOfficeSign_Text_0:
	.string "There's a notice\n"
	.string "here…\p"
	.string "SAFARI ZONE OFFICE\n"
	.string "is closed until\l"
	.string "further notice.$"

WardensHomeSign_Text_0:
	.string "SAFARI ZONE\n"
	.string "WARDEN'S HOME$"

SafariZoneClosedSign_Text_0:
	.string "The WARDEN is\n"
	.string "traveling abroad.\p"
	.string "Therefore, the\n"
	.string "SAFARI ZONE is\l"
	.string "closed.$"

NoLitteringSign_Text_0:
	.string "No littering.\p"
	.string "Please take your\n"
	.string "waste with you.$"

FuchsiaCityPokecenterSign_Text_0:
	.string "Heal Your POKéMON!\n"
	.string "POKéMON CENTER$"

FuchsiaCityMartSign_Text_0:
	.string "For All Your\n"
	.string "POKéMON Needs\p"
	.string "POKéMON MART$"
