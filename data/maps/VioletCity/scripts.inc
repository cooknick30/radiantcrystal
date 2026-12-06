VioletCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VioletCityFlypointCallback_Callback
	.byte 0


VioletCityLassScript::
	msgbox VioletCity_Text_VioletCityLassText, MSGBOX_NPC
	return


VioletCitySuperNerdScript::
	msgbox VioletCity_Text_VioletCitySuperNerdText, MSGBOX_NPC
	return


VioletCityGrampsScript::
	msgbox VioletCity_Text_VioletCityGrampsText, MSGBOX_NPC
	return


VioletCityYoungsterScript::
	msgbox VioletCity_Text_VioletCityYoungsterText, MSGBOX_NPC
	return


VioletCityFruitTree::
	setvar VAR_0x8004, 9
	goto Crystal_EventScript_FruitTree
	return


VioletCityPPUp::
	finditem ITEM_PP_UP
	return


VioletCityRareCandy::
	finditem ITEM_RARE_CANDY
	return


VioletCitySign::
	msgbox VioletCity_Text_VioletCitySignText, MSGBOX_SIGN
	return


VioletGymSign::
	msgbox VioletCity_Text_VioletGymSignText, MSGBOX_SIGN
	return


SproutTowerSign::
	msgbox VioletCity_Text_SproutTowerSignText, MSGBOX_SIGN
	return


EarlsPokemonAcademySign::
	msgbox VioletCity_Text_EarlsPokemonAcademySignText, MSGBOX_SIGN
	return


VioletCityPokecenterSign::
	msgbox Crystal_StdText_PokecenterSignText, MSGBOX_SIGN
	return


VioletCityMartSign::
	msgbox Crystal_StdText_MartSignText, MSGBOX_SIGN
	return


VioletCityFlypointCallback_Callback::
	setflag FLAG_VISITED_VIOLET_CITY
	end

VioletCityEarlScript::
	lock
	applymovement 1, VioletCitySpinningEarl_MovementData
	waitmovement 0
	faceplayer
	message VioletCity_Text_EarlAsksIfYouBeatFalkner
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq VioletCityEarlScript_FollowEarl
	goto VioletCityEarlScript_PointlessJump

VioletCitySpinningEarl_MovementData:
	face_down
	face_left
	face_up
	face_right
	face_down
	face_left
	face_up
	face_right
	face_down
	face_left
	face_up
	face_right
	face_down
	step_end


VioletCityEarlScript_FollowEarl::
	message VioletCity_Text_FollowEarl
	waitmessage
	waitbuttonpress
	closemessage
	playbgm MUS_FOLLOW_ME, FALSE
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, OBJ_EVENT_ID_PLAYER
	special Crystal_StartFollow
	applymovement 1, VioletCityFollowEarl_MovementData
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	applymovement 1, VioletCitySpinningEarl_MovementData
	waitmovement 0
	special Crystal_StopFollow
	fadedefaultbgm
	message VioletCity_Text_HereTeacherIAm
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 1, VioletCitySpinningEarl_MovementData
	waitmovement 0
	applymovement 1, VioletCityFinishFollowEarl_MovementData
	waitmovement 0
	playse SE_DOOR
	removeobject 1
	clearflag FLAG_EARLS_ACADEMY_EARL
	waitse
	releaseall
	end

VioletCityEarlScript_PointlessJump::
	message VioletCity_Text_VeryNiceIndeed
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


VioletCityFollowEarl_MovementData:
	walk_fast_down
	walk_fast_down
	face_down
	face_left
	face_up
	face_right
	face_down
	face_left
	face_up
	face_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	face_right
	face_down
	face_left
	face_up
	face_right
	face_down
	face_left
	face_up
	face_right
	face_down
	walk_fast_down
	face_down
	face_left
	face_up
	face_right
	face_down
	face_left
	face_up
	face_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	face_right
	face_down
	face_left
	face_up
	face_right
	face_down
	face_left
	face_up
	walk_fast_up
	face_down
	step_end


VioletCityFinishFollowEarl_MovementData:
	walk_up
	step_end
