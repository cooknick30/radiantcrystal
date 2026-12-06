SilverCaveOutside_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SilverCaveOutsideFlypointCallback_Callback
	.byte 0


MtSilverPokecenterSign::
	msgbox Crystal_StdText_PokecenterSignText, MSGBOX_SIGN
	return


MtSilverSign::
	msgbox SilverCaveOutside_Text_MtSilverSignText, MSGBOX_SIGN
	return


SilverCaveOutsideFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_SILVER_CAVE
	end
