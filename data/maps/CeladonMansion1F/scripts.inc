CeladonMansion1F_MapScripts::
	.byte 0


CeladonMansionManager::
	msgbox CeladonMansion1F_Text_CeladonMansionManagerText, MSGBOX_NPC
	return


CeladonMansionManagersSuiteSign::
	msgbox CeladonMansion1F_Text_CeladonMansionManagersSuiteSignText, MSGBOX_SIGN
	return


CeladonMansion1FMeowth::
	lock
	message CeladonMansion1FMeowthText
	waitmessage
	playmoncry SPECIES_MEOWTH, 0
	waitbuttonpress
	closemessage
	releaseall
	end


CeladonMansion1FClefairy::
	lock
	message CeladonMansion1FClefairyText
	waitmessage
	playmoncry SPECIES_CLEFAIRY, 0
	waitbuttonpress
	closemessage
	releaseall
	end


CeladonMansion1FNidoranF::
	lock
	message CeladonMansion1FNidoranFText
	waitmessage
	playmoncry SPECIES_NIDORAN_F, 0
	waitbuttonpress
	closemessage
	releaseall
	end


CeladonMansion1FBookshelf::
	lockall
	goto Crystal_Std_PictureBookshelfScript
