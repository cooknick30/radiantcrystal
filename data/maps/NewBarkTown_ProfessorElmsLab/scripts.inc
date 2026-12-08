NewBarkTown_ProfessorElmsLab_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ElmsLabMoveElmCallback_Callback
	map_script MAP_SCRIPT_ON_FRAME_TABLE, NewBarkTown_ProfessorElmsLab_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

NewBarkTown_ProfessorElmsLab_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_ELMS_LAB, SCENE_ELMSLAB_MEET_ELM, ElmsLabMeetElmScene
	.2byte 0


ElmsLabTravelTip1::
	msgbox ElmsLab_Text_ElmsLabTravelTip1Text, MSGBOX_SIGN
	return


ElmsLabTravelTip2::
	msgbox ElmsLab_Text_ElmsLabTravelTip2Text, MSGBOX_SIGN
	return


ElmsLabTravelTip3::
	msgbox ElmsLab_Text_ElmsLabTravelTip3Text, MSGBOX_SIGN
	return


ElmsLabTravelTip4::
	msgbox ElmsLab_Text_ElmsLabTravelTip4Text, MSGBOX_SIGN
	return


ElmsLabTrashcan::
	msgbox ElmsLab_Text_ElmsLabTrashcanText, MSGBOX_SIGN
	return


ElmsLabPC::
	msgbox ElmsLab_Text_ElmsLabPCText, MSGBOX_SIGN
	return


ElmsLabMeetElmScene::
	lockall
	goto ElmsLabWalkUpToElmScript

ElmsLabWalkUpToElmScript::
	turnobject 1, DIR_NORTH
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
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	face_left
	step_end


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
	turnobject 1, DIR_NORTH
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
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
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






ElmsLab_ElmToDefaultPositionMovement1:
	walk_down
	step_end

ElmsLab_ElmToDefaultPositionMovement2:
	walk_right
	walk_right
	walk_right
	face_down
	step_end


ElmsLabMoveElmCallback_Callback::
	copyvar VAR_RESULT, VAR_SCENE_ELMS_LAB
	compare VAR_RESULT, FALSE
	goto_if_ne ElmsLabMoveElmCallback_Skip_Callback
	setobjectxyperm 1, 3, 2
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
	giveitem ITEM_S_S_TICKET, 1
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
	specialvar VAR_RESULT, Crystal_FindPartyMonThatSpeciesYourTrainerID
	compare VAR_RESULT, FALSE
	goto_if_ne ElmsLab_ShowElmTogepiScript
	setvar VAR_RESULT, 176
	specialvar VAR_RESULT, Crystal_FindPartyMonThatSpeciesYourTrainerID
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



ElmsLab_ElmGiveMasterBallScript_notdone::
	closemessage
	releaseall
	end



ElmsLab_ElmScript_NoRoomForEverstone::
	closemessage
	releaseall
	end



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
	specialvar VAR_RESULT, Crystal_FindPartyMonThatSpeciesYourTrainerID
	compare VAR_RESULT, FALSE
	goto_if_ne ElmsLab_ShowElmTogepiScript
	setvar VAR_RESULT, 176
	specialvar VAR_RESULT, Crystal_FindPartyMonThatSpeciesYourTrainerID
	compare VAR_RESULT, FALSE
	goto_if_ne ElmsLab_ShowElmTogepiScript
	goto ElmsLab_ElmCheckGotEggAgain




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






ElmsLab_ElmAfterTheftDoneScript::
	waitbuttonpress
	closemessage
	releaseall
	end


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





ElmsLab_CyndaquilPokeBallScript::
	lock
	goto_if_set FLAG_GOT_A_POKEMON_FROM_ELM, ElmsLab_LookAtElmPokeBallScript
	turnobject 1, DIR_SOUTH
	showmonpic SPECIES_CYNDAQUIL, 10, 3
	playmoncry SPECIES_CYNDAQUIL, 0
	waitbuttonpress
	hidemonpic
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
	setvar VAR_0x8004, SPECIES_CYNDAQUIL
	call Crystal_EventScript_GivePokeResult
	closemessage
	call ElmsLab_WalkToElm_Call
	goto ElmsLab_ElmDirectionsScript

ElmsLab_LookAtElmPokeBallScript::
	message ElmsLab_ElmPokeBallText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


ElmsLab_DidntChooseStarterScript::
	message ElmsLab_DidntChooseStarterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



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

ElmsLab_WalkToElm_Call::
	@ from wherever the player took the ball (below FireRed's table, above it
	@ or at an end of it) to the square in front of Elm (6,4), facing him
	getplayerxy VAR_0x8004, VAR_0x8005
	compare VAR_0x8005, 4
	goto_if_lt ElmsLab_WalkToElm_Above
	goto_if_eq ElmsLab_WalkToElm_End
	goto ElmsLab_WalkToElm_Below

ElmsLab_WalkToElm_End::
	@ beside the table: its left end is one step from Elm's front, its right end goes round below
	compare VAR_0x8004, 7
	goto_if_eq ElmsLab_WalkToElm_LastStepLeft
	applymovement OBJ_EVENT_ID_PLAYER, ElmsLab_StepDownMovement
	waitmovement 0
	goto ElmsLab_WalkToElm_Below

