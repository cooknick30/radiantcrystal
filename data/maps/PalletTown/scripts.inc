PalletTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PalletTownFlypointCallback_Callback
	.byte 0


PalletTownTeacherScript::
	msgbox PalletTown_Text_PalletTownTeacherText, MSGBOX_NPC
	return


PalletTownFisherScript::
	msgbox PalletTown_Text_PalletTownFisherText, MSGBOX_NPC
	return


PalletTownSign::
	msgbox PalletTown_Text_PalletTownSignText, MSGBOX_SIGN
	return


RedsHouseSign::
	msgbox PalletTown_Text_RedsHouseSignText, MSGBOX_SIGN
	return


OaksLabSign::
	msgbox PalletTown_Text_OaksLabSignText, MSGBOX_SIGN
	return


BluesHouseSign::
	msgbox PalletTown_Text_BluesHouseSignText, MSGBOX_SIGN
	return


PalletTownFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_PALLET
	end
