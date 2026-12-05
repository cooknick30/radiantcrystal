SilverCaveOutside_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SilverCaveOutsideFlypointCallback_Callback
	.byte 0


MtSilverPokecenterSign::
	msgbox MtSilverPokecenterSign_Text_0, MSGBOX_SIGN
	return


MtSilverSign::
	msgbox MtSilverSign_Text_0, MSGBOX_SIGN
	return


SilverCaveOutsideFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_SILVER_CAVE
	end

MtSilverPokecenterSign_Text_0:
	.string "Heal Your POKéMON!\n"
	.string "POKéMON CENTER$"

MtSilverSign_Text_0:
	.string "MT.SILVER$"
