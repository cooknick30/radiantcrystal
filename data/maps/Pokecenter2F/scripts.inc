Pokecenter2F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Pokecenter2F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

Pokecenter2F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_POKECENTER_2F, SCENE_POKECENTER2F_LEAVE_TRADE_CENTER, Pokecenter2FLeaveTradeCenterScene
	map_script_2 VAR_SCENE_POKECENTER_2F, SCENE_POKECENTER2F_LEAVE_COLOSSEUM, Pokecenter2FLeaveColosseumScene
	map_script_2 VAR_SCENE_POKECENTER_2F, SCENE_POKECENTER2F_LEAVE_TIME_CAPSULE, Pokecenter2FLeaveTimeCapsuleScene
	map_script_2 VAR_SCENE_POKECENTER_2F, SCENE_POKECENTER2F_LEAVE_MOBILE_TRADE_ROOM, Pokecenter2FLeaveMobileTradeRoomScene
	map_script_2 VAR_SCENE_POKECENTER_2F, SCENE_POKECENTER2F_LEAVE_MOBILE_BATTLE_ROOM, Pokecenter2FLeaveMobileBattleRoomScene
	.2byte 0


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

@ FireRed's room. The attendants stay behind the counter, and the way to a link
@ room is the gate in the counter left of its attendant: (5,3) for the Trade
@ Center's door (5,1), (9,3) for the Colosseum's (9,1). The Time Capsule has no
@ door of its own in this room and uses the Trade Center's. Nobody gets this
@ far in this version (the attendants find no link partner), so the walks in
@ and out are kept in step with the room, not played.
Pokecenter2F_OpenTradeGate_Call::
	setmetatile 5, 3, METATILE_PokemonCenter_Floor_ShadeLeft, FALSE
	special DrawWholeMapView
	return

Pokecenter2F_CloseTradeGate_Call::
	setmetatile 5, 3, METATILE_PokemonCenter_CounterBarrier, TRUE
	special DrawWholeMapView
	return

Pokecenter2F_OpenColosseumGate_Call::
	setmetatile 9, 3, METATILE_PokemonCenter_Floor_ShadeLeft, FALSE
	special DrawWholeMapView
	return

Pokecenter2F_CloseColosseumGate_Call::
	setmetatile 9, 3, METATILE_PokemonCenter_CounterBarrier, TRUE
	special DrawWholeMapView
	return

@ the gate left of the attendant the player spoke to
Pokecenter2F_OpenGate_Call::
	compare VAR_LAST_TALKED, 2
	goto_if_eq Pokecenter2F_OpenColosseumGate_Call
	goto Pokecenter2F_OpenTradeGate_Call

Pokecenter2FMovementData_AttendantLooksLeft:
	face_left
	step_end

Pokecenter2FMovementData_AttendantLooksRight:
	face_right
	step_end

Pokecenter2FMovementData_AttendantLooksDown:
	face_down
	step_end

Pokecenter2F_Script_WalkOutOfLinkTradeRoom_Call::
	call Pokecenter2F_OpenTradeGate_Call
	goto_if_set FLAG_ENGINE_KRIS_IN_CABLE_CLUB, Pokecenter2F_Script_WalkOutOfLinkTradeRoom_Female_Call
	applymovement 1, Pokecenter2FMovementData_AttendantLooksLeft
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerTakesThreeStepsDown
	waitmovement 0
	call Pokecenter2F_CloseTradeGate_Call
	applymovement 1, Pokecenter2FMovementData_AttendantLooksDown
	waitmovement 0
	return

Pokecenter2F_Script_WalkOutOfLinkTradeRoom_Female_Call::
	applymovement 1, Pokecenter2FMovementData_AttendantLooksLeft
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
	call Pokecenter2F_CloseTradeGate_Call
	applymovement 1, Pokecenter2FMovementData_AttendantLooksDown
	waitmovement 0
	return

Pokecenter2FMovementData_PlayerTakesThreeStepsDown:
	walk_down
	walk_down
	walk_down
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
	call Pokecenter2F_OpenColosseumGate_Call
	goto_if_set FLAG_ENGINE_KRIS_IN_CABLE_CLUB, Pokecenter2F_Script_WalkOutOfLinkBattleRoom_Female_Call
	applymovement 2, Pokecenter2FMovementData_AttendantLooksLeft
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerTakesThreeStepsDown
	waitmovement 0
	call Pokecenter2F_CloseColosseumGate_Call
	applymovement 2, Pokecenter2FMovementData_AttendantLooksDown
	waitmovement 0
	return

Pokecenter2F_Script_WalkOutOfLinkBattleRoom_Female_Call::
	applymovement 2, Pokecenter2FMovementData_AttendantLooksLeft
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
	call Pokecenter2F_CloseColosseumGate_Call
	applymovement 2, Pokecenter2FMovementData_AttendantLooksDown
	waitmovement 0
	return

