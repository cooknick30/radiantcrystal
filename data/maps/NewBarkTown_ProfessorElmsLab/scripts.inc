NewBarkTown_ProfessorElmsLab_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ElmsLabMoveElmCallback_Callback
	map_script MAP_SCRIPT_ON_FRAME_TABLE, NewBarkTown_ProfessorElmsLab_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

NewBarkTown_ProfessorElmsLab_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_ELMS_LAB, SCENE_ELMSLAB_MEET_ELM, ElmsLabMeetElmScene
	.2byte 0


ElmsLabTravelTip1::
	msgbox ElmsLabTravelTip1_Text_0, MSGBOX_SIGN
	return


ElmsLabTravelTip2::
	msgbox ElmsLabTravelTip2_Text_0, MSGBOX_SIGN
	return


ElmsLabTravelTip3::
	msgbox ElmsLabTravelTip3_Text_0, MSGBOX_SIGN
	return


ElmsLabTravelTip4::
	msgbox ElmsLabTravelTip4_Text_0, MSGBOX_SIGN
	return


ElmsLabTrashcan::
	msgbox ElmsLabTrashcan_Text_0, MSGBOX_SIGN
	return


ElmsLabPC::
	msgbox ElmsLabPC_Text_0, MSGBOX_SIGN
	return


ElmsLabMeetElmScene::
	lockall
	goto ElmsLabWalkUpToElmScript

ElmsLabWalkUpToElmScript::
	applymovement OBJ_EVENT_ID_PLAYER, ElmsLab_WalkUpToElmMovement
	waitmovement 0
	applymovement 1, Crystal_Movement_EmoteShock
	waitmovement 0
	turnobject 1, DIR_EAST
	message ElmsLab_ElmText_Intro
	waitmessage
	goto ElmsLabWalkUpToElmScript_MustSayYes

ElmsLab_WalkUpToElmMovement:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	face_left
	step_end

ElmsLab_ElmText_Intro:
	.string "ELM: {PLAYER}!\n"
	.string "There you are!\p"
	.string "I needed to ask\n"
	.string "you a favor.\p"
	.string "I'm conducting new\n"
	.string "POKéMON research\p"
	.string "right now. I was\n"
	.string "wondering if you\p"
	.string "could help me with\n"
	.string "it, {PLAYER}.\p"
	.string "You see…\p"
	.string "I'm writing a\n"
	.string "paper that I want\p"
	.string "to present at a\n"
	.string "conference.\p"
	.string "But there are some\n"
	.string "things I don't\p"
	.string "quite understand\n"
	.string "yet.\p"
	.string "So!\p"
	.string "I'd like you to\n"
	.string "raise a POKéMON\p"
	.string "that I recently\n"
	.string "caught.$"

ElmsLabWalkUpToElmScript_MustSayYes::
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_ne ElmsLabWalkUpToElmScript_ElmGetsEmail
	message ElmsLab_ElmText_Refused
	waitmessage
	goto ElmsLabWalkUpToElmScript_MustSayYes

ElmsLabWalkUpToElmScript_ElmGetsEmail::
	message ElmsLab_ElmText_Accepted
	waitmessage
	waitbuttonpress
	message ElmsLab_ElmText_ResearchAmbitions
	waitmessage
	waitbuttonpress
	closemessage
	playse SE_SELECT
	delay 60
	applymovement 1, Crystal_Movement_EmoteShock
	waitmovement 0
	turnobject 1, DIR_SOUTH
	message ElmsLab_ElmText_GotAnEmail
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 1, DIR_EAST
	message ElmsLab_ElmText_MissionFromMrPokemon
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 1, ElmsLab_ElmToDefaultPositionMovement1
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	applymovement 1, ElmsLab_ElmToDefaultPositionMovement2
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	message ElmsLab_ElmText_ChooseAPokemon
	waitmessage
	waitbuttonpress
	setvar VAR_SCENE_ELMS_LAB, SCENE_ELMSLAB_CANT_LEAVE
	closemessage
	releaseall
	end

ElmsLab_ElmText_Refused:
	.string "But… Please, I\n"
	.string "need your help!$"

ElmsLab_ElmText_Accepted:
	.string "Thanks, {PLAYER}!\p"
	.string "You're a great\n"
	.string "help!$"

ElmsLab_ElmText_ResearchAmbitions:
	.string "When I announce my\n"
	.string "findings, I'm sure\p"
	.string "we'll delve a bit\n"
	.string "deeper into the\p"
	.string "many mysteries of\n"
	.string "POKéMON.\p"
	.string "You can count on\n"
	.string "it!$"

ElmsLab_ElmText_GotAnEmail:
	.string "Oh, hey! I got an\n"
	.string "e-mail!\p"
	.string "………………\n"
	.string "Hm… Uh-huh…\p"
	.string "Okay…$"

