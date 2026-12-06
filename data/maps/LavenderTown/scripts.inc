LavenderTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LavenderTownFlypointCallback_Callback
	.byte 0


LavenderTownPokefanMScript::
	msgbox LavenderTown_Text_LavenderTownPokefanMText, MSGBOX_NPC
	return


LavenderTownTeacherScript::
	msgbox LavenderTown_Text_LavenderTownTeacherText, MSGBOX_NPC
	return


LavenderTownGrampsScript::
	msgbox LavenderTown_Text_LavenderTownGrampsText, MSGBOX_NPC
	return


LavenderTownYoungsterScript::
	msgbox LavenderTown_Text_LavenderTownYoungsterText, MSGBOX_NPC
	return


LavenderTownSign::
	msgbox LavenderTown_Text_LavenderTownSignText, MSGBOX_SIGN
	return


KantoRadioStationSign::
	msgbox LavenderTown_Text_KantoRadioStationSignText, MSGBOX_SIGN
	return


VolunteerPokemonHouseSign::
	msgbox LavenderTown_Text_VolunteerPokemonHouseSignText, MSGBOX_SIGN
	return


SoulHouseSign::
	msgbox LavenderTown_Text_SoulHouseSignText, MSGBOX_SIGN
	return


LavenderPokecenterSignText::
	msgbox Crystal_StdText_PokecenterSignText, MSGBOX_SIGN
	return


LavenderMartSignText::
	msgbox Crystal_StdText_MartSignText, MSGBOX_SIGN
	return


LavenderTownFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_LAVENDER
	end
