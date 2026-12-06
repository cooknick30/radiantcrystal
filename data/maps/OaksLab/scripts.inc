OaksLab_MapScripts::
	.byte 0


OaksAssistant1Script::
	msgbox OaksLab_Text_OaksAssistant1Text, MSGBOX_NPC
	return


OaksAssistant2Script::
	msgbox OaksLab_Text_OaksAssistant2Text, MSGBOX_NPC
	return


OaksAssistant3Script::
	msgbox OaksLab_Text_OaksAssistant3Text, MSGBOX_NPC
	return


OaksLabPoster1::
	msgbox OaksLab_Text_OaksLabPoster1Text, MSGBOX_SIGN
	return


OaksLabPoster2::
	msgbox OaksLab_Text_OaksLabPoster2Text, MSGBOX_SIGN
	return


OaksLabTrashcan::
	msgbox OaksLab_Text_OaksLabTrashcanText, MSGBOX_SIGN
	return


OaksLabPC::
	msgbox OaksLab_Text_OaksLabPCText, MSGBOX_SIGN
	return


OaksLab_Oak::
	lock
	faceplayer
	goto_if_set FLAG_OPENED_MT_SILVER, OaksLab_Oak_CheckPokedex
	goto_if_set FLAG_TALKED_TO_OAK_IN_KANTO, OaksLab_Oak_CheckBadges
	message OaksLab_OakWelcomeKantoText
	waitmessage
	waitbuttonpress
	setflag FLAG_TALKED_TO_OAK_IN_KANTO
	goto OaksLab_Oak_CheckBadges

OaksLab_Oak_CheckPokedex::
	message OaksLab_OakLabDexCheckText
	waitmessage
	waitbuttonpress
	call PokedexRating_EventScript_RatePokedex
	message OaksLab_OakLabGoodbyeText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OaksLab_Oak_CheckBadges::
	specialvar VAR_RESULT, Crystal_CountBadges
	compare VAR_RESULT, 16
	goto_if_eq OaksLab_Oak_OpenMtSilver
	compare VAR_RESULT, 8
	goto_if_eq OaksLab_Oak_Complain
	goto OaksLab_Oak_AhGood




OaksLab_Oak_OpenMtSilver::
	message OaksLab_OakOpenMtSilverText
	waitmessage
	waitbuttonpress
	setflag FLAG_OPENED_MT_SILVER
	goto OaksLab_Oak_CheckPokedex

OaksLab_Oak_Complain::
	message OaksLab_OakNoKantoBadgesText
	waitmessage
	waitbuttonpress
	goto OaksLab_Oak_CheckPokedex

OaksLab_Oak_AhGood::
	message OaksLab_OakYesKantoBadgesText
	waitmessage
	waitbuttonpress
	goto OaksLab_Oak_CheckPokedex




OaksLabBookshelf::
	lockall
	goto Crystal_Std_DifficultBookshelfScript
