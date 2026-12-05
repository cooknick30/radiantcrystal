OlivinePort_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, OlivinePort_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

OlivinePort_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_OLIVINE_PORT, SCENE_OLIVINEPORT_LEAVE_SHIP, OlivinePortLeaveShipScene
	.2byte 0


OlivinePortSailorBeforeHOFScript::
	msgbox OlivinePortSailorBeforeHOFScript_Text_0, MSGBOX_NPC
	return


OlivinePortLeaveShipScene::
	lockall
	goto OlivinePortLeaveShipScript

OlivinePortLeaveShipScript::
	applymovement OBJ_EVENT_ID_PLAYER, OlivinePortLeaveFastShipMovement
	waitmovement 0
	clearflag FLAG_OLIVINE_PORT_SAILOR_AT_GANGWAY
	addobject 1
	setvar VAR_SCENE_OLIVINE_PORT, SCENE_OLIVINEPORT_ASK_ENTER_SHIP
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1
	@ TODO: blackoutmod OLIVINE_CITY
	releaseall
	end

OlivinePortLeaveFastShipMovement:
	walk_up
	step_end

OlivinePortSailorAtGangwayScript::
	lock
	faceplayer
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, OlivinePortAlreadyRodeScript
	message OlivinePortSailorGetOnBoardText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 1, DIR_SOUTH
	delay 20
	playse SE_EXIT
	removeobject 1
	waitse
	applymovement OBJ_EVENT_ID_PLAYER, OlivinePortEnterFastShipMovement
	waitmovement 0
	playse SE_EXIT
	fadescreen FADE_TO_WHITE
	waitse
	goto_if_unset FLAG_FAST_SHIP_FIRST_TIME, OlivinePortSailorAtGangwayScript_FirstTime
	clearflag FLAG_FAST_SHIP_PASSENGERS_EASTBOUND
	setflag FLAG_FAST_SHIP_PASSENGERS_WESTBOUND
	cleartrainerflag TRAINER_COOLTRAINER_M_SEAN
	cleartrainerflag TRAINER_COOLTRAINER_F_CAROL
	cleartrainerflag TRAINER_GENTLEMAN_EDWARD
	cleartrainerflag TRAINER_BEAUTY_CASSIE
	cleartrainerflag TRAINER_PSYCHIC_RODNEY
	cleartrainerflag TRAINER_SUPER_NERD_SHAWN
	cleartrainerflag TRAINER_SAILOR_GARRETT
	cleartrainerflag TRAINER_FISHER_JONAH
	cleartrainerflag TRAINER_BLACKBELT_WAI
	goto OlivinePortSailorAtGangwayScript_FirstTime

OlivinePortAlreadyRodeScript::
	message OlivinePortCantBoardText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OlivinePortSailorGetOnBoardText:
	.string "We're departing\n"
	.string "soon. Please get\l"
	.string "on board.$"

OlivinePortEnterFastShipMovement:
	walk_down
	step_end

OlivinePortSailorAtGangwayScript_FirstTime::
	clearflag FLAG_FAST_SHIP_DESTINATION_OLIVINE
	clearflag FLAG_OLIVINE_PORT_SAILOR_AT_GANGWAY
	addobject 1
	setvar VAR_SCENE_FAST_SHIP_1F, SCENE_FASTSHIP1F_ENTER_SHIP
	@ TODO: warp FAST_SHIP_1F, 25, 1 (map not converted yet)
	releaseall
	end

OlivinePortCantBoardText:
	.string "Sorry. You can't\n"
	.string "board now.$"

OlivinePortSailorAfterHOFScript::
	lock
	faceplayer
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, OlivinePortAlreadyRodeScript
	goto_if_unset FLAG_FAST_SHIP_FIRST_TIME, OlivinePortSailorAfterHOFScript_FirstTime
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 0
	goto_if_eq OlivinePortSailorAfterHOFScript_NextShipMonday
	compare VAR_RESULT, 6
	goto_if_eq OlivinePortSailorAfterHOFScript_NextShipMonday
	compare VAR_RESULT, 2
	goto_if_eq OlivinePortSailorAfterHOFScript_NextShipFriday
	compare VAR_RESULT, 3
	goto_if_eq OlivinePortSailorAfterHOFScript_NextShipFriday
	compare VAR_RESULT, 4
	goto_if_eq OlivinePortSailorAfterHOFScript_NextShipFriday
	goto OlivinePortSailorAfterHOFScript_FirstTime

OlivinePortSailorAfterHOFScript_FirstTime::
	message OlivinePortAskBoardText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq OlivinePortNotRidingScript
	message OlivinePortAskTicketText
	waitmessage
	waitbuttonpress
	checkitem ITEM_SS_TICKET, 1
	compare VAR_RESULT, FALSE
	goto_if_eq OlivinePortSailorAfterHOFScript_NoTicket
	message OlivinePortFlashTicketText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 3
	goto_if_eq OlivinePortSailorAfterHOFScript_Right
	applymovement OBJ_EVENT_ID_PLAYER, OlivinePortApproachFastShipAfterHOFMovement
	waitmovement 0
	goto OlivinePortSailorAtGangwayScript

OlivinePortSailorAfterHOFScript_NextShipMonday::
	message OlivinePortMondayShipText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OlivinePortSailorAfterHOFScript_NextShipFriday::
	message OlivinePortFridayShipText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OlivinePortAskBoardText:
	.string "Welcome to FAST\n"
	.string "SHIP S.S.AQUA.\p"
	.string "Will you be board-\n"
	.string "ing today?$"

