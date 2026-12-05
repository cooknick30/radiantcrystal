MahoganyTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MahoganyTownFlypointCallback_Callback
	.byte 0


MahoganyTownFisherScript::
	msgbox MahoganyTownFisherScript_Text_0, MSGBOX_NPC
	return


MahoganyTownLassScript::
	msgbox MahoganyTownLassScript_Text_0, MSGBOX_NPC
	return


MahoganyTownSign::
	msgbox MahoganyTownSign_Text_0, MSGBOX_SIGN
	return


MahoganyTownRagecandybarSign::
	msgbox MahoganyTownRagecandybarSign_Text_0, MSGBOX_SIGN
	return


MahoganyGymSign::
	msgbox MahoganyGymSign_Text_0, MSGBOX_SIGN
	return


MahoganyTownPokecenterSign::
	msgbox MahoganyTownPokecenterSign_Text_0, MSGBOX_SIGN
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
	@ TODO: giveitem RAGECANDYBAR
	setvar VAR_RESULT, FALSE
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

MahoganyTown_RageCandyBarMerchantSoldOutText:
	.string "RAGECANDYBAR's\n"
	.string "sold out.\p"
	.string "I'm packing up.\n"
	.string "Don't bother me,\l"
	.string "kiddo.$"

MahoganyTown_RageCandyBarMerchantTryOneText:
	.string "Hiya, kid!\p"
	.string "I see you're new\n"
	.string "in MAHOGANY TOWN.\p"
	.string "Since you're new,\n"
	.string "you should try a\p"
	.string "yummy RAGECANDY-\n"
	.string "BAR!\p"
	.string "Right now, it can\n"
	.string "be yours for just\l"
	.string "¥300! Want one?$"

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

MahoganyTown_RageCandyBarMerchantSavorItText:
	.string "Good! Savor it!$"

MahoganyTown_RageCandyBarMerchantRefusedText:
	.string "Oh, fine then…$"

MahoganyTown_RageCandyBarMerchantNotEnoughMoneyText:
	.string "You don't have\n"
	.string "enough money.$"

MahoganyTown_RageCandyBarMerchantNoRoomText:
	.string "You don't have\n"
	.string "room for this.$"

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

MahoganyTownGrampsText:
	.string "Are you off to see\n"
	.string "the GYARADOS ram-\l"
	.string "page at the LAKE?$"

MahoganyTownGrampsText_ClearedRocketHideout:
	.string "MAGIKARP have\n"
	.string "returned to LAKE\l"
	.string "OF RAGE.\p"
	.string "That should be\n"
	.string "good news for the\l"
	.string "anglers there.$"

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

MahoganyTownFisherScript_Text_0:
	.string "Since you came\n"
	.string "this far, take the\p"
	.string "time to do some\n"
	.string "sightseeing.\p"
	.string "You should head\n"
	.string "north and check\p"
	.string "out LAKE OF RAGE\n"
	.string "right now.$"

MahoganyTownLassScript_Text_0:
	.string "Visit Grandma's\n"
	.string "shop. She sells\p"
	.string "stuff that nobody\n"
	.string "else has.$"

MahoganyTownSign_Text_0:
	.string "MAHOGANY TOWN\p"
	.string "Welcome to the\n"
	.string "Home of the Ninja$"

MahoganyTownRagecandybarSign_Text_0:
	.string "While visiting\n"
	.string "MAHOGANY TOWN, try\l"
	.string "a RAGECANDYBAR!$"

MahoganyGymSign_Text_0:
	.string "MAHOGANY TOWN\n"
	.string "POKéMON GYM\l"
	.string "LEADER: PRYCE\p"
	.string "The Teacher of\n"
	.string "Winter's Harshness$"

MahoganyTownPokecenterSign_Text_0:
	.string "Heal Your POKéMON!\n"
	.string "POKéMON CENTER$"
