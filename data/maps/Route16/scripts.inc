Route16_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route16AlwaysOnBikeCallback_Callback
	.byte 0


CyclingRoadSign::
	msgbox CyclingRoadSign_Text_0, MSGBOX_SIGN
	return


Route16AlwaysOnBikeCallback_Callback::
	@ TODO: readvar VAR_YCOORD
	compare VAR_RESULT, 5
	goto_if_lt Route16AlwaysOnBikeCallback_CanWalk_Callback
	@ TODO: readvar VAR_XCOORD
	compare VAR_RESULT, 13
	goto_if_gt Route16AlwaysOnBikeCallback_CanWalk_Callback
	setflag FLAG_ENGINE_ALWAYS_ON_BIKE
	end

Route16AlwaysOnBikeCallback_CanWalk_Callback::
	clearflag FLAG_ENGINE_ALWAYS_ON_BIKE
	end

CyclingRoadSign_Text_0:
	.string "CYCLING ROAD\p"
	.string "DOWNHILL COASTING\n"
	.string "ALL THE WAY!$"