ElmsLab_ElmText_MissionFromMrPokemon:
	.string "Hey, listen.\p"
	.string "I have an acquain-\n"
	.string "tance called MR.\l"
	.string "POKéMON.\p"
	.string "He keeps finding\n"
	.string "weird things and\p"
	.string "raving about his\n"
	.string "discoveries.\p"
	.string "Anyway, I just got\n"
	.string "an e-mail from him\p"
	.string "saying that this\n"
	.string "time it's real.\p"
	.string "It is intriguing,\n"
	.string "but we're busy\p"
	.string "with our POKéMON\n"
	.string "research…\p"
	.string "Wait!\p"
	.string "I know!\p"
	.string "{PLAYER}, can you\n"
	.string "go in our place?$"

ElmsLab_ElmToDefaultPositionMovement1:
	walk_up
	step_end

ElmsLab_ElmToDefaultPositionMovement2:
	walk_right
	walk_right
	walk_up
	face_down
	step_end

ElmsLab_ElmText_ChooseAPokemon:
	.string "I want you to\n"
	.string "raise one of the\p"
	.string "POKéMON contained\n"
	.string "in these BALLS.\p"
	.string "You'll be that\n"
	.string "POKéMON's first\l"
	.string "partner, {PLAYER}!\p"
	.string "Go on. Pick one!$"

ElmsLabMoveElmCallback_Callback::
	copyvar VAR_RESULT, VAR_SCENE_ELMS_LAB
	compare VAR_RESULT, FALSE
	goto_if_ne ElmsLabMoveElmCallback_Skip_Callback
	setobjectxyperm 1, 3, 4
	goto ElmsLabMoveElmCallback_Skip_Callback

ElmsLabMoveElmCallback_Skip_Callback::
	end

ElmsLab_ProfElmScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_SS_TICKET_FROM_ELM, ElmsLab_ElmCheckMasterBall
	goto_if_set FLAG_BEAT_ELITE_FOUR, ElmsLab_ElmGiveTicketScript
	goto ElmsLab_ElmCheckMasterBall

ElmsLab_ElmCheckMasterBall::
	goto_if_set FLAG_GOT_MASTER_BALL_FROM_ELM, ElmsLab_ElmCheckEverstone
	goto_if_set FLAG_BADGE08_GET, ElmsLab_ElmGiveMasterBallScript
	goto ElmsLab_ElmCheckEverstone

ElmsLab_ElmGiveTicketScript::
	message ElmsLab_ElmGiveTicketText1
	waitmessage
	waitbuttonpress
	giveitem ITEM_SS_TICKET, 1
	setflag FLAG_GOT_SS_TICKET_FROM_ELM
	message ElmsLab_ElmGiveTicketText2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ElmsLab_ElmCheckEverstone::
	goto_if_set FLAG_GOT_EVERSTONE_FROM_ELM, ElmsLab_ElmScript_CallYou
	goto_if_set FLAG_SHOWED_TOGEPI_TO_ELM, ElmsLab_ElmGiveEverstoneScript
	goto_if_unset FLAG_TOLD_ELM_ABOUT_TOGEPI_OVER_THE_PHONE, ElmsLab_ElmCheckTogepiEgg
	setvar VAR_RESULT, 175
	@ TODO: special FindPartyMonThatSpeciesYourTrainerID
	compare VAR_RESULT, FALSE
	goto_if_ne ElmsLab_ShowElmTogepiScript
	setvar VAR_RESULT, 176
	@ TODO: special FindPartyMonThatSpeciesYourTrainerID
	compare VAR_RESULT, FALSE
	goto_if_ne ElmsLab_ShowElmTogepiScript
	message ElmsLab_ElmThoughtEggHatchedText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ElmsLab_ElmGiveMasterBallScript::
	message ElmsLab_ElmGiveMasterBallText1
	waitmessage
	waitbuttonpress
	giveitem ITEM_MASTER_BALL, 1
	compare VAR_RESULT, FALSE
	goto_if_eq ElmsLab_ElmGiveMasterBallScript_notdone
	setflag FLAG_GOT_MASTER_BALL_FROM_ELM
	message ElmsLab_ElmGiveMasterBallText2
	waitmessage
	waitbuttonpress
	goto ElmsLab_ElmGiveMasterBallScript_notdone

ElmsLab_ElmGiveTicketText1:
	.string "ELM: {PLAYER}!\n"
	.string "There you are!\p"
	.string "I called because I\n"
	.string "have something for\l"
	.string "you.\p"
	.string "See? It's an\n"
	.string "S.S.TICKET.\p"
	.string "Now you can catch\n"
	.string "POKéMON in KANTO.$"

ElmsLab_ElmGiveTicketText2:
	.string "The ship departs\n"
	.string "from OLIVINE CITY.\p"
	.string "But you knew that\n"
	.string "already, {PLAYER}.\p"
	.string "After all, you've\n"
	.string "traveled all over\l"
	.string "with your POKéMON.\p"
	.string "Give my regards to\n"
	.string "PROF.OAK in KANTO!$"

ElmsLab_ElmScript_CallYou::
	message ElmsLab_ElmText_CallYou
	waitmessage
	waitbuttonpress
	goto ElmsLab_ElmScript_NoRoomForEverstone