OlivinePortNotRidingScript::
	message OlivinePortComeAgainText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OlivinePortAskTicketText:
	.string "May I see your\n"
	.string "S.S.TICKET?$"

OlivinePortSailorAfterHOFScript_NoTicket::
	message OlivinePortNoTicketText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OlivinePortFlashTicketText:
	.string "{PLAYER} flashed\n"
	.string "the S.S.TICKET.\p"
	.string "That's it.\n"
	.string "Thank you!$"

OlivinePortSailorAfterHOFScript_Right::
	applymovement OBJ_EVENT_ID_PLAYER, OlivinePortApproachFastShipAfterHOFRightMovement
	waitmovement 0
	goto OlivinePortSailorAtGangwayScript

OlivinePortApproachFastShipAfterHOFMovement:
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

OlivinePortMondayShipText:
	.string "The FAST SHIP will\n"
	.string "sail next Monday.$"

OlivinePortFridayShipText:
	.string "The FAST SHIP will\n"
	.string "sail next Friday.$"

OlivinePortComeAgainText:
	.string "We hope to see you\n"
	.string "again!$"

OlivinePortNoTicketText:
	.string "{PLAYER} tried to\n"
	.string "show the S.S.\l"
	.string "TICKET…\p"
	.string "…But no TICKET!\p"
	.string "Sorry!\n"
	.string "You may board only\p"
	.string "if you have an\n"
	.string "S.S.TICKET.$"

OlivinePortApproachFastShipAfterHOFRightMovement:
	walk_up
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

OlivinePortFishingGuru1Script::
	lock
	faceplayer
	message OlivinePortFishingGuru1Text
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 4, DIR_NORTH
	releaseall
	end

OlivinePortFishingGuru1Text:
	.string "SHELLDER are easy\n"
	.string "to catch here.\p"
	.string "They're kind of\n"
	.string "rare elsewhere.$"

OlivinePortFishingGuru2Script::
	lock
	faceplayer
	message OlivinePortFishingGuru2Text
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 5, DIR_NORTH
	releaseall
	end

OlivinePortFishingGuru2Text:
	.string "How many RODS do\n"
	.string "you have?\p"
	.string "Different RODS\n"
	.string "catch different\l"
	.string "POKéMON.$"

OlivinePortYoungsterScript::
	lock
	faceplayer
	message OlivinePortYoungsterText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 6, DIR_SOUTH
	releaseall
	end

OlivinePortYoungsterText:
	.string "S.S.AQUA uses jets\n"
	.string "to skim over the\l"
	.string "waves!$"

OlivinePortCooltrainerFScript::
	lock
	faceplayer
	message OlivinePortCooltrainerFText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 7, DIR_SOUTH
	releaseall
	end

OlivinePortCooltrainerFText:
	.string "There are lots of\n"
	.string "POKéMON in KANTO.\p"
	.string "I wish I could go…$"

OlivinePortWalkUpToShipScript::
	lockall
	turnobject 3, DIR_EAST
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, OlivinePortWalkUpToShipScript_skip
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2, OlivinePortWalkUpToShipScript_skip
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	goto_if_unset FLAG_FAST_SHIP_FIRST_TIME, OlivinePortWalkUpToShipScript_FirstTime
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 0
	goto_if_eq OlivinePortWalkUpToShipScript_NextShipMonday
	compare VAR_RESULT, 6
	goto_if_eq OlivinePortWalkUpToShipScript_NextShipMonday
	compare VAR_RESULT, 2
	goto_if_eq OlivinePortWalkUpToShipScript_NextShipFriday
	compare VAR_RESULT, 3
	goto_if_eq OlivinePortWalkUpToShipScript_NextShipFriday
	compare VAR_RESULT, 4
	goto_if_eq OlivinePortWalkUpToShipScript_NextShipFriday
	goto OlivinePortWalkUpToShipScript_FirstTime

OlivinePortWalkUpToShipScript_skip::
	releaseall
	end

OlivinePortWalkUpToShipScript_FirstTime::
	message OlivinePortAskBoardText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq OlivinePortNotRidingMoveAwayScript
	message OlivinePortAskTicketText
	waitmessage
	waitbuttonpress
	checkitem ITEM_SS_TICKET, 1
	compare VAR_RESULT, FALSE
	goto_if_eq OlivinePortWalkUpToShipScript_NoTicket
	message OlivinePortFlashTicketText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2
	applymovement OBJ_EVENT_ID_PLAYER, OlivinePortApproachFastShipFirstTimeMovement
	waitmovement 0
	goto OlivinePortSailorAtGangwayScript

OlivinePortWalkUpToShipScript_NextShipMonday::
	message OlivinePortMondayShipText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, OlivinePortCannotEnterFastShipMovement
	waitmovement 0
	releaseall
	end

OlivinePortWalkUpToShipScript_NextShipFriday::
	message OlivinePortFridayShipText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, OlivinePortCannotEnterFastShipMovement
	waitmovement 0
	releaseall
	end

OlivinePortNotRidingMoveAwayScript::
	message OlivinePortComeAgainText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, OlivinePortCannotEnterFastShipMovement
	waitmovement 0
	releaseall
	end

OlivinePortWalkUpToShipScript_NoTicket::
	message OlivinePortNoTicketText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, OlivinePortCannotEnterFastShipMovement
	waitmovement 0
	releaseall
	end

OlivinePortApproachFastShipFirstTimeMovement:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

OlivinePortCannotEnterFastShipMovement:
	walk_right
	face_left
	step_end

OlivinePortSailorBeforeHOFScript_Text_0:
	.string "We don't want you\n"
	.string "to fall into the\p"
	.string "sea, so you're not\n"
	.string "allowed in.$"
