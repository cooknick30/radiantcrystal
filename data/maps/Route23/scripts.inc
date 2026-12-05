Route23_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route23FlypointCallback_Callback
	.byte 0


IndigoPlateauSign::
	msgbox IndigoPlateauSign_Text_0, MSGBOX_SIGN
	return


Route23FlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_INDIGO_PLATEAU
	end

IndigoPlateauSign_Text_0:
	.string "INDIGO PLATEAU\p"
	.string "The Ultimate Goal\n"
	.string "for Trainers!\p"
	.string "POKéMON LEAGUE HQ$"
