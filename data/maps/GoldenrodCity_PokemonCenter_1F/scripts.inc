GoldenrodCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodPokecenter1F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, GoldenrodCity_PokemonCenter_1F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

GoldenrodCity_PokemonCenter_1F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_TEMP_1, 1, GoldenrodPokecenter1F_GSBallSceneOnEntry
	.2byte 0


GoldenrodPokecenter1FGameboyKidScript::
	msgbox GoldenrodPokecenter1F_Text_GoldenrodPokecenter1FGameboyKidText, MSGBOX_NPC
	return


GoldenrodPokecenter1FLassScript::
	msgbox GoldenrodPokecenter1F_Text_GoldenrodPokecenter1FLassText, MSGBOX_NPC
	return


GoldenrodPokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript

GoldenrodPokecenter1F_ObjectEvent::
	lock
	faceplayer
	message GoldenrodPokecenter1F_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


GoldenrodPokecenter1FPokefanF::
	lock
	faceplayer
	message GoldenrodPokecenter1FPokefanFDoYouHaveEonMailText
	waitmessage
	waitbuttonpress
	message GoldenrodPokecenter1FAskGiveAwayAnEonMailText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodPokecenter1FPokefanF_NoEonMail
	removeitem ITEM_EON_MAIL, 1
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodPokecenter1FPokefanF_NoEonMail
	message GoldenrodPokecenter1FPlayerGaveAwayTheEonMailText
	waitmessage
	waitbuttonpress
	message GoldenrodPokecenter1FPokefanFThisIsForYouText
	waitmessage
	waitbuttonpress
	giveitem ITEM_REVIVE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodPokecenter1FPokefanF_NoRoom
	message GoldenrodPokecenter1FPokefanFDaughterWillBeDelightedText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



GoldenrodPokecenter1FPokefanF_NoEonMail::
	message GoldenrodPokecenter1FPokefanFTooBadText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



GoldenrodPokecenter1FPokefanF_NoRoom::
	additem ITEM_EON_MAIL, 1
	message GoldenrodPokecenter1FPokefanFAnotherTimeThenText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end




@ The GS Ball: Japan's mobile event, switched on by entering the Hall of Fame
@ as on the 3DS Virtual Console (Crystal_BattleTowerAction 11). Crystal runs
@ the scene on the two doorway squares, which is where the player comes in.
@ Coming in by the door is not a step here, so the scene is also started from
@ the frame table when the player arrives on one of those squares.
GoldenrodPokecenter1F_OnTransition::
	setvar VAR_TEMP_1, 0
	goto_if_unset FLAG_BEAT_ELITE_FOUR, GoldenrodPokecenter1F_OnTransition_End
	goto_if_set FLAG_GOT_GS_BALL_FROM_GOLDENROD_POKEMON_CENTER, GoldenrodPokecenter1F_OnTransition_End
	setvar VAR_TEMP_1, 1
GoldenrodPokecenter1F_OnTransition_End::
	end

GoldenrodPokecenter1F_GSBallSceneOnEntry::
	setvar VAR_TEMP_1, 0
	getplayerxy VAR_0x8004, VAR_0x8005
	compare VAR_0x8005, 8
	goto_if_ne GoldenrodPokecenter1F_GSBallSceneOnEntry_End
	compare VAR_0x8004, 7
	goto_if_eq GoldenrodPokecenter1F_GSBallSceneLeft
	compare VAR_0x8004, 8
	goto_if_eq GoldenrodPokecenter1F_GSBallSceneRight
GoldenrodPokecenter1F_GSBallSceneOnEntry_End::
	end

GoldenrodPokecenter1F_GSBallSceneLeft::
	lockall
	setvar VAR_RESULT, 11
	specialvar VAR_RESULT, Crystal_BattleTowerAction
	compare VAR_RESULT, 11
	goto_if_eq GoldenrodPokecenter1F_GSBallSceneLeft_gsball
	releaseall
	end

