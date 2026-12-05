Pokecenter2F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Pokecenter2F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

Pokecenter2F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_POKECENTER_2F, SCENE_POKECENTER2F_CHECK_MYSTERY_GIFT, Pokecenter2FCheckMysteryGiftScene
	map_script_2 VAR_SCENE_POKECENTER_2F, SCENE_POKECENTER2F_LEAVE_TRADE_CENTER, Pokecenter2FLeaveTradeCenterScene
	map_script_2 VAR_SCENE_POKECENTER_2F, SCENE_POKECENTER2F_LEAVE_COLOSSEUM, Pokecenter2FLeaveColosseumScene
	map_script_2 VAR_SCENE_POKECENTER_2F, SCENE_POKECENTER2F_LEAVE_TIME_CAPSULE, Pokecenter2FLeaveTimeCapsuleScene
	map_script_2 VAR_SCENE_POKECENTER_2F, SCENE_POKECENTER2F_LEAVE_MOBILE_TRADE_ROOM, Pokecenter2FLeaveMobileTradeRoomScene
	map_script_2 VAR_SCENE_POKECENTER_2F, SCENE_POKECENTER2F_LEAVE_MOBILE_BATTLE_ROOM, Pokecenter2FLeaveMobileBattleRoomScene
	.2byte 0


Pokecenter2FCheckMysteryGiftScene::
	lockall
	@ TODO(link): special CheckMysteryGift
	compare VAR_RESULT, 0
	goto_if_eq Pokecenter2FCheckMysteryGiftScene_done
	clearflag FLAG_MYSTERY_GIFT_DELIVERY_GUY
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2, Pokecenter2FCheckMysteryGiftScene_done
	goto Pokecenter2F_AppearMysteryGiftDeliveryGuy

Pokecenter2FCheckMysteryGiftScene_done::
	releaseall
	end

Pokecenter2F_AppearMysteryGiftDeliveryGuy::
	clearflag FLAG_MYSTERY_GIFT_DELIVERY_GUY
	addobject 4
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2
	releaseall
	end

Pokecenter2FLeaveTradeCenterScene::
	lockall
	goto Pokecenter2F_Script_LeftCableTradeCenter

Pokecenter2F_Script_LeftCableTradeCenter::
	@ TODO(link): special WaitForOtherPlayerToExit
	call Pokecenter2F_Script_WalkOutOfLinkTradeRoom_Call
	setvar VAR_SCENE_POKECENTER_2F, SCENE_POKECENTER2F_CHECK_MYSTERY_GIFT
	setvar VAR_SCENE_TRADE_CENTER, SCENE_TRADECENTER_INITIALIZE
	releaseall
	end

Pokecenter2F_Script_WalkOutOfLinkTradeRoom_Call::
	goto_if_set FLAG_ENGINE_KRIS_IN_CABLE_CLUB, Pokecenter2F_Script_WalkOutOfLinkTradeRoom_Female_Call
	applymovement 1, Pokecenter2FMovementData_ReceptionistStepsRightLooksDown_3
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerTakesThreeStepsDown
	waitmovement 0
	applymovement 1, Pokecenter2FMovementData_ReceptionistStepsRightAndDown
	waitmovement 0
	return

Pokecenter2F_Script_WalkOutOfLinkTradeRoom_Female_Call::
	applymovement 1, Pokecenter2FMovementData_ReceptionistStepsRightLooksDown_3
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerTakesOneStepDown_2
	waitmovement 0
	clearflag FLAG_ENGINE_KRIS_IN_CABLE_CLUB
	playse SE_M_HEAL_BELL
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerSpinsClockwiseEndsFacingRight
	waitmovement 0
	setvar VAR_RESULT, 144
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerSpinsClockwiseEndsFacingLeft
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerTakesTwoStepsDown_2
	waitmovement 0
	applymovement 1, Pokecenter2FMovementData_ReceptionistStepsRightAndDown
	waitmovement 0
	return

Pokecenter2FMovementData_ReceptionistStepsRightLooksDown_3:
	walk_slow_up
	walk_slow_left
	face_right
	step_end

Pokecenter2FMovementData_PlayerTakesThreeStepsDown:
	walk_down
	walk_down
	walk_down
	step_end

Pokecenter2FMovementData_ReceptionistStepsRightAndDown:
	walk_slow_right
	walk_slow_down
	step_end

Pokecenter2FMovementData_PlayerTakesOneStepDown_2:
	walk_down
	step_end

Pokecenter2FMovementData_PlayerSpinsClockwiseEndsFacingRight:
	face_down
	face_left
	face_up
	face_right
	step_end

Pokecenter2FMovementData_PlayerSpinsClockwiseEndsFacingLeft:
	face_down
	face_left
	face_up
	face_right
	face_left
	step_end

Pokecenter2FMovementData_PlayerTakesTwoStepsDown_2:
	walk_down
	walk_down
	step_end

Pokecenter2FLeaveColosseumScene::
	lockall
	goto Pokecenter2F_Script_LeftCableColosseum

