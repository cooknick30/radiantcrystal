CeladonMansion1F_MapScripts::
	.byte 0


CeladonMansionManager::
	msgbox CeladonMansionManager_Text_0, MSGBOX_NPC
	return


CeladonMansionManagersSuiteSign::
	msgbox CeladonMansionManagersSuiteSign_Text_0, MSGBOX_SIGN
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

CeladonMansion1FMeowthText:
	.string "MEOWTH: Meow!$"

CeladonMansion1FClefairy::
	lock
	message CeladonMansion1FClefairyText
	waitmessage
	playmoncry SPECIES_CLEFAIRY, 0
	waitbuttonpress
	closemessage
	releaseall
	end

CeladonMansion1FClefairyText:
	.string "CLEFAIRY: Clef\n"
	.string "cleff!$"

CeladonMansion1FNidoranF::
	lock
	message CeladonMansion1FNidoranFText
	waitmessage
	playmoncry SPECIES_NIDORAN_F, 0
	waitbuttonpress
	closemessage
	releaseall
	end

CeladonMansion1FNidoranFText:
	.string "NIDORAN: Kya\n"
	.string "kyaoo!$"

CeladonMansion1FBookshelf::
	lockall
	goto Crystal_Std_PictureBookshelfScript

CeladonMansionManager_Text_0:
	.string "My dear POKéMON\n"
	.string "keep me company,\p"
	.string "so I don't ever\n"
	.string "feel lonely.\p"
	.string "MEOWTH even brings\n"
	.string "money home.$"

CeladonMansionManagersSuiteSign_Text_0:
	.string "CELADON MANSION\n"
	.string "MANAGER'S SUITE$"
