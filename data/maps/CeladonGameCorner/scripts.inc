CeladonGameCorner_MapScripts::
	.byte 0


CeladonGameCornerReceptionistScript::
	msgbox CeladonGameCornerReceptionistScript_Text_0, MSGBOX_NPC
	return


CeladonGameCornerLighterScript::
	msgbox CeladonGameCornerLighterScript_Text_0, MSGBOX_SIGN
	return


CeladonGameCornerPoster1Script::
	msgbox CeladonGameCornerPoster1Script_Text_0, MSGBOX_SIGN
	return


CeladonGameCornerPoster2Script::
	msgbox CeladonGameCornerPoster1Script_Text_0, MSGBOX_SIGN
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

CeladonGameCornerPokefanMText:
	.string "The slot machines\n"
	.string "are all state of\l"
	.string "the art.$"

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

CeladonGameCornerTeacherText:
	.string "(CeladonGameCornerTeacherText: text not ported yet)$"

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

CeladonGameCornerFishingGuruText:
	.string "(CeladonGameCornerFishingGuruText: text not ported yet)$"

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
	@ TODO: checkcoins MAX_COINS - 1
	compare VAR_RESULT, 0
	goto_if_eq CeladonGameCornerFisherScript_FullCoinCase
	bufferstring 1, CeladonGameCornerFisherScript_coinname
	call CeladonGameCornerFisherScript_GiveCoins_Call
	@ TODO: givecoins 18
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

CeladonGameCornerFisherText1:
	.string "(CeladonGameCornerFisherText1: text not ported yet)$"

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

CeladonGameCornerFisherScript_coinname:
	.string "COIN$"

CeladonGameCornerFisherScript_GiveCoins_Call::
	goto Crystal_Std_ReceiveItemScript_Call

CeladonGameCornerFisherText2:
	.string "Gahahaha!\p"
	.string "It makes me feel\n"
	.string "good to do nice\p"
	.string "things for other\n"
	.string "people!$"

CeladonGameCornerFisherNoCoinCaseText:
	.string "Hey, you don't\n"
	.string "have a COIN CASE.\p"
	.string "How am I supposed\n"
	.string "to give you any\l"
	.string "coins, kid?$"

CeladonGameCornerFisherFullCoinCaseText:
	.string "(CeladonGameCornerFisherFullCoinCaseText: text not ported yet)$"

CeladonGameCorner_CeladonGymGuideScript::
	lock
	faceplayer
	message CeladonGameCorner_CeladonGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeladonGameCorner_CeladonGymGuideText:
	.string "(CeladonGymGuideText: text not ported yet)$"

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

CeladonGameCornerGrampsText:
	.string "(CeladonGameCornerGrampsText: text not ported yet)$"

CeladonGameCornerCardFlipScript::
	lockall
	@ TODO: special CardFlip
	closemessage
	releaseall
	end

CeladonGameCornerSodaCanScript::
	lockall
	message CeladonGameCornerSodaCanText
	waitmessage
	waitbuttonpress
	@ TODO: special CardFlip
	closemessage
	releaseall
	end

CeladonGameCornerSodaCanText:
	.string "A can of soda…\p"
	.string "Someone must be\n"
	.string "coming back…\p"
	.string "Huh? It's empty!$"

CeladonGameCornerLuckySlotMachineScript::
	lockall
	random 6
	compare VAR_RESULT, 0
	goto_if_eq CeladonGameCornerSlotMachineScript
	setvar VAR_RESULT, 0
	@ TODO: special SlotMachine
	closemessage
	releaseall
	end

CeladonGameCornerSlotMachineScript::
	setvar VAR_RESULT, 1
	@ TODO: special SlotMachine
	closemessage
	releaseall
	end

CeladonGameCornerReceptionistScript_Text_0:
	.string "Welcome!\p"
	.string "You may exchange\n"
	.string "your coins for\p"
	.string "fabulous prizes\n"
	.string "next door.$"

CeladonGameCornerLighterScript_Text_0:
	.string "There's a lighter\n"
	.string "here.$"

CeladonGameCornerPoster1Script_Text_0:
	.string "Hey!\p"
	.string "Underneath this\n"
	.string "poster…\p"
	.string "There's nothing!$"