Pokecenter2F_Script_LeftCableColosseum::
	@ TODO(link): special WaitForOtherPlayerToExit
	call Pokecenter2F_Script_WalkOutOfLinkBattleRoom_Call
	setvar VAR_SCENE_POKECENTER_2F, SCENE_POKECENTER2F_CHECK_MYSTERY_GIFT
	setvar VAR_SCENE_COLOSSEUM, SCENE_COLOSSEUM_INITIALIZE
	releaseall
	end

Pokecenter2F_Script_WalkOutOfLinkBattleRoom_Call::
	goto_if_set FLAG_ENGINE_KRIS_IN_CABLE_CLUB, Pokecenter2F_Script_WalkOutOfLinkBattleRoom_Female_Call
	applymovement 2, Pokecenter2FMovementData_ReceptionistStepsRightLooksDown_3
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerTakesThreeStepsDown
	waitmovement 0
	applymovement 2, Pokecenter2FMovementData_ReceptionistStepsRightAndDown
	waitmovement 0
	return

Pokecenter2F_Script_WalkOutOfLinkBattleRoom_Female_Call::
	applymovement 2, Pokecenter2FMovementData_ReceptionistStepsRightLooksDown_3
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerTakesOneStepDown_2
	waitmovement 0
	clearflag FLAG_ENGINE_KRIS_IN_CABLE_CLUB
	playse SE_M_HEAL_BELL
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerSpinsClockwiseEndsFacingRight
	waitmovement 0
	setvar VAR_RESULT, 144
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerSpinsClockwiseEndsFacingLeft
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerTakesTwoStepsDown_2
	waitmovement 0
	applymovement 2, Pokecenter2FMovementData_ReceptionistStepsRightAndDown
	waitmovement 0
	return

Pokecenter2FLeaveTimeCapsuleScene::
	lockall
	goto Pokecenter2F_Script_LeftTimeCapsule

Pokecenter2F_Script_LeftTimeCapsule::
	@ TODO(link): special WaitForOtherPlayerToExit
	goto_if_set FLAG_ENGINE_KRIS_IN_CABLE_CLUB, Pokecenter2F_Script_LeftTimeCapsule_Female
	applymovement 3, Pokecenter2FMovementData_ReceptionistStepsLeftLooksRight
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerTakesTwoStepsDown
	waitmovement 0
	applymovement 3, Pokecenter2FMovementData_ReceptionistStepsRightLooksDown_2
	waitmovement 0
	goto Pokecenter2F_Script_LeftTimeCapsule_Done

Pokecenter2F_Script_LeftTimeCapsule_Female::
	applymovement 3, Pokecenter2FMovementData_ReceptionistStepsLeftLooksRight
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerTakesOneStepDown
	waitmovement 0
	clearflag FLAG_ENGINE_KRIS_IN_CABLE_CLUB
	playse SE_M_HEAL_BELL
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerSpinsClockwiseEndsFacingRight
	waitmovement 0
	setvar VAR_RESULT, 144
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerSpinsClockwiseEndsFacingLeft
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerTakesOneStepDown
	waitmovement 0
	applymovement 3, Pokecenter2FMovementData_ReceptionistStepsRightLooksDown_2
	waitmovement 0
	goto Pokecenter2F_Script_LeftTimeCapsule_Done

Pokecenter2FMovementData_ReceptionistStepsLeftLooksRight:
	walk_slow_left
	face_right
	step_end

Pokecenter2FMovementData_PlayerTakesTwoStepsDown:
	walk_down
	walk_down
	step_end

Pokecenter2FMovementData_ReceptionistStepsRightLooksDown_2:
	walk_slow_right
	face_down
	step_end

Pokecenter2F_Script_LeftTimeCapsule_Done::
	setvar VAR_SCENE_POKECENTER_2F, SCENE_POKECENTER2F_CHECK_MYSTERY_GIFT
	setvar VAR_SCENE_TIME_CAPSULE, SCENE_TIMECAPSULE_INITIALIZE
	releaseall
	end

Pokecenter2FMovementData_PlayerTakesOneStepDown:
	walk_down
	step_end

Pokecenter2FLeaveMobileTradeRoomScene::
	lockall
	goto Pokecenter2F_Script_LeftMobileTradeRoom

Pokecenter2F_Script_LeftMobileTradeRoom::
	@ TODO(link): special Function101220
	call Pokecenter2F_Script_WalkOutOfMobileTradeRoom_Call
	setvar VAR_SCENE_POKECENTER_2F, SCENE_POKECENTER2F_CHECK_MYSTERY_GIFT
	setvar VAR_SCENE_MOBILE_TRADE_ROOM, SCENE_MOBILETRADEROOM_INITIALIZE
	releaseall
	end

Pokecenter2F_Script_WalkOutOfMobileTradeRoom_Call::
	applymovement 1, Pokecenter2FMobileMovementData_ReceptionistWalksUpAndLeft
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerWalksOutOfMobileRoom
	waitmovement 0
	applymovement 1, Pokecenter2FMobileMovementData_ReceptionistWalksRightAndDown
	waitmovement 0
	return

Pokecenter2FMobileMovementData_ReceptionistWalksUpAndLeft:
	walk_slow_up
	walk_slow_left
	face_right
	step_end