ElmsLab_WalkToElm_Below::
	@ the row below the table: left along it to Elm's column, then up
	compare VAR_0x8004, 6
	goto_if_eq ElmsLab_WalkToElm_Up
	applymovement OBJ_EVENT_ID_PLAYER, ElmsLab_StepLeftMovement
	waitmovement 0
	subvar VAR_0x8004, 1
	goto ElmsLab_WalkToElm_Below

ElmsLab_WalkToElm_Up::
	applymovement OBJ_EVENT_ID_PLAYER, ElmsLab_StepUpMovement
	waitmovement 0
	return

ElmsLab_WalkToElm_Above::
	@ the row above the table (Elm's own): left to the square beside him, down, left
	compare VAR_0x8004, 7
	goto_if_eq ElmsLab_WalkToElm_Round
	applymovement OBJ_EVENT_ID_PLAYER, ElmsLab_StepLeftMovement
	waitmovement 0
	subvar VAR_0x8004, 1
	goto ElmsLab_WalkToElm_Above

ElmsLab_WalkToElm_Round::
	applymovement OBJ_EVENT_ID_PLAYER, ElmsLab_StepDownMovement
	waitmovement 0
	goto ElmsLab_WalkToElm_LastStepLeft

ElmsLab_WalkToElm_LastStepLeft::
	applymovement OBJ_EVENT_ID_PLAYER, ElmsLab_LastStepLeftMovement
	waitmovement 0
	return

ElmsLab_StepLeftMovement:
	walk_left
	step_end

ElmsLab_StepDownMovement:
	walk_down
	step_end

ElmsLab_StepUpMovement:
	walk_up
	face_up
	step_end

ElmsLab_LastStepLeftMovement:
	walk_left
	face_up
	step_end







ElmsLab_TotodilePokeBallScript::
	lock
	goto_if_set FLAG_GOT_A_POKEMON_FROM_ELM, ElmsLab_LookAtElmPokeBallScript
	turnobject 1, DIR_SOUTH
	showmonpic SPECIES_TOTODILE, 10, 3
	playmoncry SPECIES_TOTODILE, 0
	waitbuttonpress
	hidemonpic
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
	setvar VAR_0x8004, SPECIES_TOTODILE
	call Crystal_EventScript_GivePokeResult
	closemessage
	call ElmsLab_WalkToElm_Call
	goto ElmsLab_ElmDirectionsScript


ElmsLab_ChikoritaPokeBallScript::
	lock
	goto_if_set FLAG_GOT_A_POKEMON_FROM_ELM, ElmsLab_LookAtElmPokeBallScript
	turnobject 1, DIR_SOUTH
	showmonpic SPECIES_CHIKORITA, 10, 3
	playmoncry SPECIES_CHIKORITA, 0
	waitbuttonpress
	hidemonpic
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
	setvar VAR_0x8004, SPECIES_CHIKORITA
	call Crystal_EventScript_GivePokeResult
	closemessage
	call ElmsLab_WalkToElm_Call
	goto ElmsLab_ElmDirectionsScript


ElmsLab_CopScript::
	lock
	turnobject 6, DIR_WEST
	message ElmsLabOfficerText1
	waitmessage
	waitbuttonpress
	fadescreen FADE_TO_BLACK
	special SetRivalNickname
	waitstate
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



ElmsLab_OfficerLeavesMovement:
	walk_down
	walk_down
	walk_down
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

ElmsLab_MeetCopScript3::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, ElmsLab_MeetCopScript2_StepLeft
	waitmovement 0
	goto ElmsLab_MeetCopScript2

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
	walk_left
	face_down
	step_end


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

ElmsLab_AideScript_WalkPotion3::
	lockall
	applymovement 2, ElmsLab_AideWalksRight3
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	call ElmsLab_AideScript_GivePotion_Call
	applymovement 2, ElmsLab_AideWalksLeft3
	waitmovement 0
	releaseall
	end

ElmsLab_AideWalksRight2:
	walk_right
	walk_right
	walk_right
	walk_right
	face_up
	step_end

ElmsLab_AideWalksLeft2:
	walk_left
	walk_left
	walk_left
	walk_left
	face_down
	step_end

ElmsLab_AideWalksRight3:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	face_up
	step_end

ElmsLab_AideWalksLeft3:
	walk_left
	walk_left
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
	setvar VAR_0x8000, ITEM_POKE_BALL
	call Crystal_EventScript_ItemNotify
	closemessage
	setvar VAR_SCENE_ELMS_LAB, SCENE_ELMSLAB_NOOP
	return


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

ElmsLab_AideScript_WalkBalls3::
	lockall
	applymovement 2, ElmsLab_AideWalksRight3
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	call ElmsLab_AideScript_GiveYouBalls_Call
	applymovement 2, ElmsLab_AideWalksLeft3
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



ElmsLabHealingMachine_HealParty::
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
