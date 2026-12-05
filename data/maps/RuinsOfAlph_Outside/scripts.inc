RuinsOfAlph_Outside_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RuinsOfAlphOutsideScientistCallback_Callback
	.byte 0


RuinsOfAlphOutsideMysteryChamberSign::
	msgbox RuinsOfAlphOutsideMysteryChamberSign_Text_0, MSGBOX_SIGN
	return


RuinsOfAlphSign::
	msgbox RuinsOfAlphSign_Text_0, MSGBOX_SIGN
	return


RuinsOfAlphResearchCenterSign::
	msgbox RuinsOfAlphResearchCenterSign_Text_0, MSGBOX_SIGN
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
	@ TODO: readvar VAR_UNOWNCOUNT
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

RuinsOfAlphOutside_PsychicNathanSeenText:
	.string "Hmmm… This is a\n"
	.string "strange place.$"

RuinsOfAlphOutside_PsychicNathanBeatenText:
	.string "…$"

RuinsOfAlphOutside_TrainerPsychicNathan_Script::
	message RuinsOfAlphOutside_PsychicNathanAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RuinsOfAlphOutside_PsychicNathanAfterBattleText:
	.string "I like thinking\n"
	.string "here.$"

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
	@ TODO: follow RUINSOFALPHOUTSIDE_SCIENTIST, PLAYER (no follow in this engine yet)
	applymovement 2, RuinsOfAlphOutsideScientistWalkToLabMovement
	waitmovement 0
	removeobject 2
	@ TODO: stopfollow (no follow in this engine yet)
	applymovement OBJ_EVENT_ID_PLAYER, RuinsOfAlphOutsidePlayerEnterLabMovement
	waitmovement 0
	setvar VAR_SCENE_RUINS_OF_ALPH_RESEARCH_CENTER, SCENE_RUINSOFALPHRESEARCHCENTER_GET_UNOWN_DEX
	releaseall
	end

RuinsOfAlphOutsideScientistText:
	.string "Hm? That's a POKé-\n"
	.string "DEX, isn't it?\l"
	.string "May I see it?\p"
	.string "There are so many\n"
	.string "kinds of POKéMON.\p"
	.string "Hm? What's this?\p"
	.string "What is this\n"
	.string "POKéMON?\p"
	.string "It looks like the\n"
	.string "strange writing on\p"
	.string "the walls of the\n"
	.string "RUINS.\p"
	.string "If those drawings\n"
	.string "are really POKé-\l"
	.string "MON, there should\l"
	.string "be many more.\p"
	.string "I know! Let me up-\n"
	.string "grade your POKé-\l"
	.string "DEX. Follow me.$"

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

RuinsOfAlphOutsideFisherText1:
	.string "While exploring\n"
	.string "the RUINS, we\p"
	.string "suddenly noticed\n"
	.string "an odd presence.\p"
	.string "We all got scared\n"
	.string "and ran away.\p"
	.string "You should be\n"
	.string "careful too.$"

RuinsOfAlphOutsideFisherText2:
	.string "The RUINS hide a\n"
	.string "huge secret!\p"
	.string "…I think…$"

RuinsOfAlphOutsideYoungster1Script::
	lock
	faceplayer
	message RuinsOfAlphOutsideYoungster1Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RuinsOfAlphOutsideYoungster1Text:
	.string "There are many\n"
	.string "kinds of UNOWN, so\p"
	.string "we use them for\n"
	.string "our secret codes.$"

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

RuinsOfAlphOutsideYoungster2Text:
	.string "A… H… E… A… D…\n"
	.string "Hmm…\p"
	.string "What?\p"
	.string "I'm decoding this\n"
	.string "message!$"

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

RuinsOfAlphOutsideMysteryChamberSign_Text_0:
	.string "MYSTERY STONE\n"
	.string "PANEL CHAMBER$"

RuinsOfAlphSign_Text_0:
	.string "RUINS OF ALPH\n"
	.string "VISITORS WELCOME$"

RuinsOfAlphResearchCenterSign_Text_0:
	.string "RUINS OF ALPH\n"
	.string "RESEARCH CENTER\p"
	.string "THE AUTHORITY ON\n"
	.string "THE RUINS OF ALPH$"
