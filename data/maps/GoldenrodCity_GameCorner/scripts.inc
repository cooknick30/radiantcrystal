GoldenrodCity_GameCorner_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodGameCornerMoveTutorCallback_Callback
	.byte 0


GoldenrodGameCornerCooltrainerFScript::
	msgbox GoldenrodGameCornerCooltrainerFScript_Text_0, MSGBOX_NPC
	return


GoldenrodGameCornerLeftTheirDrinkScript::
	msgbox GoldenrodGameCornerLeftTheirDrinkScript_Text_0, MSGBOX_SIGN
	return


GoldenrodGameCornerMoveTutorCallback_Callback::
	goto_if_unset FLAG_BEAT_ELITE_FOUR, GoldenrodGameCornerMoveTutorCallback_finish_Callback
	checkitem ITEM_COIN_CASE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodGameCornerMoveTutorCallback_move_tutor_inside_Callback
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 3
	goto_if_eq GoldenrodGameCornerMoveTutorCallback_move_tutor_outside_Callback
	compare VAR_RESULT, 6
	goto_if_eq GoldenrodGameCornerMoveTutorCallback_move_tutor_outside_Callback
	goto GoldenrodGameCornerMoveTutorCallback_move_tutor_inside_Callback

GoldenrodGameCornerMoveTutorCallback_finish_Callback::
	end

GoldenrodGameCornerMoveTutorCallback_move_tutor_inside_Callback::
	clearflag FLAG_GOLDENROD_GAME_CORNER_MOVE_TUTOR
	end

GoldenrodGameCornerMoveTutorCallback_move_tutor_outside_Callback::
	goto_if_set FLAG_ENGINE_DAILY_MOVE_TUTOR, GoldenrodGameCornerMoveTutorCallback_finish_Callback
	setflag FLAG_GOLDENROD_GAME_CORNER_MOVE_TUTOR
	goto GoldenrodGameCornerMoveTutorCallback_finish_Callback

GoldenrodGameCornerCoinVendorScript::
	lock
	goto Crystal_Std_GameCornerCoinVendorScript

GoldenrodGameCornerTMVendorScript::
	lock
	faceplayer
	message GoldenrodGameCornerPrizeVendorIntroText
	waitmessage
	waitbuttonpress
	checkitem ITEM_COIN_CASE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodGameCornerPrizeVendor_NoCoinCaseScript
	message GoldenrodGameCornerPrizeVendorWhichPrizeText
	waitmessage
	goto GoldenrodGameCornerTMVendor_LoopScript

GoldenrodGameCornerPrizeVendorIntroText:
	.string "Welcome!\p"
	.string "We exchange your\n"
	.string "game coins for\l"
	.string "fabulous prizes!$"

GoldenrodGameCornerPrizeVendor_NoCoinCaseScript::
	message GoldenrodGameCornerPrizeVendorNoCoinCaseText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodGameCornerPrizeVendorWhichPrizeText:
	.string "Which prize would\n"
	.string "you like?$"

GoldenrodGameCornerTMVendor_LoopScript::
	@ TODO: special DisplayCoinCaseBalance
	@ TODO: loadmenu GoldenrodGameCornerTMVendorMenuHeader
	@ TODO: verticalmenu
	@ TODO: closewindow
	compare VAR_RESULT, 1
	goto_if_eq GoldenrodGameCornerTMVendor_LoopScript_Thunder
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodGameCornerTMVendor_LoopScript_Blizzard
	compare VAR_RESULT, 3
	goto_if_eq GoldenrodGameCornerTMVendor_LoopScript_FireBlast
	goto GoldenrodGameCornerPrizeVendor_CancelPurchaseScript

GoldenrodGameCornerPrizeVendorNoCoinCaseText:
	.string "Oh? You don't have\n"
	.string "a COIN CASE.$"