Pokecenter2FMovementData_PlayerWalksOutOfMobileRoom:
	walk_down
	walk_left
	walk_down
	walk_down
	step_end

Pokecenter2FMobileMovementData_ReceptionistWalksRightAndDown:
	walk_slow_right
	walk_slow_down
	step_end

Pokecenter2FLeaveMobileBattleRoomScene::
	lockall
	goto Pokecenter2F_Script_LeftMobileBattleRoom

Pokecenter2F_Script_LeftMobileBattleRoom::
	@ TODO(link): special Function101220
	call Pokecenter2F_Script_WalkOutOfMobileBattleRoom_Call
	setvar VAR_SCENE_POKECENTER_2F, SCENE_POKECENTER2F_CHECK_MYSTERY_GIFT
	setvar VAR_SCENE_MOBILE_BATTLE_ROOM, SCENE_MOBILEBATTLEROOM_INITIALIZE
	releaseall
	end

Pokecenter2F_Script_WalkOutOfMobileBattleRoom_Call::
	applymovement 2, Pokecenter2FMobileMovementData_ReceptionistWalksUpAndLeft
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerWalksOutOfMobileRoom
	waitmovement 0
	applymovement 2, Pokecenter2FMobileMovementData_ReceptionistWalksRightAndDown
	waitmovement 0
	return

Pokecenter2F_LinkReceptionistScript_Trade::
	lock
	goto_if_unset FLAG_GAVE_MYSTERY_EGG_TO_ELM, Pokecenter2F_Script_TradeCenterClosed
	message Pokecenter2F_Text_TradeReceptionistIntro
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Trade_Cancel
	@ TODO(link): special CheckMobileAdapterStatusSpecial
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Trade_NoMobile
	message Pokecenter2F_Text_TradeReceptionistMobile
	waitmessage
	@ TODO(link): special AskMobileOrCable
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Trade_Cancel
	compare VAR_RESULT, 1
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Trade_Mobile
	goto Pokecenter2F_LinkReceptionistScript_Trade_NoMobile

Pokecenter2F_Script_TradeCenterClosed::
	faceplayer
	message Pokecenter2F_Text_TradeRoomClosed
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Pokecenter2F_Text_TradeReceptionistIntro:
	.string "Welcome to CABLE\n"
	.string "TRADE CENTER.\p"
	.string "You may trade your\n"
	.string "POKéMON here with\l"
	.string "a friend.\p"
	.string "Would you like to\n"
	.string "trade?$"

Pokecenter2F_LinkReceptionistScript_Trade_Cancel::
	closemessage
	releaseall
	end

Pokecenter2F_LinkReceptionistScript_Trade_NoMobile::
	@ TODO(link): special SetBitsForLinkTradeRequest
	message Pokecenter2F_Text_PleaseWait
	waitmessage
	@ TODO(link): special WaitForLinkedFriend
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Trade_FriendNotReady
	message Pokecenter2F_Text_MustSaveGame
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Trade_DidNotSave
	setvar VAR_RESULT, TRUE
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Trade_DidNotSave
	message Pokecenter2F_Text_PleaseWait
	waitmessage
	@ TODO(link): special CheckLinkTimeout_Receptionist
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Trade_LinkTimedOut
	@ TODO: readmem wOtherPlayerLinkMode
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Trade_LinkedToFirstGen
	@ TODO(link): special CheckBothSelectedSameRoom
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Trade_IncompatibleRooms
	message Pokecenter2F_Text_PleaseComeIn
	waitmessage
	waitbuttonpress
	closemessage
	call Pokecenter2F_CheckGender_Call
	releaseall
	end

Pokecenter2F_Text_TradeReceptionistMobile:
	.string "Would you like to\n"
	.string "trade over a GAME\p"
	.string "LINK cable or by\n"
	.string "mobile phone?$"

Pokecenter2F_LinkReceptionistScript_Trade_Mobile::
	call Pokecenter2F_LinkReceptionistScript_Trade_Mobile_TrySave_Call
	compare VAR_RESULT, FALSE
	goto_if_ne Pokecenter2F_LinkReceptionistScript_Trade_Mobile_Abort
	call Pokecenter2F_BattleTradeMobile_WalkIn_Call
	releaseall
	end

Pokecenter2F_Text_TradeRoomClosed:
	.string "I'm sorry--the\n"
	.string "TRADE MACHINE is\l"
	.string "being adjusted.$"

Pokecenter2F_Text_PleaseWait:
	.string "Please wait.$"

Pokecenter2F_LinkReceptionistScript_Trade_FriendNotReady::
	@ TODO(link): special WaitForOtherPlayerToExit
	message Pokecenter2F_YourFriendIsNotReadyText
	waitmessage
	closemessage
	releaseall
	end

Pokecenter2F_Text_MustSaveGame:
	.string "Before opening the\n"
	.string "link, you must\l"
	.string "save your game.$"

Pokecenter2F_LinkReceptionistScript_Trade_DidNotSave::
	message Pokecenter2F_Text_PleaseComeAgain
	waitmessage
	goto Pokecenter2F_LinkReceptionistScript_Trade_AbortLink