ElmsLab_ElmGiveEverstoneScript::
	message ElmsLab_ElmGiveEverstoneText1
	waitmessage
	waitbuttonpress
	giveitem ITEM_EVERSTONE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq ElmsLab_ElmScript_NoRoomForEverstone
	message ElmsLab_ElmGiveEverstoneText2
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_GOT_EVERSTONE_FROM_ELM
	releaseall
	end

ElmsLab_ElmCheckTogepiEgg::
	goto_if_unset FLAG_GOT_TOGEPI_EGG_FROM_ELMS_AIDE, ElmsLab_ElmCheckGotEggAgain
	goto_if_set FLAG_TOGEPI_HATCHED, ElmsLab_ElmEggHatchedScript
	goto ElmsLab_ElmCheckGotEggAgain

ElmsLab_ShowElmTogepiScript::
	message ElmsLab_ShowElmTogepiText1
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 1, Crystal_Movement_EmoteShock
	waitmovement 0
	setflag FLAG_SHOWED_TOGEPI_TO_ELM
	message ElmsLab_ShowElmTogepiText2
	waitmessage
	waitbuttonpress
	message ElmsLab_ShowElmTogepiText3
	waitmessage
	waitbuttonpress
	goto ElmsLab_ElmGiveEverstoneScript

ElmsLab_ElmThoughtEggHatchedText:
	.string "{PLAYER}? I thought\n"
	.string "the EGG hatched.\p"
	.string "Where is the\n"
	.string "POKéMON?$"

ElmsLab_ElmGiveMasterBallText1:
	.string "ELM: Hi, {PLAYER}!\n"
	.string "Thanks to you, my\p"
	.string "research is going\n"
	.string "great!\p"
	.string "Take this as a\n"
	.string "token of my\l"
	.string "appreciation.$"

ElmsLab_ElmGiveMasterBallScript_notdone::
	closemessage
	releaseall
	end

ElmsLab_ElmGiveMasterBallText2:
	.string "The MASTER BALL is\n"
	.string "the best!\p"
	.string "It's the ultimate\n"
	.string "BALL! It'll catch\p"
	.string "any POKéMON with-\n"
	.string "out fail.\p"
	.string "It's given only to\n"
	.string "recognized POKéMON\l"
	.string "researchers.\p"
	.string "I think you can\n"
	.string "make much better\p"
	.string "use of it than I\n"
	.string "can, {PLAYER}!$"

ElmsLab_ElmText_CallYou:
	.string "ELM: {PLAYER}, I'll\n"
	.string "call you if any-\l"
	.string "thing comes up.$"

ElmsLab_ElmScript_NoRoomForEverstone::
	closemessage
	releaseall
	end

ElmsLab_ElmGiveEverstoneText1:
	.string "Thanks, {PLAYER}!\n"
	.string "You're helping\p"
	.string "unravel POKéMON\n"
	.string "mysteries for us!\p"
	.string "I want you to have\n"
	.string "this as a token of\l"
	.string "our appreciation.$"

ElmsLab_ElmGiveEverstoneText2:
	.string "That's an\n"
	.string "EVERSTONE.\p"
	.string "Some species of\n"
	.string "POKéMON evolve\p"
	.string "when they grow to\n"
	.string "certain levels.\p"
	.string "A POKéMON holding\n"
	.string "the EVERSTONE\l"
	.string "won't evolve.\p"
	.string "Give it to a POKé-\n"
	.string "MON you don't want\l"
	.string "to evolve.$"

ElmsLab_ElmCheckGotEggAgain::
	goto_if_set FLAG_GOT_TOGEPI_EGG_FROM_ELMS_AIDE, ElmsLab_ElmWaitingEggHatchScript
	goto_if_set FLAG_BADGE01_GET, ElmsLab_ElmAideHasEggScript
	goto_if_set FLAG_GAVE_MYSTERY_EGG_TO_ELM, ElmsLab_ElmStudyingEggScript
	goto_if_set FLAG_GOT_MYSTERY_EGG_FROM_MR_POKEMON, ElmsLab_ElmAfterTheftScript
	goto_if_set FLAG_GOT_A_POKEMON_FROM_ELM, ElmsLab_ElmDescribesMrPokemonScript
	message ElmsLab_ElmText_LetYourMonBattleIt
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ElmsLab_ElmEggHatchedScript::
	setvar VAR_RESULT, 175
	@ TODO: special FindPartyMonThatSpeciesYourTrainerID
	compare VAR_RESULT, FALSE
	goto_if_ne ElmsLab_ShowElmTogepiScript
	setvar VAR_RESULT, 176
	@ TODO: special FindPartyMonThatSpeciesYourTrainerID
	compare VAR_RESULT, FALSE
	goto_if_ne ElmsLab_ShowElmTogepiScript
	goto ElmsLab_ElmCheckGotEggAgain

ElmsLab_ShowElmTogepiText1:
	.string "ELM: {PLAYER}, you\n"
	.string "look great!$"

