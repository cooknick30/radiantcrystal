LavRadioTower1F_MapScripts::
	.byte 0


LavRadioTower1FReceptionistScript::
	msgbox LavRadioTower1FReceptionistScript_Text_0, MSGBOX_NPC
	return


LavRadioTower1FOfficerScript::
	msgbox LavRadioTower1FOfficerScript_Text_0, MSGBOX_NPC
	return


LavRadioTower1FSuperNerd1Script::
	msgbox LavRadioTower1FSuperNerd1Script_Text_0, MSGBOX_NPC
	return


LavRadioTower1FDirectory::
	msgbox LavRadioTower1FDirectory_Text_0, MSGBOX_SIGN
	return


LavRadioTower1FPokeFluteSign::
	msgbox LavRadioTower1FPokeFluteSign_Text_0, MSGBOX_SIGN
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

LavRadioTower1FGentlemanText:
	.string "Oh, no, no, no!\p"
	.string "We've been off the\n"
	.string "air ever since the\p"
	.string "POWER PLANT shut\n"
	.string "down.\p"
	.string "All my efforts to\n"
	.string "start this station\p"
	.string "would be wasted if\n"
	.string "I can't broadcast.\p"
	.string "I'll be ruined!$"

LavRadioTower1FGentlemanText_GotExpnCard:
	.string "With that thing,\n"
	.string "you can tune into\p"
	.string "the radio programs\n"
	.string "here in KANTO.\p"
	.string "Gahahahaha!$"

LavRadioTower1FGentlemanText_ReturnedMachinePart:
	.string "Ah! So you're the\n"
	.string "{PLAYER} who solved\p"
	.string "the POWER PLANT's\n"
	.string "problem?\p"
	.string "Thanks to you, I\n"
	.string "never lost my job.\p"
	.string "I tell you, you're\n"
	.string "a real lifesaver!\p"
	.string "Please take this\n"
	.string "as my thanks.$"

LavRadioTower1FGentlemanScript_expncardname:
	.string "EXPN CARD$"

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

LavRadioTower1FSuperNerd2Text:
	.string "Hey there!\p"
	.string "I am the super\n"
	.string "MUSIC DIRECTOR!\p"
	.string "Huh? Your POKéGEAR\n"
	.string "can't tune into my\p"
	.string "music programs.\n"
	.string "How unfortunate!\p"
	.string "If you get an EXPN\n"
	.string "CARD upgrade, you\p"
	.string "can tune in. You'd\n"
	.string "better get one!$"

LavRadioTower1FSuperNerd2Text_GotExpnCard:
	.string "Hey there!\p"
	.string "I am the super\n"
	.string "MUSIC DIRECTOR!\p"
	.string "I'm responsible\n"
	.string "for the gorgeous\p"
	.string "melodies that go\n"
	.string "out over the air.\p"
	.string "Don't be square.\n"
	.string "Grab your music\l"
	.string "off the air!$"

LavRadioTower1FReceptionistScript_Text_0:
	.string "Welcome!\n"
	.string "Feel free to look\p"
	.string "around anywhere on\n"
	.string "this floor.$"

LavRadioTower1FOfficerScript_Text_0:
	.string "Sorry, but you can\n"
	.string "only tour the\l"
	.string "ground floor.\p"
	.string "Ever since JOHTO's\n"
	.string "RADIO TOWER was\p"
	.string "taken over by a\n"
	.string "criminal gang, we\p"
	.string "have had to step\n"
	.string "up our security.$"

LavRadioTower1FSuperNerd1Script_Text_0:
	.string "Many people are\n"
	.string "hard at work here\p"
	.string "in the RADIO\n"
	.string "TOWER.\p"
	.string "They must be doing\n"
	.string "their best to put\l"
	.string "on good shows.$"

LavRadioTower1FDirectory_Text_0:
	.string "1F RECEPTION\n"
	.string "2F SALES\p"
	.string "3F PERSONNEL\n"
	.string "4F PRODUCTION\p"
	.string "5F DIRECTOR'S\n"
	.string "   OFFICE$"

LavRadioTower1FPokeFluteSign_Text_0:
	.string "Perk Up POKéMON\n"
	.string "with Mellow Sounds\p"
	.string "of the POKé FLUTE\n"
	.string "on CHANNEL 20$"