Pokecenter2F_LinkReceptionistScript_Trade_LinkTimedOut::
	message Pokecenter2F_Text_LinkTimedOut
	waitmessage
	goto Pokecenter2F_LinkReceptionistScript_Trade_AbortLink

Pokecenter2F_LinkReceptionistScript_Trade_LinkedToFirstGen::
	@ TODO(link): special FailedLinkToPast
	message Pokecenter2F_Text_CantLinkToThePast
	waitmessage
	@ TODO(link): special CloseLink
	closemessage
	releaseall
	end

Pokecenter2F_LinkReceptionistScript_Trade_IncompatibleRooms::
	message Pokecenter2F_Text_IncompatibleRooms
	waitmessage
	@ TODO(link): special CloseLink
	closemessage
	releaseall
	end

Pokecenter2F_Text_PleaseComeIn:
	.string "Please come in.$"

Pokecenter2F_CheckGender_Call::
	checkplayergender
	compare VAR_RESULT, FALSE
	goto_if_ne Pokecenter2F_CheckGender_Female_Call
	applymovement VAR_LAST_TALKED, Pokecenter2FMovementData_ReceptionistWalksUpAndLeft_LookRight
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerTakesThreeStepsUp
	waitmovement 0
	return

Pokecenter2F_LinkReceptionistScript_Trade_Mobile_TrySave_Call::
	message Pokecenter2F_Text_MustSaveGame
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Trade_Mobile_DidNotSave_Call
	setvar VAR_RESULT, TRUE
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Trade_Mobile_DidNotSave_Call
	@ TODO(link): special Function1011f1
	message Pokecenter2F_Text_PleaseComeIn
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_RESULT, 0
	return

Pokecenter2F_LinkReceptionistScript_Trade_Mobile_Abort::
	releaseall
	end

Pokecenter2F_BattleTradeMobile_WalkIn_Call::
	applymovement VAR_LAST_TALKED, Pokecenter2FMobileMobileMovementData_ReceptionistWalksUpAndLeft_LookDown
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMobileMovementData_PlayerWalksIntoMobileBattleRoom
	waitmovement 0
	return

Pokecenter2F_YourFriendIsNotReadyText:
	.string "Your friend is not\n"
	.string "ready.$"

Pokecenter2F_Text_PleaseComeAgain:
	.string "Please come again.$"

Pokecenter2F_LinkReceptionistScript_Trade_AbortLink::
	@ TODO(link): special WaitForOtherPlayerToExit
	goto Pokecenter2F_LinkReceptionistScript_Trade_Cancel

Pokecenter2F_Text_LinkTimedOut:
	.string "The link has been\n"
	.string "closed because of\l"
	.string "inactivity.\p"
	.string "Please contact\n"
	.string "your friend and\l"
	.string "come again.$"

Pokecenter2F_Text_CantLinkToThePast:
	.string "You can't link to\n"
	.string "the past here.$"

Pokecenter2F_Text_IncompatibleRooms:
	.string "Incompatible rooms\n"
	.string "were chosen.$"

Pokecenter2F_CheckGender_Female_Call::
	applymovement VAR_LAST_TALKED, Pokecenter2FMovementData_ReceptionistWalksUpAndLeft_LookRight_2
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerTakesTwoStepsUp
	waitmovement 0
	message Pokecenter2F_Text_OhPleaseWait
	waitmessage
	waitbuttonpress
	closemessage
	applymovement VAR_LAST_TALKED, Pokecenter2FMovementData_ReceptionistLooksRight
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	message Pokecenter2F_Text_ChangeTheLook
	waitmessage
	waitbuttonpress
	closemessage
	playse SE_M_HEAL_BELL
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerSpinsClockwiseEndsFacingRight
	waitmovement 0
	setvar VAR_RESULT, 128
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerSpinsClockwiseEndsFacingLeft
	waitmovement 0
	setflag FLAG_ENGINE_KRIS_IN_CABLE_CLUB
	message Pokecenter2F_Text_LikeTheLook
	waitmessage
	waitbuttonpress
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerTakesOneStepUp
	waitmovement 0
	return

Pokecenter2FMovementData_ReceptionistWalksUpAndLeft_LookRight:
	walk_slow_up
	walk_slow_left
	face_right
	step_end

Pokecenter2FMovementData_PlayerTakesThreeStepsUp:
	walk_up
	walk_up
	walk_up
	step_end

Pokecenter2F_LinkReceptionistScript_Trade_Mobile_DidNotSave_Call::
	message Pokecenter2F_Text_PleaseComeAgain
	waitmessage
	closemessage
	setvar VAR_RESULT, 1
	return

Pokecenter2FMobileMobileMovementData_ReceptionistWalksUpAndLeft_LookDown:
	walk_slow_up
	walk_slow_left
	face_down
	step_end

Pokecenter2FMobileMovementData_PlayerWalksIntoMobileBattleRoom:
	walk_up
	walk_up
	walk_right
	walk_up
	step_end

Pokecenter2FMovementData_ReceptionistWalksUpAndLeft_LookRight_2:
	walk_slow_up
	walk_slow_left
	face_right
	step_end