GoldenrodGameCornerTMVendor_LoopScript_Thunder::
	@ TODO: checkcoins GOLDENRODGAMECORNER_TM25_COINS
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodGameCornerPrizeVendor_NotEnoughCoinsScript
	bufferitemname 0, ITEM_TM25_THUNDER
	call GoldenrodGameCornerPrizeVendor_ConfirmPurchaseScript_Call
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodGameCornerPrizeVendor_CancelPurchaseScript
	additem ITEM_TM25_THUNDER, 1
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodGameCornerPrizeMonVendor_NoRoomForPrizeScript
	@ TODO: takecoins GOLDENRODGAMECORNER_TM25_COINS
	goto GoldenrodGameCornerTMVendor_FinishScript

GoldenrodGameCornerTMVendor_LoopScript_Blizzard::
	@ TODO: checkcoins GOLDENRODGAMECORNER_TM14_COINS
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodGameCornerPrizeVendor_NotEnoughCoinsScript
	bufferitemname 0, ITEM_TM14_BLIZZARD
	call GoldenrodGameCornerPrizeVendor_ConfirmPurchaseScript_Call
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodGameCornerPrizeVendor_CancelPurchaseScript
	additem ITEM_TM14_BLIZZARD, 1
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodGameCornerPrizeMonVendor_NoRoomForPrizeScript
	@ TODO: takecoins GOLDENRODGAMECORNER_TM14_COINS
	goto GoldenrodGameCornerTMVendor_FinishScript

GoldenrodGameCornerTMVendor_LoopScript_FireBlast::
	@ TODO: checkcoins GOLDENRODGAMECORNER_TM38_COINS
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodGameCornerPrizeVendor_NotEnoughCoinsScript
	bufferitemname 0, ITEM_TM38_FIRE_BLAST
	call GoldenrodGameCornerPrizeVendor_ConfirmPurchaseScript_Call
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodGameCornerPrizeVendor_CancelPurchaseScript
	additem ITEM_TM38_FIRE_BLAST, 1
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodGameCornerPrizeMonVendor_NoRoomForPrizeScript
	@ TODO: takecoins GOLDENRODGAMECORNER_TM38_COINS
	goto GoldenrodGameCornerTMVendor_FinishScript

GoldenrodGameCornerPrizeVendor_CancelPurchaseScript::
	message GoldenrodGameCornerPrizeVendorQuitText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodGameCornerPrizeVendor_NotEnoughCoinsScript::
	message GoldenrodGameCornerPrizeVendorNeedMoreCoinsText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodGameCornerPrizeVendor_ConfirmPurchaseScript_Call::
	message GoldenrodGameCornerPrizeVendorConfirmPrizeText
	waitmessage
	yesnobox 20, 8
	return

GoldenrodGameCornerPrizeMonVendor_NoRoomForPrizeScript::
	message GoldenrodGameCornerPrizeVendorNoMoreRoomText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodGameCornerTMVendor_FinishScript::
	waitse
	playse SE_SHOP
	message GoldenrodGameCornerPrizeVendorHereYouGoText
	waitmessage
	waitbuttonpress
	goto GoldenrodGameCornerTMVendor_LoopScript

GoldenrodGameCornerPrizeVendorQuitText:
	.string "OK. Please save\n"
	.string "your coins and\l"
	.string "come again!$"

GoldenrodGameCornerPrizeVendorNeedMoreCoinsText:
	.string "Sorry! You need\n"
	.string "more coins.$"

GoldenrodGameCornerPrizeVendorConfirmPrizeText:
	.string "{STR_VAR_1}.\n"
	.string "Is that right?$"

GoldenrodGameCornerPrizeVendorNoMoreRoomText:
	.string "Sorry. You can't\n"
	.string "carry any more.$"

GoldenrodGameCornerPrizeVendorHereYouGoText:
	.string "Here you go!$"

