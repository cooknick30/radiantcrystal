CeladonGameCornerPrizeRoom_MapScripts::
	.byte 0


CeladonGameCornerPrizeRoomGentlemanScript::
	msgbox CeladonGameCornerPrizeRoomGentlemanScript_Text_0, MSGBOX_NPC
	return


CeladonGameCornerPrizeRoomPharmacistScript::
	lock
	faceplayer
	message CeladonGameCornerPrizeRoomPharmacistText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeladonGameCornerPrizeRoomPharmacistText:
	.string "(CeladonGameCornerPrizeRoomPharmacistText: text not ported yet)$"

CeladonGameCornerPrizeRoomTMVendor::
	lockall
	faceplayer
	message CeladonGameCornerPrizeRoom_CeladonPrizeRoom_PrizeVendorIntroText
	waitmessage
	waitbuttonpress
	checkitem ITEM_COIN_CASE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq CeladonGameCornerPrizeRoom_CeladonPrizeRoom_NoCoinCase
	message CeladonGameCornerPrizeRoom_CeladonPrizeRoom_AskWhichPrizeText
	waitmessage
	goto CeladonGameCornerPrizeRoom_CeladonPrizeRoom_tmcounterloop

CeladonGameCornerPrizeRoom_CeladonPrizeRoom_PrizeVendorIntroText:
	.string "Welcome!\p"
	.string "We exchange your\n"
	.string "coins for fabulous\l"
	.string "prizes!$"

CeladonGameCornerPrizeRoom_CeladonPrizeRoom_NoCoinCase::
	message CeladonGameCornerPrizeRoom_CeladonPrizeRoom_NoCoinCaseText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeladonGameCornerPrizeRoom_CeladonPrizeRoom_AskWhichPrizeText:
	.string "Which prize would\n"
	.string "you like?$"

CeladonGameCornerPrizeRoom_CeladonPrizeRoom_tmcounterloop::
	@ TODO: special DisplayCoinCaseBalance
	@ TODO: loadmenu CeladonPrizeRoom_TMMenuHeader
	@ TODO: verticalmenu
	@ TODO: closewindow
	compare VAR_RESULT, 1
	goto_if_eq CeladonGameCornerPrizeRoom_CeladonPrizeRoom_tmcounterloop_DoubleTeam
	compare VAR_RESULT, 2
	goto_if_eq CeladonGameCornerPrizeRoom_CeladonPrizeRoom_tmcounterloop_Psychic
	compare VAR_RESULT, 3
	goto_if_eq CeladonGameCornerPrizeRoom_CeladonPrizeRoom_tmcounterloop_HyperBeam
	goto CeladonGameCornerPrizeRoom_CeladonPrizeRoom_CancelPurchaseScript

CeladonGameCornerPrizeRoom_CeladonPrizeRoom_NoCoinCaseText:
	.string "Oh? You don't have\n"
	.string "a COIN CASE.$"

CeladonGameCornerPrizeRoom_CeladonPrizeRoom_tmcounterloop_DoubleTeam::
	@ TODO: checkcoins CELADONGAMECORNERPRIZEROOM_TM32_COINS
	compare VAR_RESULT, 2
	goto_if_eq CeladonGameCornerPrizeRoom_CeladonPrizeRoom_notenoughcoins
	bufferitemname 0, ITEM_TM32_DOUBLE_TEAM
	call CeladonGameCornerPrizeRoom_CeladonPrizeRoom_askbuy_Call
	compare VAR_RESULT, FALSE
	goto_if_eq CeladonGameCornerPrizeRoom_CeladonPrizeRoom_CancelPurchaseScript
	additem ITEM_TM32_DOUBLE_TEAM, 1
	compare VAR_RESULT, FALSE
	goto_if_eq CeladonGameCornerPrizeRoom_CeladonPrizeRoom_notenoughroom
	@ TODO: takecoins CELADONGAMECORNERPRIZEROOM_TM32_COINS
	goto CeladonGameCornerPrizeRoom_CeladonPrizeRoom_purchased

CeladonGameCornerPrizeRoom_CeladonPrizeRoom_tmcounterloop_Psychic::
	@ TODO: checkcoins CELADONGAMECORNERPRIZEROOM_TM29_COINS
	compare VAR_RESULT, 2
	goto_if_eq CeladonGameCornerPrizeRoom_CeladonPrizeRoom_notenoughcoins
	@ TODO: getitemname STRING_BUFFER_3, TM_PSYCHIC_M
	call CeladonGameCornerPrizeRoom_CeladonPrizeRoom_askbuy_Call
	compare VAR_RESULT, FALSE
	goto_if_eq CeladonGameCornerPrizeRoom_CeladonPrizeRoom_CancelPurchaseScript
	@ TODO: giveitem TM_PSYCHIC_M
	setvar VAR_RESULT, FALSE
	compare VAR_RESULT, FALSE
	goto_if_eq CeladonGameCornerPrizeRoom_CeladonPrizeRoom_notenoughroom
	@ TODO: takecoins CELADONGAMECORNERPRIZEROOM_TM29_COINS
	goto CeladonGameCornerPrizeRoom_CeladonPrizeRoom_purchased