Pokecenter2FMovementData_PlayerTakesTwoStepsUp:
	walk_up
	walk_up
	step_end

Pokecenter2F_Text_OhPleaseWait:
	.string "Oh, please wait.$"

Pokecenter2FMovementData_ReceptionistLooksRight:
	face_right
	step_end

Pokecenter2F_Text_ChangeTheLook:
	.string "We need to change\n"
	.string "the look here…$"

Pokecenter2F_Text_LikeTheLook:
	.string "How does this\n"
	.string "style look to you?$"

Pokecenter2FMovementData_PlayerTakesOneStepUp:
	walk_up
	step_end

Pokecenter2F_LinkReceptionistScript_Battle::
	lock
	goto_if_unset FLAG_GAVE_MYSTERY_EGG_TO_ELM, Pokecenter2F_Script_BattleRoomClosed
	message Pokecenter2F_Text_BattleReceptionistIntro
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Battle_Cancel
	@ TODO(link): special CheckMobileAdapterStatusSpecial
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Battle_NoMobile
	message Pokecenter2F_Text_BattleReceptionistMobile
	waitmessage
	@ TODO(link): special AskMobileOrCable
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Battle_Cancel
	compare VAR_RESULT, 1
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Battle_Mobile
	goto Pokecenter2F_LinkReceptionistScript_Battle_NoMobile

Pokecenter2F_Script_BattleRoomClosed::
	faceplayer
	message Pokecenter2F_Text_BattleRoomClosed
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Pokecenter2F_Text_BattleReceptionistIntro:
	.string "Welcome to CABLE\n"
	.string "CLUB COLOSSEUM.\p"
	.string "You may battle a\n"
	.string "friend here.\p"
	.string "Would you like to\n"
	.string "battle?$"

Pokecenter2F_LinkReceptionistScript_Battle_Cancel::
	closemessage
	releaseall
	end

Pokecenter2F_LinkReceptionistScript_Battle_NoMobile::
	@ TODO(link): special SetBitsForBattleRequest
	message Pokecenter2F_Text_PleaseWait
	waitmessage
	@ TODO(link): special WaitForLinkedFriend
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Battle_FriendNotReady
	message Pokecenter2F_Text_MustSaveGame
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Battle_DidNotSave
	setvar VAR_RESULT, TRUE
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Battle_DidNotSave
	message Pokecenter2F_Text_PleaseWait
	waitmessage
	@ TODO(link): special CheckLinkTimeout_Receptionist
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Battle_LinkTimedOut
	@ TODO: readmem wOtherPlayerLinkMode
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Battle_LinkedToFirstGen
	@ TODO(link): special CheckBothSelectedSameRoom
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Battle_IncompatibleRooms
	message Pokecenter2F_Text_PleaseComeIn
	waitmessage
	waitbuttonpress
	closemessage
	call Pokecenter2F_CheckGender_Call
	releaseall
	end

Pokecenter2F_Text_BattleReceptionistMobile:
	.string "Would you like to\n"
	.string "battle over a GAME\p"
	.string "LINK cable or by\n"
	.string "mobile phone?$"

Pokecenter2F_LinkReceptionistScript_Battle_Mobile::
	call Pokecenter2F_LinkReceptionistScript_Battle_SelectThreeMons_Call
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Battle_Mobile_Abort
	call Pokecenter2F_LinkReceptionistScript_Battle_Mobile_TrySave_Call
	compare VAR_RESULT, FALSE
	goto_if_ne Pokecenter2F_LinkReceptionistScript_Battle_Mobile_Abort
	call Pokecenter2F_BattleTradeMobile_WalkIn_Call
	releaseall
	end

Pokecenter2F_Text_BattleRoomClosed:
	.string "I'm sorry--the\n"
	.string "BATTLE MACHINE is\l"
	.string "being adjusted.$"

Pokecenter2F_LinkReceptionistScript_Battle_FriendNotReady::
	@ TODO(link): special WaitForOtherPlayerToExit
	message Pokecenter2F_YourFriendIsNotReadyText
	waitmessage
	closemessage
	releaseall
	end

Pokecenter2F_LinkReceptionistScript_Battle_DidNotSave::
	message Pokecenter2F_Text_PleaseComeAgain
	waitmessage
	goto Pokecenter2F_LinkReceptionistScript_Battle_AbortLink

Pokecenter2F_LinkReceptionistScript_Battle_LinkTimedOut::
	message Pokecenter2F_Text_LinkTimedOut
	waitmessage
	goto Pokecenter2F_LinkReceptionistScript_Battle_AbortLink

Pokecenter2F_LinkReceptionistScript_Battle_LinkedToFirstGen::
	@ TODO(link): special FailedLinkToPast
	message Pokecenter2F_Text_CantLinkToThePast
	waitmessage
	@ TODO(link): special CloseLink
	closemessage
	releaseall
	end

Pokecenter2F_LinkReceptionistScript_Battle_IncompatibleRooms::
	message Pokecenter2F_Text_IncompatibleRooms
	waitmessage
	@ TODO(link): special CloseLink
	closemessage
	releaseall
	end