Pokecenter2FLeaveTimeCapsuleScene::
	lockall
	goto Pokecenter2F_Script_LeftTimeCapsule

Pokecenter2F_Script_LeftTimeCapsule::
	@ TODO(link): special WaitForOtherPlayerToExit
	call Pokecenter2F_OpenTradeGate_Call
	goto_if_set FLAG_ENGINE_KRIS_IN_CABLE_CLUB, Pokecenter2F_Script_LeftTimeCapsule_Female
	applymovement 3, Pokecenter2FMovementData_AttendantLooksRight
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerTakesThreeStepsDown
	waitmovement 0
	call Pokecenter2F_CloseTradeGate_Call
	applymovement 3, Pokecenter2FMovementData_AttendantLooksDown
	waitmovement 0
	goto Pokecenter2F_Script_LeftTimeCapsule_Done

Pokecenter2F_Script_LeftTimeCapsule_Female::
	applymovement 3, Pokecenter2FMovementData_AttendantLooksRight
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
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerTakesTwoStepsDown
	waitmovement 0
	call Pokecenter2F_CloseTradeGate_Call
	applymovement 3, Pokecenter2FMovementData_AttendantLooksDown
	waitmovement 0
	goto Pokecenter2F_Script_LeftTimeCapsule_Done

Pokecenter2FMovementData_PlayerTakesTwoStepsDown:
	walk_down
	walk_down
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
	call Pokecenter2F_OpenTradeGate_Call
	applymovement 1, Pokecenter2FMovementData_AttendantLooksLeft
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerTakesThreeStepsDown
	waitmovement 0
	call Pokecenter2F_CloseTradeGate_Call
	applymovement 1, Pokecenter2FMovementData_AttendantLooksDown
	waitmovement 0
	return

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
	call Pokecenter2F_OpenColosseumGate_Call
	applymovement 2, Pokecenter2FMovementData_AttendantLooksLeft
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerTakesThreeStepsDown
	waitmovement 0
	call Pokecenter2F_CloseColosseumGate_Call
	applymovement 2, Pokecenter2FMovementData_AttendantLooksDown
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
	setvar VAR_RESULT, FALSE @ this version has no Mobile Adapter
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


Pokecenter2F_LinkReceptionistScript_Trade_Cancel::
	closemessage
	releaseall
	end

Pokecenter2F_LinkReceptionistScript_Trade_NoMobile::
	@ TODO(link): special SetBitsForLinkTradeRequest
	message Pokecenter2F_Text_PleaseWait
	waitmessage
	@ TODO(link): special WaitForLinkedFriend
	delay 60
	setvar VAR_RESULT, FALSE @ nobody is on the cable: Crystal's own answer when no friend is linked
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
	call Crystal_EventScript_WarpCheck
	releaseall
	end


Pokecenter2F_LinkReceptionistScript_Trade_Mobile::
	call Pokecenter2F_LinkReceptionistScript_Trade_Mobile_TrySave_Call
	compare VAR_RESULT, FALSE
	goto_if_ne Pokecenter2F_LinkReceptionistScript_Trade_Mobile_Abort
	call Pokecenter2F_BattleTradeMobile_WalkIn_Call
	call Crystal_EventScript_WarpCheck
	releaseall
	end



Pokecenter2F_LinkReceptionistScript_Trade_FriendNotReady::
	@ TODO(link): special WaitForOtherPlayerToExit
	message Pokecenter2F_YourFriendIsNotReadyText
	waitmessage
	closemessage
	releaseall
	end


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


Pokecenter2F_CheckGender_Call::
	call Pokecenter2F_OpenGate_Call
	checkplayergender
	compare VAR_RESULT, FALSE
	goto_if_ne Pokecenter2F_CheckGender_Female_Call
	applymovement VAR_LAST_TALKED, Pokecenter2FMovementData_AttendantLooksLeft
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerWalksThroughGateIntoRoom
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
	call Pokecenter2F_OpenGate_Call
	applymovement VAR_LAST_TALKED, Pokecenter2FMovementData_AttendantLooksLeft
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerWalksThroughGateIntoRoom
	waitmovement 0
	return

Pokecenter2F_LinkReceptionistScript_Trade_AbortLink::
	@ TODO(link): special WaitForOtherPlayerToExit
	goto Pokecenter2F_LinkReceptionistScript_Trade_Cancel




Pokecenter2F_CheckGender_Female_Call::
	applymovement VAR_LAST_TALKED, Pokecenter2FMovementData_AttendantLooksLeft
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerWalksThroughGate
	waitmovement 0
	message Pokecenter2F_Text_OhPleaseWait
	waitmessage
	waitbuttonpress
	closemessage
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	message Pokecenter2F_Text_ChangeTheLook
	waitmessage
	waitbuttonpress
	closemessage
	playse SE_M_HEAL_BELL
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerSpinsClockwiseEndsFacingRight
	waitmovement 0
	setvar VAR_RESULT, 128
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerSpinsClockwiseEndsFacingRight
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

