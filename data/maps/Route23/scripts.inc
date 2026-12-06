Route23_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route23FlypointCallback_Callback
	.byte 0


IndigoPlateauSign::
	msgbox Route23_Text_IndigoPlateauSignText, MSGBOX_SIGN
	return


Route23FlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_INDIGO_PLATEAU
	end