ElmsLab_ShowElmTogepiText2:
	.string "What?\n"
	.string "That POKéMON!?!$"

ElmsLab_ShowElmTogepiText3:
	.string "The EGG hatched!\n"
	.string "So, POKéMON are\l"
	.string "born from EGGS…\p"
	.string "No, perhaps not\n"
	.string "all POKéMON are.\p"
	.string "Wow, there's still\n"
	.string "a lot of research\l"
	.string "to be done.$"

ElmsLab_ElmWaitingEggHatchScript::
	message ElmsLab_ElmWaitingEggHatchText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ElmsLab_ElmAideHasEggScript::
	message ElmsLab_ElmAideHasEggText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ElmsLab_ElmStudyingEggScript::
	message ElmsLab_ElmStudyingEggText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ElmsLab_ElmAfterTheftScript::
	message ElmsLab_ElmAfterTheftText1
	waitmessage
	checkitem ITEM_MYSTERY_EGG, 1
	compare VAR_RESULT, FALSE
	goto_if_eq ElmsLab_ElmAfterTheftDoneScript
	waitbuttonpress
	message ElmsLab_ElmAfterTheftText2
	waitmessage
	waitbuttonpress
	removeitem ITEM_MYSTERY_EGG, 1
	call ElmsLab_ElmJumpBackScript1_Call
	message ElmsLab_ElmAfterTheftText3
	waitmessage
	waitbuttonpress
	call ElmsLab_ElmJumpBackScript2_Call
	message ElmsLab_ElmAfterTheftText4
	waitmessage
	waitbuttonpress
	message ElmsLab_ElmAfterTheftText5
	waitmessage
	waitbuttonpress
	setflag FLAG_GAVE_MYSTERY_EGG_TO_ELM
	setflag FLAG_ENGINE_MOBILE_SYSTEM
	setvar VAR_SCENE_ROUTE_29, SCENE_ROUTE29_CATCH_TUTORIAL
	clearflag FLAG_ROUTE_30_YOUNGSTER_JOEY
	setflag FLAG_ROUTE_30_BATTLE
	message ElmsLab_ElmAfterTheftText6
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_SCENE_ELMS_LAB, SCENE_ELMSLAB_AIDE_GIVES_POKE_BALLS
	releaseall
	end

ElmsLab_ElmDescribesMrPokemonScript::
	message ElmsLab_ElmDescribesMrPokemonText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ElmsLab_ElmText_LetYourMonBattleIt:
	.string "If a wild POKéMON\n"
	.string "appears, let your\l"
	.string "POKéMON battle it!$"

ElmsLab_ElmWaitingEggHatchText:
	.string "ELM: Hey, has that\n"
	.string "EGG changed any?$"

ElmsLab_ElmAideHasEggText:
	.string "ELM: {PLAYER}?\n"
	.string "Didn't you meet my\l"
	.string "assistant?\p"
	.string "He should have met\n"
	.string "you with the EGG\p"
	.string "at VIOLET CITY's\n"
	.string "POKéMON CENTER.\p"
	.string "You must have just\n"
	.string "missed him. Try to\l"
	.string "catch him there.$"

ElmsLab_ElmStudyingEggText:
	.string "ELM: Don't give\n"
	.string "up! I'll call if\p"
	.string "I learn anything\n"
	.string "about that EGG!$"

ElmsLab_ElmAfterTheftText1:
	.string "ELM: {PLAYER}, this\n"
	.string "is terrible…\p"
	.string "Oh, yes, what was\n"
	.string "MR.POKéMON's big\l"
	.string "discovery?$"

ElmsLab_ElmAfterTheftDoneScript::
	waitbuttonpress
	closemessage
	releaseall
	end

ElmsLab_ElmAfterTheftText2:
	.string "{PLAYER} handed\n"
	.string "the MYSTERY EGG to\l"
	.string "PROF.ELM.$"

ElmsLab_ElmJumpBackScript1_Call::
	closemessage
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 0
	goto_if_eq ElmsLab_ElmJumpDownScript_Call
	compare VAR_RESULT, 1
	goto_if_eq ElmsLab_ElmJumpUpScript_Call
	compare VAR_RESULT, 2
	goto_if_eq ElmsLab_ElmJumpLeftScript_Call
	compare VAR_RESULT, 3
	goto_if_eq ElmsLab_ElmJumpRightScript_Call
	return

ElmsLab_ElmAfterTheftText3:
	.string "ELM: This?$"

ElmsLab_ElmJumpBackScript2_Call::
	closemessage
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 0
	goto_if_eq ElmsLab_ElmJumpUpScript_Call
	compare VAR_RESULT, 1
	goto_if_eq ElmsLab_ElmJumpDownScript_Call
	compare VAR_RESULT, 2
	goto_if_eq ElmsLab_ElmJumpRightScript_Call
	compare VAR_RESULT, 3
	goto_if_eq ElmsLab_ElmJumpLeftScript_Call
	return