Pokecenter2FMovementData_PlayerWalksThroughGateIntoRoom:
	walk_left
	walk_up
	walk_up
	walk_up
	step_end

Pokecenter2FMovementData_PlayerWalksThroughGate:
	walk_left
	walk_up
	walk_up
	step_end

Pokecenter2F_LinkReceptionistScript_Trade_Mobile_DidNotSave_Call::
	message Pokecenter2F_Text_PleaseComeAgain
	waitmessage
	closemessage
	setvar VAR_RESULT, 1
	return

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
	setvar VAR_RESULT, FALSE @ this version has no Mobile Adapter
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


Pokecenter2F_LinkReceptionistScript_Battle_Cancel::
	closemessage
	releaseall
	end

Pokecenter2F_LinkReceptionistScript_Battle_NoMobile::
	@ TODO(link): special SetBitsForBattleRequest
	message Pokecenter2F_Text_PleaseWait
	waitmessage
	@ TODO(link): special WaitForLinkedFriend
	delay 60
	setvar VAR_RESULT, FALSE @ nobody is on the cable: Crystal's own answer when no friend is linked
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
	call Crystal_EventScript_WarpCheck
	releaseall
	end


Pokecenter2F_LinkReceptionistScript_Battle_Mobile::
	call Pokecenter2F_LinkReceptionistScript_Battle_SelectThreeMons_Call
	compare VAR_RESULT, FALSE
	goto_if_eq Pokecenter2F_LinkReceptionistScript_Battle_Mobile_Abort
	call Pokecenter2F_LinkReceptionistScript_Battle_Mobile_TrySave_Call
	compare VAR_RESULT, FALSE
	goto_if_ne Pokecenter2F_LinkReceptionistScript_Battle_Mobile_Abort
	call Pokecenter2F_BattleTradeMobile_WalkIn_Call
	call Crystal_EventScript_WarpCheck
	releaseall
	end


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
	setvar VAR_RESULT, 0 @ nothing to check without a link
	compare VAR_RESULT, 1
	goto_if_eq Pokecenter2F_LinkReceptionistScript_TimeCapsule_MonTooNew
	compare VAR_RESULT, 2
	goto_if_eq Pokecenter2F_LinkReceptionistScript_TimeCapsule_MonMoveTooNew
	compare VAR_RESULT, 3
	goto_if_eq Pokecenter2F_LinkReceptionistScript_TimeCapsule_MonHasMail
	message Pokecenter2F_Text_PleaseWait
	waitmessage
	@ TODO(link): special WaitForLinkedFriend
	delay 60
	setvar VAR_RESULT, FALSE @ nobody is on the cable: Crystal's own answer when no friend is linked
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
	call Crystal_EventScript_WarpCheck
	releaseall
	end





Pokecenter2F_TimeCapsuleScript_CheckPlayerGender_Call::
	call Pokecenter2F_OpenTradeGate_Call
	checkplayergender
	compare VAR_RESULT, FALSE
	goto_if_ne Pokecenter2F_TimeCapsuleScript_CheckPlayerGender_Female_Call
	applymovement VAR_LAST_TALKED, Pokecenter2FMovementData_AttendantLooksRight
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerWalksAlongCounterIntoRoom
	waitmovement 0
	return

Pokecenter2F_TimeCapsuleScript_CheckPlayerGender_Female_Call::
	applymovement VAR_LAST_TALKED, Pokecenter2FMovementData_AttendantLooksRight
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Pokecenter2FMovementData_PlayerWalksAlongCounterThroughGate
	waitmovement 0
	goto Pokecenter2F_TimeCapsuleScript_CheckPlayerGender_FemaleContinue_Call

Pokecenter2FMovementData_PlayerWalksAlongCounterIntoRoom:
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	step_end

Pokecenter2FMovementData_PlayerWalksAlongCounterThroughGate:
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	step_end

Pokecenter2FMovementData_PlayerTakesOneStepUp_2:
	walk_up
	step_end

Pokecenter2F_TimeCapsuleScript_CheckPlayerGender_FemaleContinue_Call::
	message Pokecenter2F_Text_OhPleaseWait
	waitmessage
	waitbuttonpress
	closemessage
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	goto Pokecenter2F_TimeCapsuleScript_CheckPlayerGender_FemaleChangeApperance_Call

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
	setvar VAR_0x8004, OBJ_EVENT_ID_PLAYER
	setvar VAR_0x8005, 3
	special Crystal_FaceObject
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


Pokecenter2FOfficerScript_RefusedGift::
	message Pokecenter2F_Text_MysteryGiftDeliveryGuy_SaidNo
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Pokecenter2FOfficerScript_BagIsFull::
	message Pokecenter2F_Text_MysteryGiftDeliveryGuy_NoRoom
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end




Pokecenter2FLinkRecordSign::
	lockall
	@ TODO(link): special DisplayLinkRecord
	closemessage
	releaseall
	end