CeladonGameCornerPrizeRoom_CeladonPrizeRoom_tmcounterloop_HyperBeam::
	@ TODO: checkcoins CELADONGAMECORNERPRIZEROOM_TM15_COINS
	compare VAR_RESULT, 2
	goto_if_eq CeladonGameCornerPrizeRoom_CeladonPrizeRoom_notenoughcoins
	bufferitemname 0, ITEM_TM15_HYPER_BEAM
	call CeladonGameCornerPrizeRoom_CeladonPrizeRoom_askbuy_Call
	compare VAR_RESULT, FALSE
	goto_if_eq CeladonGameCornerPrizeRoom_CeladonPrizeRoom_CancelPurchaseScript
	additem ITEM_TM15_HYPER_BEAM, 1
	compare VAR_RESULT, FALSE
	goto_if_eq CeladonGameCornerPrizeRoom_CeladonPrizeRoom_notenoughroom
	@ TODO: takecoins CELADONGAMECORNERPRIZEROOM_TM15_COINS
	goto CeladonGameCornerPrizeRoom_CeladonPrizeRoom_purchased

CeladonGameCornerPrizeRoom_CeladonPrizeRoom_CancelPurchaseScript::
	message CeladonGameCornerPrizeRoom_CeladonPrizeRoom_ComeAgainText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeladonGameCornerPrizeRoom_CeladonPrizeRoom_notenoughcoins::
	message CeladonGameCornerPrizeRoom_CeladonPrizeRoom_NotEnoughCoinsText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeladonGameCornerPrizeRoom_CeladonPrizeRoom_askbuy_Call::
	message CeladonGameCornerPrizeRoom_CeladonPrizeRoom_ConfirmPurchaseText
	waitmessage
	yesnobox 20, 8
	return

CeladonGameCornerPrizeRoom_CeladonPrizeRoom_notenoughroom::
	message CeladonGameCornerPrizeRoom_CeladonPrizeRoom_NotEnoughRoomText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeladonGameCornerPrizeRoom_CeladonPrizeRoom_purchased::
	waitse
	playse SE_SHOP
	message CeladonGameCornerPrizeRoom_CeladonPrizeRoom_HereYouGoText
	waitmessage
	waitbuttonpress
	goto CeladonGameCornerPrizeRoom_CeladonPrizeRoom_tmcounterloop

CeladonGameCornerPrizeRoom_CeladonPrizeRoom_ComeAgainText:
	.string "Oh. Please come\n"
	.string "back with coins!$"

CeladonGameCornerPrizeRoom_CeladonPrizeRoom_NotEnoughCoinsText:
	.string "You don't have\n"
	.string "enough coins.$"

CeladonGameCornerPrizeRoom_CeladonPrizeRoom_ConfirmPurchaseText:
	.string "OK, so you wanted\n"
	.string "a {STR_VAR_1}?$"

CeladonGameCornerPrizeRoom_CeladonPrizeRoom_NotEnoughRoomText:
	.string "You have no room\n"
	.string "for it.$"

CeladonGameCornerPrizeRoom_CeladonPrizeRoom_HereYouGoText:
	.string "Here you go!$"

CeladonGameCornerPrizeRoomPokemonVendor::
	lockall
	faceplayer
	message CeladonGameCornerPrizeRoom_CeladonPrizeRoom_PrizeVendorIntroText
	waitmessage
	waitbuttonpress
	checkitem ITEM_COIN_CASE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq CeladonGameCornerPrizeRoom_CeladonPrizeRoom_NoCoinCase
	goto CeladonGameCornerPrizeRoomPokemonVendor_loop

CeladonGameCornerPrizeRoomPokemonVendor_loop::
	message CeladonGameCornerPrizeRoom_CeladonPrizeRoom_AskWhichPrizeText
	waitmessage
	@ TODO: special DisplayCoinCaseBalance
	@ TODO: loadmenu .MenuHeader
	@ TODO: verticalmenu
	@ TODO: closewindow
	compare VAR_RESULT, 1
	goto_if_eq CeladonGameCornerPrizeRoomPokemonVendor_Pikachu
	compare VAR_RESULT, 2
	goto_if_eq CeladonGameCornerPrizeRoomPokemonVendor_Porygon
	compare VAR_RESULT, 3
	goto_if_eq CeladonGameCornerPrizeRoomPokemonVendor_Larvitar
	goto CeladonGameCornerPrizeRoom_CeladonPrizeRoom_CancelPurchaseScript