ElmsLab_ElmAfterTheftText4:
	.string "But… Is it a\n"
	.string "POKéMON EGG?\p"
	.string "If it is, it is a\n"
	.string "great discovery!$"

ElmsLab_ElmAfterTheftText5:
	.string "ELM: What?!?\p"
	.string "PROF.OAK gave you\n"
	.string "a POKéDEX?\p"
	.string "{PLAYER}, is that\n"
	.string "true? Th-that's\l"
	.string "incredible!\p"
	.string "He is superb at\n"
	.string "seeing the poten-\l"
	.string "tial of people as\l"
	.string "trainers.\p"
	.string "Wow, {PLAYER}. You\n"
	.string "may have what it\p"
	.string "takes to become\n"
	.string "the CHAMPION.\p"
	.string "You seem to be\n"
	.string "getting on great\l"
	.string "with POKéMON too.\p"
	.string "You should take\n"
	.string "the POKéMON GYM\l"
	.string "challenge.\p"
	.string "The closest GYM\n"
	.string "would be the one\l"
	.string "in VIOLET CITY.$"

ElmsLab_ElmAfterTheftText6:
	.string "…{PLAYER}. The\n"
	.string "road to the\p"
	.string "championship will\n"
	.string "be a long one.\p"
	.string "Before you leave,\n"
	.string "make sure that you\l"
	.string "talk to your mom.$"

ElmsLab_ElmDescribesMrPokemonText:
	.string "MR.POKéMON goes\n"
	.string "everywhere and\l"
	.string "finds rarities.\p"
	.string "Too bad they're\n"
	.string "just rare and\l"
	.string "not very useful…$"

ElmsLab_ElmJumpDownScript_Call::
	applymovement 1, ElmsLab_ElmJumpDownMovement
	waitmovement 0
	return

ElmsLab_ElmJumpUpScript_Call::
	applymovement 1, ElmsLab_ElmJumpUpMovement
	waitmovement 0
	return

ElmsLab_ElmJumpLeftScript_Call::
	applymovement 1, ElmsLab_ElmJumpLeftMovement
	waitmovement 0
	return

ElmsLab_ElmJumpRightScript_Call::
	applymovement 1, ElmsLab_ElmJumpRightMovement
	waitmovement 0
	return

ElmsLab_ElmJumpDownMovement:
	lock_facing_direction
	walk_fast_down
	unlock_facing_direction
	step_end

ElmsLab_ElmJumpUpMovement:
	lock_facing_direction
	walk_fast_up
	unlock_facing_direction
	step_end

ElmsLab_ElmJumpLeftMovement:
	lock_facing_direction
	walk_fast_left
	unlock_facing_direction
	step_end

ElmsLab_ElmJumpRightMovement:
	lock_facing_direction
	walk_fast_right
	unlock_facing_direction
	step_end

ElmsLab_ElmsAideScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_TOGEPI_EGG_FROM_ELMS_AIDE, ElmsLab_AideScript_AfterTheft
	goto_if_set FLAG_GAVE_MYSTERY_EGG_TO_ELM, ElmsLab_AideScript_ExplainBalls
	goto_if_set FLAG_GOT_MYSTERY_EGG_FROM_MR_POKEMON, ElmsLab_AideScript_TheftTestimony
	message ElmsLab_AideText_AlwaysBusy
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ElmsLab_AideScript_AfterTheft::
	message ElmsLab_AideText_AfterTheft
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ElmsLab_AideScript_ExplainBalls::
	message ElmsLab_AideText_ExplainBalls
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ElmsLab_AideScript_TheftTestimony::
	message ElmsLab_AideText_TheftTestimony
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ElmsLab_AideText_AlwaysBusy:
	.string "There are only two\n"
	.string "of us, so we're\l"
	.string "always busy.$"

ElmsLab_AideText_AfterTheft:
	.string "…sigh… That\n"
	.string "stolen POKéMON.\p"
	.string "I wonder how it's\n"
	.string "doing.\p"
	.string "They say a POKéMON\n"
	.string "raised by a bad\p"
	.string "person turns bad\n"
	.string "itself.$"

ElmsLab_AideText_ExplainBalls:
	.string "To add to your\n"
	.string "POKéDEX, you have\l"
	.string "to catch POKéMON.\p"
	.string "Throw POKé BALLS\n"
	.string "at wild POKéMON\l"
	.string "to get them.$"

ElmsLab_AideText_TheftTestimony:
	.string "There was a loud\n"
	.string "noise outside…\p"
	.string "When we went to\n"
	.string "look, someone\l"
	.string "stole a POKéMON.\p"
	.string "It's unbelievable\n"
	.string "that anyone would\l"
	.string "do that!\p"
	.string "…sigh… That\n"
	.string "stolen POKéMON.\p"
	.string "I wonder how it's\n"
	.string "doing.\p"
	.string "They say a POKéMON\n"
	.string "raised by a bad\p"
	.string "person turns bad\n"
	.string "itself.$"

