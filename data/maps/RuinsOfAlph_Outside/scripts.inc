RuinsOfAlph_Outside_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RuinsOfAlphOutsideScientistCallback_Callback
	.byte 0


RuinsOfAlphOutsideMysteryChamberSign::
	msgbox RuinsOfAlphOutside_Text_RuinsOfAlphOutsideMysteryChamberSignText, MSGBOX_SIGN
	return


RuinsOfAlphSign::
	msgbox RuinsOfAlphOutside_Text_RuinsOfAlphSignText, MSGBOX_SIGN
	return


RuinsOfAlphResearchCenterSign::
	msgbox RuinsOfAlphOutside_Text_RuinsOfAlphResearchCenterSignText, MSGBOX_SIGN
	return


RuinsOfAlphOutsideScientistCallback_Callback::
	goto_if_set FLAG_ENGINE_UNOWN_DEX, RuinsOfAlphOutsideScientistCallback_NoScientist_Callback
	goto_if_set FLAG_MADE_UNOWN_APPEAR_IN_RUINS, RuinsOfAlphOutsideScientistCallback_MaybeScientist_Callback
	goto RuinsOfAlphOutsideScientistCallback_NoScientist_Callback

RuinsOfAlphOutsideScientistCallback_NoScientist_Callback::
	setflag FLAG_RUINS_OF_ALPH_OUTSIDE_SCIENTIST
	setvar VAR_SCENE_RUINS_OF_ALPH_OUTSIDE, SCENE_RUINSOFALPHOUTSIDE_NOOP
	end

RuinsOfAlphOutsideScientistCallback_MaybeScientist_Callback::
	specialvar VAR_RESULT, Crystal_GetUnownCount
	compare VAR_RESULT, 2
	goto_if_gt RuinsOfAlphOutsideScientistCallback_YesScientist_Callback
	goto RuinsOfAlphOutsideScientistCallback_NoScientist_Callback

RuinsOfAlphOutsideScientistCallback_YesScientist_Callback::
	clearflag FLAG_RUINS_OF_ALPH_OUTSIDE_SCIENTIST
	setvar VAR_SCENE_RUINS_OF_ALPH_OUTSIDE, SCENE_RUINSOFALPHOUTSIDE_GET_UNOWN_DEX
	end

RuinsOfAlphOutside_TrainerPsychicNathan::
	trainerbattle_single TRAINER_PSYCHIC_NATHAN, RuinsOfAlphOutside_PsychicNathanSeenText, RuinsOfAlphOutside_PsychicNathanBeatenText
	goto RuinsOfAlphOutside_TrainerPsychicNathan_Script



RuinsOfAlphOutside_TrainerPsychicNathan_Script::
	message RuinsOfAlphOutside_PsychicNathanAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


RuinsOfAlphOutsideScientistScript::
	lock
	faceplayer
	goto RuinsOfAlphOutsideScientistSceneContinue

RuinsOfAlphOutsideScientistSceneContinue::
	message RuinsOfAlphOutsideScientistText
	waitmessage
	waitbuttonpress
	closemessage
	playbgm MUS_FOLLOW_ME, FALSE
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, OBJ_EVENT_ID_PLAYER
	special Crystal_StartFollow
	applymovement 2, RuinsOfAlphOutsideScientistWalkToLabMovement
	waitmovement 0
	removeobject 2
	special Crystal_StopFollow
	applymovement OBJ_EVENT_ID_PLAYER, RuinsOfAlphOutsidePlayerEnterLabMovement
	waitmovement 0
	setvar VAR_SCENE_RUINS_OF_ALPH_RESEARCH_CENTER, SCENE_RUINSOFALPHRESEARCHCENTER_GET_UNOWN_DEX
	call Crystal_EventScript_WarpCheck
	releaseall
	end


RuinsOfAlphOutsideScientistWalkToLabMovement:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_right
	walk_right
	walk_up
	walk_up
	step_end

RuinsOfAlphOutsidePlayerEnterLabMovement:
	walk_up
	step_end

RuinsOfAlphOutsideFisherScript::
	lock
	faceplayer
	goto_if_set FLAG_TALKED_TO_RUINS_COWARD, RuinsOfAlphOutsideFisherScript_Next
	setflag FLAG_TALKED_TO_RUINS_COWARD
	message RuinsOfAlphOutsideFisherText1
	waitmessage
	waitbuttonpress
	goto RuinsOfAlphOutsideFisherScript_Next

RuinsOfAlphOutsideFisherScript_Next::
	message RuinsOfAlphOutsideFisherText2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



RuinsOfAlphOutsideYoungster1Script::
	lock
	faceplayer
	message RuinsOfAlphOutsideYoungster1Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


RuinsOfAlphOutsideYoungster2Script::
	lock
	faceplayer
	message RuinsOfAlphOutsideYoungster2Text
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 5, DIR_NORTH
	releaseall
	end


RuinsOfAlphOutsideScientistScene1::
	lockall
	turnobject 2, DIR_NORTH
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	goto RuinsOfAlphOutsideScientistSceneContinue

RuinsOfAlphOutsideScientistScene2::
	lockall
	turnobject 2, DIR_WEST
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	goto RuinsOfAlphOutsideScientistSceneContinue
