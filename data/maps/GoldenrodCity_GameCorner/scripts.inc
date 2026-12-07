GoldenrodCity_GameCorner_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodGameCornerMoveTutorCallback_Callback
	.byte 0


GoldenrodGameCornerCooltrainerFScript::
	msgbox GoldenrodGameCorner_Text_GoldenrodGameCornerCooltrainerFText, MSGBOX_NPC
	return


GoldenrodGameCornerLeftTheirDrinkScript::
	msgbox GoldenrodGameCorner_Text_GoldenrodGameCornerLeftTheirDrinkText, MSGBOX_SIGN
	return


GoldenrodGameCornerMoveTutorCallback_Callback::
	call GoldenrodGameCorner_TimeOfDayObjects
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


GoldenrodGameCornerPrizeVendor_NoCoinCaseScript::
	message GoldenrodGameCornerPrizeVendorNoCoinCaseText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


GoldenrodGameCornerTMVendor_LoopScript::
	special Crystal_DisplayCoinCaseBalance
	multichoicedefault 0, 2, MULTI_CRYSTAL_GOLDENRODGAMECORNERTMVENDORMENUHEADER, 0, FALSE
	addvar VAR_RESULT, 1
	compare VAR_RESULT, 1
	goto_if_eq GoldenrodGameCornerTMVendor_LoopScript_Thunder
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodGameCornerTMVendor_LoopScript_Blizzard
	compare VAR_RESULT, 3
	goto_if_eq GoldenrodGameCornerTMVendor_LoopScript_FireBlast
	goto GoldenrodGameCornerPrizeVendor_CancelPurchaseScript


GoldenrodGameCornerTMVendor_LoopScript_Thunder::
	setvar VAR_0x8004, 5500
	specialvar VAR_RESULT, Crystal_CheckCoins
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodGameCornerPrizeVendor_NotEnoughCoinsScript
	bufferitemname 0, ITEM_TM25_THUNDER
	call GoldenrodGameCornerPrizeVendor_ConfirmPurchaseScript_Call
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodGameCornerPrizeVendor_CancelPurchaseScript
	additem ITEM_TM25_THUNDER, 1
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodGameCornerPrizeMonVendor_NoRoomForPrizeScript
	removecoins 5500
	goto GoldenrodGameCornerTMVendor_FinishScript

GoldenrodGameCornerTMVendor_LoopScript_Blizzard::
	setvar VAR_0x8004, 5500
	specialvar VAR_RESULT, Crystal_CheckCoins
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodGameCornerPrizeVendor_NotEnoughCoinsScript
	bufferitemname 0, ITEM_TM14_BLIZZARD
	call GoldenrodGameCornerPrizeVendor_ConfirmPurchaseScript_Call
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodGameCornerPrizeVendor_CancelPurchaseScript
	additem ITEM_TM14_BLIZZARD, 1
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodGameCornerPrizeMonVendor_NoRoomForPrizeScript
	removecoins 5500
	goto GoldenrodGameCornerTMVendor_FinishScript

GoldenrodGameCornerTMVendor_LoopScript_FireBlast::
	setvar VAR_0x8004, 5500
	specialvar VAR_RESULT, Crystal_CheckCoins
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodGameCornerPrizeVendor_NotEnoughCoinsScript
	bufferitemname 0, ITEM_TM38_FIRE_BLAST
	call GoldenrodGameCornerPrizeVendor_ConfirmPurchaseScript_Call
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodGameCornerPrizeVendor_CancelPurchaseScript
	additem ITEM_TM38_FIRE_BLAST, 1
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodGameCornerPrizeMonVendor_NoRoomForPrizeScript
	removecoins 5500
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
	special Crystal_DisplayCoinCaseBalance
	multichoicedefault 0, 2, MULTI_CRYSTAL_GOLDENRODGAMECORNERPRIZEMONVENDORSCRIPT_MENUHEADER, 0, FALSE
	addvar VAR_RESULT, 1
	compare VAR_RESULT, 1
	goto_if_eq GoldenrodGameCornerPrizeMonVendorScript_Abra
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodGameCornerPrizeMonVendorScript_Cubone
	compare VAR_RESULT, 3
	goto_if_eq GoldenrodGameCornerPrizeMonVendorScript_Wobbuffet
	goto GoldenrodGameCornerPrizeVendor_CancelPurchaseScript

GoldenrodGameCornerPrizeMonVendorScript_Abra::
	setvar VAR_0x8004, 100
	specialvar VAR_RESULT, Crystal_CheckCoins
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
	givemon SPECIES_ABRA, 5, ITEM_NONE
	setvar VAR_0x8004, SPECIES_ABRA
	call Crystal_EventScript_GivePokeResult
	removecoins 100
	goto GoldenrodGameCornerPrizeMonVendorScript_loop

GoldenrodGameCornerPrizeMonVendorScript_Cubone::
	setvar VAR_0x8004, 800
	specialvar VAR_RESULT, Crystal_CheckCoins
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
	givemon SPECIES_CUBONE, 15, ITEM_NONE
	setvar VAR_0x8004, SPECIES_CUBONE
	call Crystal_EventScript_GivePokeResult
	removecoins 800
	goto GoldenrodGameCornerPrizeMonVendorScript_loop

GoldenrodGameCornerPrizeMonVendorScript_Wobbuffet::
	setvar VAR_0x8004, 1500
	specialvar VAR_RESULT, Crystal_CheckCoins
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
	givemon SPECIES_WOBBUFFET, 15, ITEM_NONE
	setvar VAR_0x8004, SPECIES_WOBBUFFET
	call Crystal_EventScript_GivePokeResult
	removecoins 1500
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


GoldenrodGameCornerPokefanM2Script::
	lock
	faceplayer
	message GoldenrodGameCornerPokefanM2Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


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


GoldenrodGameCornerSlotsMachineScript::
	lockall
	random 6
	compare VAR_RESULT, 0
	goto_if_eq GoldenrodGameCornerLuckySlotsMachineScript
	setvar VAR_RESULT, 0
	call Crystal_EventScript_SlotMachine
	closemessage
	releaseall
	end

GoldenrodGameCornerLuckySlotsMachineScript::
	setvar VAR_RESULT, 1
	call Crystal_EventScript_SlotMachine
	closemessage
	releaseall
	end

GoldenrodGameCornerCardFlipMachineScript::
	lockall
	call Crystal_EventScript_CardFlip
	closemessage
	releaseall
	end

GoldenrodGameCorner_TimeOfDayObjects::
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_4
	specialvar VAR_RESULT, Crystal_GetTimeOfDay
	compare VAR_RESULT, TIME_DAY
	goto_if_eq GoldenrodGameCorner_TimeOfDayObjects_D
	compare VAR_RESULT, TIME_NIGHT
	goto_if_eq GoldenrodGameCorner_TimeOfDayObjects_N
	return
GoldenrodGameCorner_TimeOfDayObjects_D:
	clearflag FLAG_TEMP_3
	return
GoldenrodGameCorner_TimeOfDayObjects_N:
	clearflag FLAG_TEMP_4
	return