ElmsLab_CyndaquilPokeBallScript::
	lock
	goto_if_set FLAG_GOT_A_POKEMON_FROM_ELM, ElmsLab_LookAtElmPokeBallScript
	turnobject 1, DIR_SOUTH
	@ TODO: pokepic CYNDAQUIL
	playmoncry SPECIES_CYNDAQUIL, 0
	waitbuttonpress
	message ElmsLab_TakeCyndaquilText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq ElmsLab_DidntChooseStarterScript
	removeobject 3
	setvar VAR_STARTER_MON, 2
	message ElmsLab_ChoseStarterText
	waitmessage
	waitbuttonpress
	waitmoncry
	bufferspeciesname 0, SPECIES_CYNDAQUIL
	message ElmsLab_ReceivedStarterText
	waitmessage
	playfanfare MUS_CAUGHT
	waitfanfare
	waitbuttonpress
	givemon SPECIES_CYNDAQUIL, 5, ITEM_BERRY
	call Crystal_EventScript_GivePokeResult
	closemessage
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 3
	goto_if_eq ElmsLab_ElmDirectionsScript
	applymovement OBJ_EVENT_ID_PLAYER, ElmsLab_AfterCyndaquilMovement
	waitmovement 0
	goto ElmsLab_ElmDirectionsScript

ElmsLab_LookAtElmPokeBallScript::
	message ElmsLab_ElmPokeBallText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ElmsLab_TakeCyndaquilText:
	.string "ELM: You'll take\n"
	.string "CYNDAQUIL, the\l"
	.string "fire POKéMON?$"

ElmsLab_DidntChooseStarterScript::
	message ElmsLab_DidntChooseStarterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ElmsLab_ChoseStarterText:
	.string "ELM: I think\n"
	.string "that's a great\l"
	.string "POKéMON too!$"

ElmsLab_ReceivedStarterText:
	.string "{PLAYER} received\n"
	.string "{STR_VAR_1}!$"

ElmsLab_ElmDirectionsScript::
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	message ElmsLab_ElmDirectionsText1
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_PHONE_CARD_ELM
	message ElmsLab_GotElmsNumberText
	waitmessage
	playfanfare MUS_REGISTER_PHONE
	waitfanfare
	waitbuttonpress
	closemessage
	turnobject 1, DIR_WEST
	message ElmsLab_ElmDirectionsText2
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 1, DIR_SOUTH
	message ElmsLab_ElmDirectionsText3
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_GOT_A_POKEMON_FROM_ELM
	setflag FLAG_RIVAL_CHERRYGROVE_CITY
	setvar VAR_SCENE_ELMS_LAB, SCENE_ELMSLAB_AIDE_GIVES_POTION
	setvar VAR_SCENE_NEW_BARK_TOWN, SCENE_NEWBARKTOWN_NOOP
	releaseall
	end

ElmsLab_AfterCyndaquilMovement:
	walk_left
	walk_up
	face_up
	step_end

ElmsLab_ElmPokeBallText:
	.string "It contains a\n"
	.string "POKéMON caught by\l"
	.string "PROF.ELM.$"

ElmsLab_DidntChooseStarterText:
	.string "ELM: Think it over\n"
	.string "carefully.\p"
	.string "Your partner is\n"
	.string "important.$"

ElmsLab_ElmDirectionsText1:
	.string "MR.POKéMON lives a\n"
	.string "little bit beyond\p"
	.string "CHERRYGROVE, the\n"
	.string "next city over.\p"
	.string "It's almost a\n"
	.string "direct route\p"
	.string "there, so you\n"
	.string "can't miss it.\p"
	.string "But just in case,\n"
	.string "here's my phone\p"
	.string "number. Call me if\n"
	.string "anything comes up!$"

ElmsLab_GotElmsNumberText:
	.string "{PLAYER} got ELM's\n"
	.string "phone number.$"

ElmsLab_ElmDirectionsText2:
	.string "If your POKéMON is\n"
	.string "hurt, you should\p"
	.string "heal it with this\n"
	.string "machine.\p"
	.string "Feel free to use\n"
	.string "it anytime.$"

ElmsLab_ElmDirectionsText3:
	.string "{PLAYER}, I'm\n"
	.string "counting on you!$"

ElmsLab_TotodilePokeBallScript::
	lock
	goto_if_set FLAG_GOT_A_POKEMON_FROM_ELM, ElmsLab_LookAtElmPokeBallScript
	turnobject 1, DIR_SOUTH
	@ TODO: pokepic TOTODILE
	playmoncry SPECIES_TOTODILE, 0
	waitbuttonpress
	message ElmsLab_TakeTotodileText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq ElmsLab_DidntChooseStarterScript
	removeobject 4
	setvar VAR_STARTER_MON, 1
	message ElmsLab_ChoseStarterText
	waitmessage
	waitbuttonpress
	waitmoncry
	bufferspeciesname 0, SPECIES_TOTODILE
	message ElmsLab_ReceivedStarterText
	waitmessage
	playfanfare MUS_CAUGHT
	waitfanfare
	waitbuttonpress
	givemon SPECIES_TOTODILE, 5, ITEM_BERRY
	call Crystal_EventScript_GivePokeResult
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, ElmsLab_AfterTotodileMovement
	waitmovement 0
	goto ElmsLab_ElmDirectionsScript