CeladonGameCornerPrizeRoomPokemonVendor_Pikachu::
	@ TODO: checkcoins CELADONGAMECORNERPRIZEROOM_PIKACHU_COINS
	compare VAR_RESULT, 2
	goto_if_eq CeladonGameCornerPrizeRoom_CeladonPrizeRoom_notenoughcoins
	getpartysize
	compare VAR_RESULT, 6
	goto_if_eq CeladonGameCornerPrizeRoom_CeladonPrizeRoom_notenoughroom
	bufferspeciesname 0, SPECIES_PIKACHU
	call CeladonGameCornerPrizeRoom_CeladonPrizeRoom_askbuy_Call
	compare VAR_RESULT, FALSE
	goto_if_eq CeladonGameCornerPrizeRoom_CeladonPrizeRoom_CancelPurchaseScript
	waitse
	playse SE_SHOP
	message CeladonGameCornerPrizeRoom_CeladonPrizeRoom_HereYouGoText
	waitmessage
	waitbuttonpress
	setvar VAR_RESULT, 25
	@ TODO: special GameCornerPrizeMonCheckDex
	givemon SPECIES_PIKACHU, 25, ITEM_NONE
	call Crystal_EventScript_GivePokeResult
	@ TODO: takecoins CELADONGAMECORNERPRIZEROOM_PIKACHU_COINS
	goto CeladonGameCornerPrizeRoomPokemonVendor_loop

CeladonGameCornerPrizeRoomPokemonVendor_Porygon::
	@ TODO: checkcoins CELADONGAMECORNERPRIZEROOM_PORYGON_COINS
	compare VAR_RESULT, 2
	goto_if_eq CeladonGameCornerPrizeRoom_CeladonPrizeRoom_notenoughcoins
	getpartysize
	compare VAR_RESULT, 6
	goto_if_eq CeladonGameCornerPrizeRoom_CeladonPrizeRoom_notenoughroom
	bufferspeciesname 0, SPECIES_PORYGON
	call CeladonGameCornerPrizeRoom_CeladonPrizeRoom_askbuy_Call
	compare VAR_RESULT, FALSE
	goto_if_eq CeladonGameCornerPrizeRoom_CeladonPrizeRoom_CancelPurchaseScript
	waitse
	playse SE_SHOP
	message CeladonGameCornerPrizeRoom_CeladonPrizeRoom_HereYouGoText
	waitmessage
	waitbuttonpress
	setvar VAR_RESULT, 137
	@ TODO: special GameCornerPrizeMonCheckDex
	givemon SPECIES_PORYGON, 15, ITEM_NONE
	call Crystal_EventScript_GivePokeResult
	@ TODO: takecoins CELADONGAMECORNERPRIZEROOM_PORYGON_COINS
	goto CeladonGameCornerPrizeRoomPokemonVendor_loop

CeladonGameCornerPrizeRoomPokemonVendor_Larvitar::
	@ TODO: checkcoins CELADONGAMECORNERPRIZEROOM_LARVITAR_COINS
	compare VAR_RESULT, 2
	goto_if_eq CeladonGameCornerPrizeRoom_CeladonPrizeRoom_notenoughcoins
	getpartysize
	compare VAR_RESULT, 6
	goto_if_eq CeladonGameCornerPrizeRoom_CeladonPrizeRoom_notenoughroom
	bufferspeciesname 0, SPECIES_LARVITAR
	call CeladonGameCornerPrizeRoom_CeladonPrizeRoom_askbuy_Call
	compare VAR_RESULT, FALSE
	goto_if_eq CeladonGameCornerPrizeRoom_CeladonPrizeRoom_CancelPurchaseScript
	waitse
	playse SE_SHOP
	message CeladonGameCornerPrizeRoom_CeladonPrizeRoom_HereYouGoText
	waitmessage
	waitbuttonpress
	setvar VAR_RESULT, 246
	@ TODO: special GameCornerPrizeMonCheckDex
	givemon SPECIES_LARVITAR, 40, ITEM_NONE
	call Crystal_EventScript_GivePokeResult
	@ TODO: takecoins CELADONGAMECORNERPRIZEROOM_LARVITAR_COINS
	goto CeladonGameCornerPrizeRoomPokemonVendor_loop

CeladonGameCornerPrizeRoomGentlemanScript_Text_0:
	.string "I wanted PORYGON,\n"
	.string "but I was short by\l"
	.string "100 coins…$"