GoldenrodGameCornerPrizeMonVendorScript::
	lock
	faceplayer
	message GoldenrodGameCornerPrizeVendorIntroText
	waitmessage
	waitbuttonpress
	checkitem ITEM_COIN_CASE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodGameCornerPrizeVendor_NoCoinCaseScript
	goto GoldenrodGameCornerPrizeMonVendorScript_loop

GoldenrodGameCornerPrizeMonVendorScript_loop::
	message GoldenrodGameCornerPrizeVendorWhichPrizeText
	waitmessage
	@ TODO: special DisplayCoinCaseBalance
	@ TODO: loadmenu .MenuHeader
	@ TODO: verticalmenu
	@ TODO: closewindow
	compare VAR_RESULT, 1
	goto_if_eq GoldenrodGameCornerPrizeMonVendorScript_Abra
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodGameCornerPrizeMonVendorScript_Cubone
	compare VAR_RESULT, 3
	goto_if_eq GoldenrodGameCornerPrizeMonVendorScript_Wobbuffet
	goto GoldenrodGameCornerPrizeVendor_CancelPurchaseScript

GoldenrodGameCornerPrizeMonVendorScript_Abra::
	@ TODO: checkcoins GOLDENRODGAMECORNER_ABRA_COINS
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodGameCornerPrizeVendor_NotEnoughCoinsScript
	getpartysize
	compare VAR_RESULT, 6
	goto_if_eq GoldenrodGameCornerPrizeMonVendor_NoRoomForPrizeScript
	bufferspeciesname 0, SPECIES_ABRA
	call GoldenrodGameCornerPrizeVendor_ConfirmPurchaseScript_Call
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodGameCornerPrizeVendor_CancelPurchaseScript
	waitse
	playse SE_SHOP
	message GoldenrodGameCornerPrizeVendorHereYouGoText
	waitmessage
	waitbuttonpress
	setvar VAR_RESULT, 63
	@ TODO: special GameCornerPrizeMonCheckDex
	givemon SPECIES_ABRA, 5, ITEM_NONE
	call Crystal_EventScript_GivePokeResult
	@ TODO: takecoins GOLDENRODGAMECORNER_ABRA_COINS
	goto GoldenrodGameCornerPrizeMonVendorScript_loop

GoldenrodGameCornerPrizeMonVendorScript_Cubone::
	@ TODO: checkcoins GOLDENRODGAMECORNER_CUBONE_COINS
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodGameCornerPrizeVendor_NotEnoughCoinsScript
	getpartysize
	compare VAR_RESULT, 6
	goto_if_eq GoldenrodGameCornerPrizeMonVendor_NoRoomForPrizeScript
	bufferspeciesname 0, SPECIES_CUBONE
	call GoldenrodGameCornerPrizeVendor_ConfirmPurchaseScript_Call
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodGameCornerPrizeVendor_CancelPurchaseScript
	waitse
	playse SE_SHOP
	message GoldenrodGameCornerPrizeVendorHereYouGoText
	waitmessage
	waitbuttonpress
	setvar VAR_RESULT, 104
	@ TODO: special GameCornerPrizeMonCheckDex
	givemon SPECIES_CUBONE, 15, ITEM_NONE
	call Crystal_EventScript_GivePokeResult
	@ TODO: takecoins GOLDENRODGAMECORNER_CUBONE_COINS
	goto GoldenrodGameCornerPrizeMonVendorScript_loop