ElmsLab_TakeTotodileText:
	.string "ELM: Do you want\n"
	.string "TOTODILE, the\l"
	.string "water POKéMON?$"

ElmsLab_AfterTotodileMovement:
	walk_left
	walk_left
	walk_up
	face_up
	step_end

ElmsLab_ChikoritaPokeBallScript::
	lock
	goto_if_set FLAG_GOT_A_POKEMON_FROM_ELM, ElmsLab_LookAtElmPokeBallScript
	turnobject 1, DIR_SOUTH
	@ TODO: pokepic CHIKORITA
	playmoncry SPECIES_CHIKORITA, 0
	waitbuttonpress
	message ElmsLab_TakeChikoritaText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq ElmsLab_DidntChooseStarterScript
	removeobject 5
	setvar VAR_STARTER_MON, 0
	message ElmsLab_ChoseStarterText
	waitmessage
	waitbuttonpress
	waitmoncry
	bufferspeciesname 0, SPECIES_CHIKORITA
	message ElmsLab_ReceivedStarterText
	waitmessage
	playfanfare MUS_CAUGHT
	waitfanfare
	waitbuttonpress
	givemon SPECIES_CHIKORITA, 5, ITEM_BERRY
	call Crystal_EventScript_GivePokeResult
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, ElmsLab_AfterChikoritaMovement
	waitmovement 0
	goto ElmsLab_ElmDirectionsScript

ElmsLab_TakeChikoritaText:
	.string "ELM: So, you like\n"
	.string "CHIKORITA, the\l"
	.string "grass POKéMON?$"

ElmsLab_AfterChikoritaMovement:
	walk_left
	walk_left
	walk_left
	walk_up
	face_up
	step_end

ElmsLab_CopScript::
	lock
	turnobject 6, DIR_WEST
	message ElmsLabOfficerText1
	waitmessage
	waitbuttonpress
	@ TODO: special NameRival
	message ElmsLabOfficerText2
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 6, ElmsLab_OfficerLeavesMovement
	waitmovement 0
	removeobject 6
	setvar VAR_SCENE_ELMS_LAB, SCENE_ELMSLAB_NOOP
	releaseall
	end

ElmsLabOfficerText1:
	.string "I heard a POKéMON\n"
	.string "was stolen here…\p"
	.string "I was just getting\n"
	.string "some information\l"
	.string "from PROF.ELM.\p"
	.string "Apparently, it was\n"
	.string "a young male with\l"
	.string "long, red hair…\p"
	.string "What?\p"
	.string "You battled a\n"
	.string "trainer like that?\p"
	.string "Did you happen to\n"
	.string "get his name?$"

ElmsLabOfficerText2:
	.string "OK! So {RIVAL}\n"
	.string "was his name.\p"
	.string "Thanks for helping\n"
	.string "my investigation!$"

ElmsLab_OfficerLeavesMovement:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

ElmsLab_LabTryToLeaveScript::
	lockall
	turnobject 1, DIR_SOUTH
	message ElmsLab_LabWhereGoingText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, ElmsLab_CantLeaveMovement
	waitmovement 0
	releaseall
	end

ElmsLab_LabWhereGoingText:
	.string "ELM: Wait! Where\n"
	.string "are you going?$"

ElmsLab_CantLeaveMovement:
	walk_up
	step_end

ElmsLab_MeetCopScript::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, ElmsLab_MeetCopScript_WalkUp
	waitmovement 0
	goto ElmsLab_CopScript

ElmsLab_MeetCopScript_WalkUp:
	walk_up
	walk_up
	face_right
	step_end

ElmsLab_MeetCopScript2::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, ElmsLab_MeetCopScript2_StepLeft
	waitmovement 0
	goto ElmsLab_MeetCopScript

ElmsLab_MeetCopScript2_StepLeft:
	walk_left
	step_end

ElmsLab_AideScript_WalkPotion1::
	lockall
	applymovement 2, ElmsLab_AideWalksRight1
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	call ElmsLab_AideScript_GivePotion_Call
	applymovement 2, ElmsLab_AideWalksLeft1
	waitmovement 0
	releaseall
	end

ElmsLab_AideWalksRight1:
	walk_right
	walk_right
	face_up
	step_end

ElmsLab_AideScript_GivePotion_Call::
	message ElmsLab_AideText_GiveYouPotion
	waitmessage
	waitbuttonpress
	giveitem ITEM_POTION, 1
	message ElmsLab_AideText_AlwaysBusy
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_SCENE_ELMS_LAB, SCENE_ELMSLAB_NOOP
	return

ElmsLab_AideWalksLeft1:
	walk_left
	walk_left
	face_down
	step_end

ElmsLab_AideText_GiveYouPotion:
	.string "{PLAYER}, I want\n"
	.string "you to have this\l"
	.string "for your errand.$"