GoldenrodPokecenter1F_GSBallSceneLeft_gsball::
	goto_if_set FLAG_GOT_GS_BALL_FROM_GOLDENROD_POKEMON_CENTER, GoldenrodPokecenter1F_GSBallSceneLeft_cancel
	playse SE_EXIT
	setobjectxyperm 2, 1, 6
	removeobject 2
	addobject 2
	playbgm MUS_FOLLOW_ME, FALSE
	applymovement 2, GoldenrodPokecenter1F_GoldenrodPokeCenter1FLinkReceptionistApproachPlayerAtLeftDoorwayTileMovement
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	message GoldenrodPokecenter1F_GoldenrodPokeCenter1FLinkReceptionistPleaseAcceptGSBallText
	waitmessage
	waitbuttonpress
	giveitem ITEM_GS_BALL, 1
	setflag FLAG_GOT_GS_BALL_FROM_GOLDENROD_POKEMON_CENTER
	setflag FLAG_CAN_GIVE_GS_BALL_TO_KURT
	message GoldenrodPokecenter1F_GoldenrodPokeCenter1FLinkReceptionistPleaseDoComeAgainText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 2, GoldenrodPokecenter1F_GoldenrodPokeCenter1FLinkReceptionistWalkToStairsFromLeftDoorwayTileMovement
	waitmovement 0
	fadedefaultbgm
	removeobject 2
	setobjectxyperm 2, 40, 8 @ back out of sight: she has no flag to hide her
	playse SE_EXIT
	goto GoldenrodPokecenter1F_GSBallSceneLeft_cancel

GoldenrodPokecenter1F_GSBallSceneLeft_cancel::
	releaseall
	end

GoldenrodPokecenter1F_GoldenrodPokeCenter1FLinkReceptionistApproachPlayerAtLeftDoorwayTileMovement:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	face_down
	step_end



GoldenrodPokecenter1F_GoldenrodPokeCenter1FLinkReceptionistWalkToStairsFromLeftDoorwayTileMovement:
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

GoldenrodPokecenter1F_GSBallSceneRight::
	lockall
	setvar VAR_RESULT, 11
	specialvar VAR_RESULT, Crystal_BattleTowerAction
	compare VAR_RESULT, 11
	goto_if_eq GoldenrodPokecenter1F_GSBallSceneRight_gsball
	releaseall
	end

GoldenrodPokecenter1F_GSBallSceneRight_gsball::
	goto_if_set FLAG_GOT_GS_BALL_FROM_GOLDENROD_POKEMON_CENTER, GoldenrodPokecenter1F_GSBallSceneRight_cancel
	playse SE_EXIT
	setobjectxyperm 2, 1, 6
	removeobject 2
	addobject 2
	playbgm MUS_FOLLOW_ME, FALSE
	applymovement 2, GoldenrodPokecenter1F_GoldenrodPokeCenter1FLinkReceptionistApproachPlayerAtRightDoorwayTileMovement
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	message GoldenrodPokecenter1F_GoldenrodPokeCenter1FLinkReceptionistPleaseAcceptGSBallText
	waitmessage
	waitbuttonpress
	giveitem ITEM_GS_BALL, 1
	setflag FLAG_GOT_GS_BALL_FROM_GOLDENROD_POKEMON_CENTER
	setflag FLAG_CAN_GIVE_GS_BALL_TO_KURT
	message GoldenrodPokecenter1F_GoldenrodPokeCenter1FLinkReceptionistPleaseDoComeAgainText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 2, GoldenrodPokecenter1F_GoldenrodPokeCenter1FLinkReceptionistWalkToStairsFromRightDoorwayTileMovement
	waitmovement 0
	fadedefaultbgm
	removeobject 2
	setobjectxyperm 2, 40, 8 @ back out of sight: she has no flag to hide her
	playse SE_EXIT
	goto GoldenrodPokecenter1F_GSBallSceneRight_cancel

GoldenrodPokecenter1F_GSBallSceneRight_cancel::
	releaseall
	end

GoldenrodPokecenter1F_GoldenrodPokeCenter1FLinkReceptionistApproachPlayerAtRightDoorwayTileMovement:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	face_down
	step_end

GoldenrodPokecenter1F_GoldenrodPokeCenter1FLinkReceptionistWalkToStairsFromRightDoorwayTileMovement:
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end