Pokecenter2F_LinkReceptionistScript_Battle_SelectThreeMons_Call::
	@ TODO(link): special Mobile_SelectThreeMons
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Battle_Mobile_DidNotSelect_Call
	compare VAR_RESULT, 1
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Battle_Mobile_OK_Call
	compare VAR_RESULT, 2
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Battle_Mobile_OK_Call
	compare VAR_RESULT, 3
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Battle_Mobile_InvalidParty_Call
	goto Pokecenter2F_LinkReceptionistScript_Battle_Mobile_DidNotSelect_Call

Pokecenter2F_LinkReceptionistScript_Battle_Mobile_Abort::
	releaseall
	end

Pokecenter2F_LinkReceptionistScript_Battle_Mobile_TrySave_Call::
	message Pokecenter2F_Text_MustSaveGame
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Battle_Mobile_DidNotSave_Call
	@ TODO(link): special Function103780
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Battle_Mobile_DidNotSave_Call
	@ TODO(link): special Function1011f1
	message Pokecenter2F_Text_PleaseComeIn
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_RESULT, 0
	return

Pokecenter2F_LinkReceptionistScript_Battle_AbortLink::
	@ TODO(link): special WaitForOtherPlayerToExit
	goto Pokecenter2F_LinkReceptionistScript_Battle_Cancel

Pokecenter2F_LinkReceptionistScript_Battle_Mobile_DidNotSelect_Call::
	closemessage
	setvar VAR_RESULT, 0
	return

Pokecenter2F_LinkReceptionistScript_Battle_Mobile_OK_Call::
	setvar VAR_RESULT, 1
	return

Pokecenter2F_LinkReceptionistScript_Battle_Mobile_InvalidParty_Call::
	message Pokecenter2F_Text_BrokeStadiumRules
	waitmessage
	waitbuttonpress
	goto Pokecenter2F_LinkReceptionistScript_Battle_Mobile_DidNotSelect_Call

Pokecenter2F_LinkReceptionistScript_Battle_Mobile_DidNotSave_Call::
	message Pokecenter2F_Text_PleaseComeAgain
	waitmessage
	closemessage
	setvar VAR_RESULT, 1
	return

Pokecenter2F_Text_BrokeStadiumRules:
	.string "Excuse me!\p"
	.string "For STADIUM rules,\n"
	.string "please bring six\p"
	.string "different POKéMON,\n"
	.string "excluding EGGS.\p"
	.string "The six POKéMON\n"
	.string "must be different.\p"
	.string "Also, they must\n"
	.string "not be holding\l"
	.string "identical items.\p"
	.string "Please come back\n"
	.string "when you're ready.$"

Pokecenter2F_LinkReceptionistScript_TimeCapsule::
	lock
	goto_if_set FLAG_MET_BILL, Pokecenter2F_Script_TimeCapsuleClosed
	goto_if_set FLAG_ENGINE_TIME_CAPSULE, Pokecenter2F_Script_TimeCapsuleClosed
	@ TODO(link): special SetBitsForTimeCapsuleRequest
	faceplayer
	message Pokecenter2F_Text_TimeCapsuleReceptionistIntro
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_TimeCapsule_Cancel
	@ TODO(link): special CheckTimeCapsuleCompatibility
	compare VAR_RESULT, 1
	goto_if_eq Pokecenter2F_LinkReceptionistScript_TimeCapsule_MonTooNew
	compare VAR_RESULT, 2
	goto_if_eq Pokecenter2F_LinkReceptionistScript_TimeCapsule_MonMoveTooNew
	compare VAR_RESULT, 3
	goto_if_eq Pokecenter2F_LinkReceptionistScript_TimeCapsule_MonHasMail
	message Pokecenter2F_Text_PleaseWait
	waitmessage
	@ TODO(link): special WaitForLinkedFriend
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_TimeCapsule_FriendNotReady
	message Pokecenter2F_Text_MustSaveGame
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_TimeCapsule_DidNotSave
	setvar VAR_RESULT, TRUE
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_TimeCapsule_DidNotSave
	message Pokecenter2F_Text_PleaseWait
	waitmessage
	@ TODO(link): special CheckLinkTimeout_Receptionist
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_TimeCapsule_LinkTimedOut
	@ TODO: readmem wOtherPlayerLinkMode
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_TimeCapsule_OK
	@ TODO(link): special CheckBothSelectedSameRoom
	message Pokecenter2F_Text_IncompatibleRooms
	waitmessage
	@ TODO(link): special CloseLink
	closemessage
	releaseall
	end

Pokecenter2F_Script_TimeCapsuleClosed::
	faceplayer
	message Pokecenter2F_Text_TimeCapsuleClosed
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Pokecenter2F_Text_TimeCapsuleReceptionistIntro:
	.string "Welcome to CABLE\n"
	.string "CLUB TIME CAPSULE.\p"
	.string "You can travel to\n"
	.string "the past and trade\l"
	.string "your POKéMON.\p"
	.string "Would you like to\n"
	.string "trade across time?$"

