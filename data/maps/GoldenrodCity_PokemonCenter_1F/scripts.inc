GoldenrodCity_PokemonCenter_1F_MapScripts::
	.byte 0


GoldenrodPokecenter1FGameboyKidScript::
	msgbox GoldenrodPokecenter1FGameboyKidScript_Text_0, MSGBOX_NPC
	return


GoldenrodPokecenter1FLassScript::
	msgbox GoldenrodPokecenter1FLassScript_Text_0, MSGBOX_NPC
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

GoldenrodPokecenter1F_ObjectEventText:
	.string "Object event$"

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

GoldenrodPokecenter1FPokefanFDoYouHaveEonMailText:
	.string "Oh my, your pack\n"
	.string "looks so heavy!\p"
	.string "Oh! Do you happen\n"
	.string "to have something\l"
	.string "named EON MAIL?\p"
	.string "My daughter is\n"
	.string "after one.\p"
	.string "You can part with\n"
	.string "one, can't you?$"

GoldenrodPokecenter1FAskGiveAwayAnEonMailText:
	.string "Give away an EON\n"
	.string "MAIL?$"

GoldenrodPokecenter1FPokefanF_NoEonMail::
	message GoldenrodPokecenter1FPokefanFTooBadText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodPokecenter1FPlayerGaveAwayTheEonMailText:
	.string "{PLAYER} gave away\n"
	.string "the EON MAIL.$"

GoldenrodPokecenter1FPokefanFThisIsForYouText:
	.string "Oh, that's great!\n"
	.string "Thank you, honey!\p"
	.string "Here, this is for\n"
	.string "you in return!$"

GoldenrodPokecenter1FPokefanF_NoRoom::
	additem ITEM_EON_MAIL, 1
	message GoldenrodPokecenter1FPokefanFAnotherTimeThenText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodPokecenter1FPokefanFDaughterWillBeDelightedText:
	.string "My daughter will\n"
	.string "be delighted!$"

GoldenrodPokecenter1FPokefanFTooBadText:
	.string "Oh? You don't have\n"
	.string "one? Too bad.$"

GoldenrodPokecenter1FPokefanFAnotherTimeThenText:
	.string "Oh… Well, another\n"
	.string "time, then.$"

GoldenrodPokecenter1F_GSBallSceneLeft::
	lockall
	setvar VAR_RESULT, 11
	@ TODO: special BattleTowerAction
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
	@ TODO: verbosegiveitem GS_BALL
	setvar VAR_RESULT, FALSE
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

GoldenrodPokecenter1F_GoldenrodPokeCenter1FLinkReceptionistPleaseAcceptGSBallText:
	.string "{PLAYER}, isn't it?\p"
	.string "Congratulations!\p"
	.string "As a special deal,\n"
	.string "a GS BALL has been\l"
	.string "sent just for you!\p"
	.string "Please accept it!$"

GoldenrodPokecenter1F_GoldenrodPokeCenter1FLinkReceptionistPleaseDoComeAgainText:
	.string "Please do come\n"
	.string "again!$"

GoldenrodPokecenter1F_GoldenrodPokeCenter1FLinkReceptionistWalkToStairsFromLeftDoorwayTileMovement:
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

GoldenrodPokecenter1F_GSBallSceneRight::
	lockall
	setvar VAR_RESULT, 11
	@ TODO: special BattleTowerAction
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
	@ TODO: verbosegiveitem GS_BALL
	setvar VAR_RESULT, FALSE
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

GoldenrodPokecenter1FGameboyKidScript_Text_0:
	.string "The COLOSSEUM\n"
	.string "upstairs is for\l"
	.string "link battles.\p"
	.string "Battle records are\n"
	.string "posted on the\p"
	.string "wall, so I can't\n"
	.string "afford to lose.$"

GoldenrodPokecenter1FLassScript_Text_0:
	.string "A higher level\n"
	.string "POKéMON doesn't\l"
	.string "always win.\p"
	.string "After all, it may\n"
	.string "have a type dis-\l"
	.string "advantage.\p"
	.string "I don't think\n"
	.string "there is a single\p"
	.string "POKéMON that is\n"
	.string "the toughest.$"
