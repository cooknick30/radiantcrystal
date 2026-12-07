CeladonGameCorner_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CeladonGameCorner_TimeOfDayObjects_Callback
	.byte 0


CeladonGameCornerReceptionistScript::
	msgbox CeladonGameCorner_Text_CeladonGameCornerReceptionistText, MSGBOX_NPC
	return


CeladonGameCornerLighterScript::
	msgbox CeladonGameCorner_Text_CeladonGameCornerLighterText, MSGBOX_SIGN
	return


CeladonGameCornerPoster1Script::
	msgbox CeladonGameCorner_Text_CeladonGameCornerPoster1Text, MSGBOX_SIGN
	return


CeladonGameCornerPoster2Script::
	msgbox CeladonGameCorner_Text_CeladonGameCornerPoster2Text, MSGBOX_SIGN
	return


CeladonGameCornerClerkScript::
	lock
	goto Crystal_Std_GameCornerCoinVendorScript

CeladonGameCornerPokefanMScript::
	lock
	faceplayer
	message CeladonGameCornerPokefanMText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 3, DIR_WEST
	releaseall
	end


CeladonGameCornerTeacherScript::
	lock
	faceplayer
	message CeladonGameCornerTeacherText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 4, DIR_EAST
	releaseall
	end


CeladonGameCornerFishingGuruScript::
	lock
	faceplayer
	message CeladonGameCornerFishingGuruText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 5, DIR_EAST
	releaseall
	end


CeladonGameCornerFisherScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_COINS_FROM_GAMBLER_AT_CELADON, CeladonGameCornerFisherScript_GotCoins
	message CeladonGameCornerFisherText1
	waitmessage
	waitbuttonpress
	checkitem ITEM_COIN_CASE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq CeladonGameCornerFisherScript_NoCoinCase
	setvar VAR_0x8004, 9998
	specialvar VAR_RESULT, Crystal_CheckCoins
	compare VAR_RESULT, 0
	goto_if_eq CeladonGameCornerFisherScript_FullCoinCase
	bufferstring 1, CeladonGameCornerFisherScript_coinname
	call CeladonGameCornerFisherScript_GiveCoins_Call
	addcoins 18
	setflag FLAG_GOT_COINS_FROM_GAMBLER_AT_CELADON
	goto CeladonGameCornerFisherScript_GotCoins

CeladonGameCornerFisherScript_GotCoins::
	message CeladonGameCornerFisherText2
	waitmessage
	waitbuttonpress
	closemessage
	turnobject VAR_LAST_TALKED, DIR_WEST
	releaseall
	end


CeladonGameCornerFisherScript_NoCoinCase::
	message CeladonGameCornerFisherNoCoinCaseText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject VAR_LAST_TALKED, DIR_WEST
	releaseall
	end

CeladonGameCornerFisherScript_FullCoinCase::
	message CeladonGameCornerFisherFullCoinCaseText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject VAR_LAST_TALKED, DIR_WEST
	releaseall
	end


CeladonGameCornerFisherScript_GiveCoins_Call::
	goto Crystal_Std_ReceiveItemScript_Call




CeladonGameCorner_CeladonGymGuideScript::
	lock
	faceplayer
	message CeladonGameCorner_CeladonGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


CeladonGameCornerGrampsScript::
	lock
	faceplayer
	message CeladonGameCornerGrampsText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 9, DIR_WEST
	releaseall
	end


CeladonGameCornerCardFlipScript::
	lockall
	call Crystal_EventScript_CardFlip
	closemessage
	releaseall
	end

CeladonGameCornerSodaCanScript::
	lockall
	message CeladonGameCornerSodaCanText
	waitmessage
	waitbuttonpress
	call Crystal_EventScript_CardFlip
	closemessage
	releaseall
	end


CeladonGameCornerLuckySlotMachineScript::
	lockall
	random 6
	compare VAR_RESULT, 0
	goto_if_eq CeladonGameCornerSlotMachineScript
	setvar VAR_RESULT, 0
	call Crystal_EventScript_SlotMachine
	closemessage
	releaseall
	end

CeladonGameCornerSlotMachineScript::
	setvar VAR_RESULT, 1
	call Crystal_EventScript_SlotMachine
	closemessage
	releaseall
	end

CeladonGameCorner_TimeOfDayObjects::
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_4
	specialvar VAR_RESULT, Crystal_GetTimeOfDay
	compare VAR_RESULT, TIME_DAY
	goto_if_eq CeladonGameCorner_TimeOfDayObjects_D
	compare VAR_RESULT, TIME_NIGHT
	goto_if_eq CeladonGameCorner_TimeOfDayObjects_N
	return
CeladonGameCorner_TimeOfDayObjects_D:
	clearflag FLAG_TEMP_3
	return
CeladonGameCorner_TimeOfDayObjects_N:
	clearflag FLAG_TEMP_4
	return

CeladonGameCorner_TimeOfDayObjects_Callback::
	call CeladonGameCorner_TimeOfDayObjects
	end