Pokecenter2F_LinkReceptionistScript_TimeCapsule_Cancel::
	@ TODO(link): special WaitForOtherPlayerToExit
	closemessage
	releaseall
	end

Pokecenter2F_LinkReceptionistScript_TimeCapsule_MonTooNew::
	message Pokecenter2F_Text_RejectNewMon
	waitmessage
	closemessage
	releaseall
	end

Pokecenter2F_LinkReceptionistScript_TimeCapsule_MonMoveTooNew::
	message Pokecenter2F_Text_RejectMonWithNewMove
	waitmessage
	closemessage
	releaseall
	end

Pokecenter2F_LinkReceptionistScript_TimeCapsule_MonHasMail::
	message Pokecenter2F_Text_RejectMonWithMail
	waitmessage
	closemessage
	releaseall
	end

Pokecenter2F_LinkReceptionistScript_TimeCapsule_FriendNotReady::
	@ TODO(link): special WaitForOtherPlayerToExit
	message Pokecenter2F_YourFriendIsNotReadyText
	waitmessage
	closemessage
	releaseall
	end

Pokecenter2F_LinkReceptionistScript_TimeCapsule_DidNotSave::
	message Pokecenter2F_Text_PleaseComeAgain
	waitmessage
	goto Pokecenter2F_LinkReceptionistScript_TimeCapsule_Cancel

Pokecenter2F_LinkReceptionistScript_TimeCapsule_LinkTimedOut::
	message Pokecenter2F_Text_LinkTimedOut
	waitmessage
	goto Pokecenter2F_LinkReceptionistScript_TimeCapsule_Cancel

Pokecenter2F_LinkReceptionistScript_TimeCapsule_OK::
	@ TODO(link): special EnterTimeCapsule
	message Pokecenter2F_Text_PleaseComeIn
	waitmessage
	waitbuttonpress
	closemessage
	call Pokecenter2F_TimeCapsuleScript_CheckPlayerGender_Call
	releaseall
	end

Pokecenter2F_Text_TimeCapsuleClosed:
	.string "I'm sorry--the\n"
	.string "TIME CAPSULE is\l"
	.string "being adjusted.$"

Pokecenter2F_Text_RejectNewMon:
	.string "(Text RejectNewMon: text not ported yet)$"

Pokecenter2F_Text_RejectMonWithNewMove:
	.string "(Text RejectMonWithNewMove: text not ported yet)$"

Pokecenter2F_Text_RejectMonWithMail:
	.string "(Text RejectMonWithMail: text not ported yet)$"

Pokecenter2F_TimeCapsuleScript_CheckPlayerGender_Call::
	checkplayergender
	compare VAR_RESULT, FALSE
	goto_if_ne Pokecenter2F_TimeCapsuleScript_CheckPlayerGender_Female_Call
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 2
	goto_if_eq Pokecenter2F_TimeCapsuleScript_CheckPlayerGender_MaleFacingLeft_Call
	compare VAR_RESULT, 3
	goto_if_eq Pokecenter2F_TimeCapsuleScript_CheckPlayerGender_MaleFacingRight_Call
	applymovement VAR_LAST_TALKED, Pokecenter2FMovementData_ReceptionistStepsLeftLooksDown
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerTakesTwoStepsUp_2
	waitmovement 0
	return

Pokecenter2F_TimeCapsuleScript_CheckPlayerGender_Female_Call::
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 3
	goto_if_eq Pokecenter2F_TimeCapsuleScript_CheckPlayerGender_FemaleFacingRight_Call
	compare VAR_RESULT, 2
	goto_if_eq Pokecenter2F_TimeCapsuleScript_CheckPlayerGender_FemaleFacingLeft_Call
	applymovement VAR_LAST_TALKED, Pokecenter2FMovementData_ReceptionistStepsLeftLooksRight_2
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerTakesOneStepUp_2
	waitmovement 0
	goto Pokecenter2F_TimeCapsuleScript_CheckPlayerGender_FemaleContinue_Call

Pokecenter2F_TimeCapsuleScript_CheckPlayerGender_MaleFacingLeft_Call::
	applymovement VAR_LAST_TALKED, Pokecenter2FMovementData_ReceptionistStepsLeftLooksDown
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerWalksLeftAndUp
	waitmovement 0
	return

Pokecenter2F_TimeCapsuleScript_CheckPlayerGender_MaleFacingRight_Call::
	applymovement VAR_LAST_TALKED, Pokecenter2FMovementData_ReceptionistStepsRightLooksDown
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerWalksRightAndUp
	waitmovement 0
	return

Pokecenter2FMovementData_ReceptionistStepsLeftLooksDown:
	walk_slow_left
	face_down
	step_end

Pokecenter2FMovementData_PlayerTakesTwoStepsUp_2:
	walk_up
	walk_up
	step_end

Pokecenter2F_TimeCapsuleScript_CheckPlayerGender_FemaleFacingRight_Call::
	applymovement VAR_LAST_TALKED, Pokecenter2FMovementData_ReceptionistStepsRightLooksLeft_2
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerTakesOneStepRight
	waitmovement 0
	goto Pokecenter2F_TimeCapsuleScript_CheckPlayerGender_FemaleContinue_Call

