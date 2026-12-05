PalletTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PalletTownFlypointCallback_Callback
	.byte 0


PalletTownTeacherScript::
	msgbox PalletTownTeacherScript_Text_0, MSGBOX_NPC
	return


PalletTownFisherScript::
	msgbox PalletTownFisherScript_Text_0, MSGBOX_NPC
	return


PalletTownSign::
	msgbox PalletTownSign_Text_0, MSGBOX_SIGN
	return


RedsHouseSign::
	msgbox RedsHouseSign_Text_0, MSGBOX_SIGN
	return


OaksLabSign::
	msgbox OaksLabSign_Text_0, MSGBOX_SIGN
	return


BluesHouseSign::
	msgbox BluesHouseSign_Text_0, MSGBOX_SIGN
	return


PalletTownFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_PALLET
	end

PalletTownTeacherScript_Text_0:
	.string "I'm raising POKé-\n"
	.string "MON too.\p"
	.string "They serve as my\n"
	.string "private guards.$"

PalletTownFisherScript_Text_0:
	.string "Technology is\n"
	.string "incredible!\p"
	.string "You can now trade\n"
	.string "POKéMON across\l"
	.string "time like e-mail.$"

PalletTownSign_Text_0:
	.string "PALLET TOWN\p"
	.string "A Tranquil Setting\n"
	.string "of Peace & Purity$"

RedsHouseSign_Text_0:
	.string "RED'S HOUSE$"

OaksLabSign_Text_0:
	.string "OAK POKéMON\n"
	.string "RESEARCH LAB$"

BluesHouseSign_Text_0:
	.string "BLUE'S HOUSE$"