ElmsLab_AideScript_WalkPotion2::
	lockall
	applymovement 2, ElmsLab_AideWalksRight2
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	call ElmsLab_AideScript_GivePotion_Call
	applymovement 2, ElmsLab_AideWalksLeft2
	waitmovement 0
	releaseall
	end

ElmsLab_AideWalksRight2:
	walk_right
	walk_right
	walk_right
	face_up
	step_end

ElmsLab_AideWalksLeft2:
	walk_left
	walk_left
	walk_left
	face_down
	step_end

ElmsLab_AideScript_WalkBalls1::
	lockall
	applymovement 2, ElmsLab_AideWalksRight1
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	call ElmsLab_AideScript_GiveYouBalls_Call
	applymovement 2, ElmsLab_AideWalksLeft1
	waitmovement 0
	releaseall
	end

ElmsLab_AideScript_GiveYouBalls_Call::
	message ElmsLab_AideText_GiveYouBalls
	waitmessage
	waitbuttonpress
	bufferitemname 1, ITEM_POKE_BALL
	call ElmsLab_AideScript_ReceiveTheBalls_Call
	additem ITEM_POKE_BALL, 5
	message ElmsLab_AideText_ExplainBalls
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_SCENE_ELMS_LAB, SCENE_ELMSLAB_NOOP
	return

ElmsLab_AideText_GiveYouBalls:
	.string "{PLAYER}!\p"
	.string "Use these on your\n"
	.string "POKéDEX quest!$"

ElmsLab_AideScript_ReceiveTheBalls_Call::
	goto Crystal_Std_ReceiveItemScript_Call

ElmsLab_AideScript_WalkBalls2::
	lockall
	applymovement 2, ElmsLab_AideWalksRight2
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	call ElmsLab_AideScript_GiveYouBalls_Call
	applymovement 2, ElmsLab_AideWalksLeft2
	waitmovement 0
	releaseall
	end

ElmsLabHealingMachine::
	lockall
	goto_if_set FLAG_GOT_A_POKEMON_FROM_ELM, ElmsLabHealingMachine_CanHeal
	message ElmsLabHealingMachineText1
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ElmsLabHealingMachine_CanHeal::
	message ElmsLabHealingMachineText2
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_ne ElmsLabHealingMachine_HealParty
	closemessage
	releaseall
	end

ElmsLabHealingMachineText1:
	.string "I wonder what this\n"
	.string "does?$"

ElmsLabHealingMachineText2:
	.string "Would you like to\n"
	.string "heal your POKéMON?$"

ElmsLabHealingMachine_HealParty::
	@ TODO: special StubbedTrainerRankings_Healings
	special HealPlayerParty
	playbgm MUS_NONE, FALSE
	setvar VAR_RESULT, 1
	@ TODO: special HealMachineAnim
	delay 60
	fadedefaultbgm
	closemessage
	releaseall
	end

ElmsLabBookshelf::
	lockall
	goto Crystal_Std_DifficultBookshelfScript

ElmsLabWindow::
	lockall
	goto_if_set FLAG_VISITED_VIOLET_CITY, ElmsLabWindow_Normal
	goto_if_set FLAG_ELM_CALLED_ABOUT_STOLEN_POKEMON, ElmsLabWindow_BreakIn
	goto ElmsLabWindow_Normal

ElmsLabWindow_Normal::
	message ElmsLabWindowText1
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ElmsLabWindow_BreakIn::
	message ElmsLabWindowText2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ElmsLabWindowText1:
	.string "The window's open.\p"
	.string "A pleasant breeze\n"
	.string "is blowing in.$"

ElmsLabWindowText2:
	.string "He broke in\n"
	.string "through here!$"

ElmsLabTravelTip1_Text_0:
	.string "{PLAYER} opened a\n"
	.string "book.\p"
	.string "Travel Tip 1:\p"
	.string "Press START to\n"
	.string "open the MENU.$"

ElmsLabTravelTip2_Text_0:
	.string "{PLAYER} opened a\n"
	.string "book.\p"
	.string "Travel Tip 2:\p"
	.string "Record your trip\n"
	.string "with SAVE!$"

ElmsLabTravelTip3_Text_0:
	.string "{PLAYER} opened a\n"
	.string "book.\p"
	.string "Travel Tip 3:\p"
	.string "Open your PACK and\n"
	.string "press SELECT to\l"
	.string "move items.$"

ElmsLabTravelTip4_Text_0:
	.string "{PLAYER} opened a\n"
	.string "book.\p"
	.string "Travel Tip 4:\p"
	.string "Check your POKéMON\n"
	.string "moves. Press the\p"
	.string "A Button to switch\n"
	.string "moves.$"

ElmsLabTrashcan_Text_0:
	.string "The wrapper from\n"
	.string "the snack PROF.ELM\l"
	.string "ate is in there…$"

ElmsLabPC_Text_0:
	.string "OBSERVATIONS ON\n"
	.string "POKéMON EVOLUTION\p"
	.string "…It says on the\n"
	.string "screen…$"
