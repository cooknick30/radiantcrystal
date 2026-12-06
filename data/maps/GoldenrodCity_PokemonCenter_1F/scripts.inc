GoldenrodCity_PokemonCenter_1F_MapScripts::
	.byte 0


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
	setobjectxyperm 2, 0, 7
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
	playse SE_EXIT
	goto GoldenrodPokecenter1F_GSBallSceneLeft_cancel

GoldenrodPokecenter1F_GSBallSceneLeft_cancel::
	releaseall
	end

GoldenrodPokecenter1F_GoldenrodPokeCenter1FLinkReceptionistApproachPlayerAtLeftDoorwayTileMovement:
	walk_up
	walk_right
	walk_right
	walk_right
	face_down
	step_end



GoldenrodPokecenter1F_GoldenrodPokeCenter1FLinkReceptionistWalkToStairsFromLeftDoorwayTileMovement:
	walk_left
	walk_left
	walk_left
	walk_down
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
	setobjectxyperm 2, 0, 7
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
	playse SE_EXIT
	goto GoldenrodPokecenter1F_GSBallSceneRight_cancel

GoldenrodPokecenter1F_GSBallSceneRight_cancel::
	releaseall
	end

GoldenrodPokecenter1F_GoldenrodPokeCenter1FLinkReceptionistApproachPlayerAtRightDoorwayTileMovement:
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	face_down
	step_end

GoldenrodPokecenter1F_GoldenrodPokeCenter1FLinkReceptionistWalkToStairsFromRightDoorwayTileMovement:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	step_end
