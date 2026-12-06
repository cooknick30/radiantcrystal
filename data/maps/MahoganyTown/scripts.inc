MahoganyTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MahoganyTownFlypointCallback_Callback
	.byte 0


MahoganyTownFisherScript::
	msgbox MahoganyTown_Text_MahoganyTownFisherText, MSGBOX_NPC
	return


MahoganyTownLassScript::
	msgbox MahoganyTown_Text_MahoganyTownLassText, MSGBOX_NPC
	return


MahoganyTownSign::
	msgbox MahoganyTown_Text_MahoganyTownSignText, MSGBOX_SIGN
	return


MahoganyTownRagecandybarSign::
	msgbox MahoganyTown_Text_MahoganyTownRagecandybarSignText, MSGBOX_SIGN
	return


MahoganyGymSign::
	msgbox MahoganyTown_Text_MahoganyGymSignText, MSGBOX_SIGN
	return


MahoganyTownPokecenterSign::
	msgbox Crystal_StdText_PokecenterSignText, MSGBOX_SIGN
	return


MahoganyTownFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_MAHOGANY
	end

MahoganyTownPokefanMScript::
	lock
	faceplayer
	goto MahoganyTown_RageCandyBarMerchantScript

MahoganyTown_RageCandyBarMerchantScript::
	goto_if_set FLAG_CLEARED_ROCKET_HIDEOUT, MahoganyTown_RageCandyBarMerchantScript_ClearedRocketHideout
	call MahoganyTown_RageCandyBarMerchantScript_SellRageCandyBars_Call
	releaseall
	end

MahoganyTown_RageCandyBarMerchantScript_ClearedRocketHideout::
	message MahoganyTown_RageCandyBarMerchantSoldOutText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

MahoganyTown_RageCandyBarMerchantScript_SellRageCandyBars_Call::
	message MahoganyTown_RageCandyBarMerchantTryOneText
	waitmessage
	showmoneybox 0, 0, 0
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq MahoganyTown_RageCandyBarMerchantScript_Refused_Call
	checkmoney 300, 0
	compare VAR_RESULT, FALSE
	goto_if_eq MahoganyTown_RageCandyBarMerchantScript_NotEnoughMoney_Call
	additem ITEM_RAGECANDYBAR, 1
	compare VAR_RESULT, FALSE
	goto_if_eq MahoganyTown_RageCandyBarMerchantScript_NoRoom_Call
	waitse
	playse SE_SHOP
	removemoney 300, 0
	updatemoneybox 0, 0
	showmoneybox 0, 0, 0
	message MahoganyTown_RageCandyBarMerchantSavorItText
	waitmessage
	waitbuttonpress
	closemessage
	hidemoneybox
	return



MahoganyTown_RageCandyBarMerchantScript_Refused_Call::
	message MahoganyTown_RageCandyBarMerchantRefusedText
	waitmessage
	waitbuttonpress
	closemessage
	return

MahoganyTown_RageCandyBarMerchantScript_NotEnoughMoney_Call::
	message MahoganyTown_RageCandyBarMerchantNotEnoughMoneyText
	waitmessage
	waitbuttonpress
	closemessage
	return

MahoganyTown_RageCandyBarMerchantScript_NoRoom_Call::
	message MahoganyTown_RageCandyBarMerchantNoRoomText
	waitmessage
	waitbuttonpress
	closemessage
	return





MahoganyTownGrampsScript::
	lock
	faceplayer
	goto_if_set FLAG_CLEARED_ROCKET_HIDEOUT, MahoganyTownGrampsScript_ClearedRocketHideout
	message MahoganyTownGrampsText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

MahoganyTownGrampsScript_ClearedRocketHideout::
	message MahoganyTownGrampsText_ClearedRocketHideout
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



MahoganyTownTryARageCandyBarScript::
	lockall
	applymovement 1, Crystal_Movement_EmoteShock
	waitmovement 0
	applymovement 1, MahoganyTownRageCandyBarMerchantBlocksYouMovement
	waitmovement 0
	@ TODO: follow PLAYER, MAHOGANYTOWN_POKEFAN_M (no follow in this engine yet)
	applymovement OBJ_EVENT_ID_PLAYER, MahoganyTownPlayerStepLeftMovement
	waitmovement 0
	@ TODO: stopfollow (no follow in this engine yet)
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	call MahoganyTown_RageCandyBarMerchantScript_Call
	applymovement 1, MahoganyTownRageCandyBarMerchantReturnsMovement
	waitmovement 0
	releaseall
	end

MahoganyTownRageCandyBarMerchantBlocksYouMovement:
	walk_right
	walk_down
	face_left
	step_end

MahoganyTownPlayerStepLeftMovement:
	walk_left
	step_end

MahoganyTown_RageCandyBarMerchantScript_Call::
	goto_if_set FLAG_CLEARED_ROCKET_HIDEOUT, MahoganyTown_RageCandyBarMerchantScript_ClearedRocketHideout_Call
	call MahoganyTown_RageCandyBarMerchantScript_SellRageCandyBars_Call
	return

MahoganyTownRageCandyBarMerchantReturnsMovement:
	walk_up
	face_down
	step_end

MahoganyTown_RageCandyBarMerchantScript_ClearedRocketHideout_Call::
	message MahoganyTown_RageCandyBarMerchantSoldOutText
	waitmessage
	waitbuttonpress
	closemessage
	return
