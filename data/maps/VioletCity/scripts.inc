VioletCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VioletCityFlypointCallback_Callback
	.byte 0


VioletCityLassScript::
	msgbox VioletCityLassScript_Text_0, MSGBOX_NPC
	return


VioletCitySuperNerdScript::
	msgbox VioletCitySuperNerdScript_Text_0, MSGBOX_NPC
	return


VioletCityGrampsScript::
	msgbox VioletCityGrampsScript_Text_0, MSGBOX_NPC
	return


VioletCityYoungsterScript::
	msgbox VioletCityYoungsterScript_Text_0, MSGBOX_NPC
	return


VioletCityPPUp::
	finditem ITEM_PP_UP
	return


VioletCityRareCandy::
	finditem ITEM_RARE_CANDY
	return


VioletCitySign::
	msgbox VioletCitySign_Text_0, MSGBOX_SIGN
	return


VioletGymSign::
	msgbox VioletGymSign_Text_0, MSGBOX_SIGN
	return


SproutTowerSign::
	msgbox SproutTowerSign_Text_0, MSGBOX_SIGN
	return


EarlsPokemonAcademySign::
	msgbox EarlsPokemonAcademySign_Text_0, MSGBOX_SIGN
	return


VioletCityPokecenterSign::
	msgbox VioletCityPokecenterSign_Text_0, MSGBOX_SIGN
	return


VioletCityMartSign::
	msgbox VioletCityMartSign_Text_0, MSGBOX_SIGN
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

VioletCity_Text_EarlAsksIfYouBeatFalkner:
	.string "Hello!\n"
	.string "You are trainer?\p"
	.string "Battle GYM LEADER,\n"
	.string "win you did?$"

VioletCityEarlScript_FollowEarl::
	message VioletCity_Text_FollowEarl
	waitmessage
	waitbuttonpress
	closemessage
	playbgm MUS_FOLLOW_ME, FALSE
	@ TODO: follow VIOLETCITY_EARL, PLAYER (no follow in this engine yet)
	applymovement 1, VioletCityFollowEarl_MovementData
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	applymovement 1, VioletCitySpinningEarl_MovementData
	waitmovement 0
	@ TODO: stopfollow (no follow in this engine yet)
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

VioletCity_Text_FollowEarl:
	.string "Is that so? Then\n"
	.string "study shall you!\l"
	.string "Follow me!$"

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

VioletCity_Text_HereTeacherIAm:
	.string "Here, teacher I\n"
	.string "am. Good it is\l"
	.string "you study here!$"

VioletCityFinishFollowEarl_MovementData:
	walk_up
	step_end

VioletCity_Text_VeryNiceIndeed:
	.string "Ooh, la la!\n"
	.string "Very indeed nice!$"

VioletCityLassScript_Text_0:
	.string "Ghosts are rumored\n"
	.string "to appear in\l"
	.string "SPROUT TOWER.\p"
	.string "They said normal-\n"
	.string "type POKéMON moves\p"
	.string "had no effect on\n"
	.string "ghosts.$"

VioletCitySuperNerdScript_Text_0:
	.string "Hey, you're a\n"
	.string "POKéMON trainer?\p"
	.string "If you beat the\n"
	.string "GYM LEADER here,\p"
	.string "you'll be ready\n"
	.string "for prime time!$"

VioletCityGrampsScript_Text_0:
	.string "FALKNER, from the\n"
	.string "VIOLET POKéMON\p"
	.string "GYM, is a fine\n"
	.string "trainer!\p"
	.string "He inherited his\n"
	.string "father's gym and\p"
	.string "has done a great\n"
	.string "job with it.$"

VioletCityYoungsterScript_Text_0:
	.string "I saw a wiggly\n"
	.string "tree up ahead!\p"
	.string "If you touch it,\n"
	.string "it squirms and\l"
	.string "dances! Cool!$"

VioletCitySign_Text_0:
	.string "VIOLET CITY\p"
	.string "The City of\n"
	.string "Nostalgic Scents$"

VioletGymSign_Text_0:
	.string "VIOLET CITY\n"
	.string "POKéMON GYM\l"
	.string "LEADER: FALKNER\p"
	.string "The Elegant Master\n"
	.string "of Flying POKéMON$"

SproutTowerSign_Text_0:
	.string "SPROUT TOWER\p"
	.string "Experience the\n"
	.string "Way of POKéMON$"

EarlsPokemonAcademySign_Text_0:
	.string "EARL'S POKéMON\n"
	.string "ACADEMY$"

VioletCityPokecenterSign_Text_0:
	.string "Heal Your POKéMON!\n"
	.string "POKéMON CENTER$"

VioletCityMartSign_Text_0:
	.string "For All Your\n"
	.string "POKéMON Needs\p"
	.string "POKéMON MART$"