Pokecenter2F_TimeCapsuleScript_CheckPlayerGender_FemaleFacingLeft_Call::
	applymovement VAR_LAST_TALKED, Pokecenter2FMovementData_ReceptionistStepsLeftLooksRight_2
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerTakesOneStepLeft
	waitmovement 0
	goto Pokecenter2F_TimeCapsuleScript_CheckPlayerGender_FemaleContinue_Call

Pokecenter2FMovementData_ReceptionistStepsLeftLooksRight_2:
	walk_slow_left
	face_right
	step_end

Pokecenter2FMovementData_PlayerTakesOneStepUp_2:
	walk_up
	step_end

Pokecenter2F_TimeCapsuleScript_CheckPlayerGender_FemaleContinue_Call::
	message Pokecenter2F_Text_OhPleaseWait
	waitmessage
	waitbuttonpress
	closemessage
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 1
	goto_if_ne Pokecenter2F_TimeCapsuleScript_CheckPlayerGender_FemaleChangeApperance_Call
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	goto Pokecenter2F_TimeCapsuleScript_CheckPlayerGender_FemaleChangeApperance_Call

Pokecenter2FMovementData_PlayerWalksLeftAndUp:
	walk_left
	walk_up
	step_end

Pokecenter2FMovementData_ReceptionistStepsRightLooksDown:
	walk_slow_right
	face_down
	step_end

Pokecenter2FMovementData_PlayerWalksRightAndUp:
	walk_right
	walk_up
	step_end

Pokecenter2FMovementData_ReceptionistStepsRightLooksLeft_2:
	walk_slow_right
	face_left
	step_end

Pokecenter2FMovementData_PlayerTakesOneStepRight:
	walk_right
	step_end

Pokecenter2FMovementData_PlayerTakesOneStepLeft:
	walk_left
	step_end

Pokecenter2F_TimeCapsuleScript_CheckPlayerGender_FemaleChangeApperance_Call::
	message Pokecenter2F_Text_ChangeTheLook
	waitmessage
	waitbuttonpress
	closemessage
	playse SE_M_HEAL_BELL
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerSpinsClockwiseEndsFacingRight
	waitmovement 0
	setvar VAR_RESULT, 128
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerSpinsClockwiseEndsFacingDown
	waitmovement 0
	@ TODO: faceobject PLAYER, POKECENTER2F_TIME_CAPSULE_RECEPTIONIST
	setflag FLAG_ENGINE_KRIS_IN_CABLE_CLUB
	message Pokecenter2F_Text_LikeTheLook
	waitmessage
	waitbuttonpress
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerTakesOneStepUp_2
	waitmovement 0
	return

Pokecenter2FMovementData_PlayerSpinsClockwiseEndsFacingDown:
	face_down
	face_left
	face_up
	face_right
	face_down
	step_end

Pokecenter2FOfficerScript::
	lock
	faceplayer
	goto_if_set FLAG_MYSTERY_GIFT_DELIVERY_GUY, Pokecenter2FOfficerScript_AlreadyGotGift
	message Pokecenter2F_Text_MysteryGiftDeliveryGuy_Intro
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2FOfficerScript_RefusedGift
	message Pokecenter2F_Text_MysteryGiftDeliveryGuy_HereYouGo
	waitmessage
	waitbuttonpress
	waitse
	@ TODO(link): special GetMysteryGiftItem
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2FOfficerScript_BagIsFull
	setflag FLAG_MYSTERY_GIFT_DELIVERY_GUY
	goto Pokecenter2FOfficerScript_AlreadyGotGift

Pokecenter2FOfficerScript_AlreadyGotGift::
	message Pokecenter2F_Text_MysteryGiftDeliveryGuy_Outro
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Pokecenter2F_Text_MysteryGiftDeliveryGuy_Intro:
	.string "Hello! You're\n"
	.string "{PLAYER}, right?\p"
	.string "I have some-\n"
	.string "thing for you.$"

Pokecenter2FOfficerScript_RefusedGift::
	message Pokecenter2F_Text_MysteryGiftDeliveryGuy_SaidNo
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Pokecenter2F_Text_MysteryGiftDeliveryGuy_HereYouGo:
	.string "Here you go!$"

Pokecenter2FOfficerScript_BagIsFull::
	message Pokecenter2F_Text_MysteryGiftDeliveryGuy_NoRoom
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Pokecenter2F_Text_MysteryGiftDeliveryGuy_Outro:
	.string "We hope to serve\n"
	.string "you again.$"

Pokecenter2F_Text_MysteryGiftDeliveryGuy_SaidNo:
	.string "No? That's very\n"
	.string "strange…$"

Pokecenter2F_Text_MysteryGiftDeliveryGuy_NoRoom:
	.string "Oh, you have no\n"
	.string "space for this.\p"
	.string "Stop in at any\n"
	.string "POKéMON CENTER\p"
	.string "across the country\n"
	.string "to pick it up.$"

Pokecenter2FLinkRecordSign::
	lockall
	@ TODO(link): special DisplayLinkRecord
	closemessage
	releaseall
	end
