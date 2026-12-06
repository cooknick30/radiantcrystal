LavRadioTower1F_MapScripts::
	.byte 0


LavRadioTower1FReceptionistScript::
	msgbox LavRadioTower1F_Text_LavRadioTower1FReceptionistText, MSGBOX_NPC
	return


LavRadioTower1FOfficerScript::
	msgbox LavRadioTower1F_Text_LavRadioTower1FOfficerText, MSGBOX_NPC
	return


LavRadioTower1FSuperNerd1Script::
	msgbox LavRadioTower1F_Text_LavRadioTower1FSuperNerd1Text, MSGBOX_NPC
	return


LavRadioTower1FDirectory::
	msgbox LavRadioTower1F_Text_LavRadioTower1FDirectoryText, MSGBOX_SIGN
	return


LavRadioTower1FPokeFluteSign::
	msgbox LavRadioTower1F_Text_LavRadioTower1FPokeFluteSignText, MSGBOX_SIGN
	return


LavRadioTower1FGentlemanScript::
	lock
	faceplayer
	goto_if_set FLAG_ENGINE_EXPN_CARD, LavRadioTower1FGentlemanScript_GotExpnCard
	goto_if_set FLAG_RETURNED_MACHINE_PART, LavRadioTower1FGentlemanScript_ReturnedMachinePart
	message LavRadioTower1FGentlemanText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

LavRadioTower1FGentlemanScript_GotExpnCard::
	message LavRadioTower1FGentlemanText_GotExpnCard
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

LavRadioTower1FGentlemanScript_ReturnedMachinePart::
	message LavRadioTower1FGentlemanText_ReturnedMachinePart
	waitmessage
	waitbuttonpress
	bufferstring 1, LavRadioTower1FGentlemanScript_expncardname
	call LavRadioTower1FGentlemanScript_receiveitem_Call
	setflag FLAG_ENGINE_EXPN_CARD
	goto LavRadioTower1FGentlemanScript_GotExpnCard





LavRadioTower1FGentlemanScript_receiveitem_Call::
	goto Crystal_Std_ReceiveItemScript_Call

LavRadioTower1FSuperNerd2Script::
	lock
	faceplayer
	goto_if_set FLAG_ENGINE_EXPN_CARD, LavRadioTower1FSuperNerd2Script_GotExpnCard
	message LavRadioTower1FSuperNerd2Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

LavRadioTower1FSuperNerd2Script_GotExpnCard::
	message LavRadioTower1FSuperNerd2Text_GotExpnCard
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