GoldenrodGameCornerPrizeMonVendorScript_Wobbuffet::
	@ TODO: checkcoins GOLDENRODGAMECORNER_WOBBUFFET_COINS
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodGameCornerPrizeVendor_NotEnoughCoinsScript
	getpartysize
	compare VAR_RESULT, 6
	goto_if_eq GoldenrodGameCornerPrizeMonVendor_NoRoomForPrizeScript
	bufferspeciesname 0, SPECIES_WOBBUFFET
	call GoldenrodGameCornerPrizeVendor_ConfirmPurchaseScript_Call
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodGameCornerPrizeVendor_CancelPurchaseScript
	waitse
	playse SE_SHOP
	message GoldenrodGameCornerPrizeVendorHereYouGoText
	waitmessage
	waitbuttonpress
	setvar VAR_RESULT, 202
	@ TODO: special GameCornerPrizeMonCheckDex
	givemon SPECIES_WOBBUFFET, 15, ITEM_NONE
	call Crystal_EventScript_GivePokeResult
	@ TODO: takecoins GOLDENRODGAMECORNER_WOBBUFFET_COINS
	goto GoldenrodGameCornerPrizeMonVendorScript_loop

GoldenrodGameCornerPharmacistScript::
	lock
	faceplayer
	message GoldenrodGameCornerPharmacistText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject VAR_LAST_TALKED, DIR_WEST
	releaseall
	end

GoldenrodGameCornerPharmacistText:
	.string "(GoldenrodGameCornerPharmacistText: text not ported yet)$"

GoldenrodGameCornerPokefanM1Script::
	lock
	faceplayer
	message GoldenrodGameCornerPokefanM1Text
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 6, DIR_EAST
	releaseall
	end

GoldenrodGameCornerPokefanM1Text:
	.string "(GoldenrodGameCornerPokefanM1Text: text not ported yet)$"

GoldenrodGameCornerCooltrainerMScript::
	lock
	faceplayer
	message GoldenrodGameCornerCooltrainerMText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 7, DIR_WEST
	releaseall
	end

GoldenrodGameCornerCooltrainerMText:
	.string "(GoldenrodGameCornerCooltrainerMText: text not ported yet)$"

GoldenrodGameCornerPokefanFScript::
	lock
	faceplayer
	message GoldenrodGameCornerPokefanFText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 8, DIR_EAST
	releaseall
	end

GoldenrodGameCornerPokefanFText:
	.string "(GoldenrodGameCornerPokefanFText: text not ported yet)$"

GoldenrodGameCornerGentlemanScript::
	lock
	faceplayer
	message GoldenrodGameCornerGentlemanText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 10, DIR_EAST
	releaseall
	end

GoldenrodGameCornerGentlemanText:
	.string "I taught BLIZZARD\n"
	.string "to my POKéMON.\p"
	.string "It was hard to get\n"
	.string "enough coins for\p"
	.string "it, but it was\n"
	.string "worth it.$"

GoldenrodGameCornerPokefanM2Script::
	lock
	faceplayer
	message GoldenrodGameCornerPokefanM2Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodGameCornerPokefanM2Text:
	.string "(GoldenrodGameCornerPokefanM2Text: text not ported yet)$"

GoldenrodGameCorner_MoveTutorInsideScript::
	lock
	faceplayer
	message GoldenrodGameCorner_MoveTutorInsideText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 12, DIR_EAST
	releaseall
	end

GoldenrodGameCorner_MoveTutorInsideText:
	.string "Wahahah! The coins\n"
	.string "keep rolling in!$"

GoldenrodGameCornerSlotsMachineScript::
	lockall
	random 6
	compare VAR_RESULT, 0
	goto_if_eq GoldenrodGameCornerLuckySlotsMachineScript
	setvar VAR_RESULT, 0
	@ TODO: special SlotMachine
	closemessage
	releaseall
	end

GoldenrodGameCornerLuckySlotsMachineScript::
	setvar VAR_RESULT, 1
	@ TODO: special SlotMachine
	closemessage
	releaseall
	end

GoldenrodGameCornerCardFlipMachineScript::
	lockall
	@ TODO: special CardFlip
	closemessage
	releaseall
	end

GoldenrodGameCornerCooltrainerFScript_Text_0:
	.string "I won't quit until\n"
	.string "I win!$"

GoldenrodGameCornerLeftTheirDrinkScript_Text_0:
	.string "Someone left their\n"
	.string "drink.\p"
	.string "It smells sweet.$"
