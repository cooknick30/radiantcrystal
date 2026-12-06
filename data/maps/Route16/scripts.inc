Route16_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route16AlwaysOnBikeCallback_Callback
	.byte 0


CyclingRoadSign::
	msgbox Route16_Text_CyclingRoadSignText, MSGBOX_SIGN
	return


Route16AlwaysOnBikeCallback_Callback::
	specialvar VAR_RESULT, Crystal_GetPlayerY
	compare VAR_RESULT, 5
	goto_if_lt Route16AlwaysOnBikeCallback_CanWalk_Callback
	specialvar VAR_RESULT, Crystal_GetPlayerX
	compare VAR_RESULT, 13
	goto_if_gt Route16AlwaysOnBikeCallback_CanWalk_Callback
	setflag FLAG_ENGINE_ALWAYS_ON_BIKE
	end

Route16AlwaysOnBikeCallback_CanWalk_Callback::
	clearflag FLAG_ENGINE_ALWAYS_ON_BIKE
	end
