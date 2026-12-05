BlackthornDragonSpeechHouse_MapScripts::
	.byte 0


BlackthornDragonSpeechHouseGrannyScript::
	msgbox BlackthornDragonSpeechHouseGrannyScript_Text_0, MSGBOX_NPC
	return


BlackthornDragonSpeechHouseDratiniScript::
	lock
	message BlackthornDragonSpeechHouseDratiniText
	waitmessage
	playmoncry SPECIES_DRATINI, 0
	waitbuttonpress
	closemessage
	releaseall
	end

BlackthornDragonSpeechHouseDratiniText:
	.string "DRATINI: Draa!$"

BlackthornDragonSpeechHouseGrannyScript_Text_0:
	.string "A clan of trainers\n"
	.string "who can freely\p"
	.string "command dragons\n"
	.string "live right here in\l"
	.string "BLACKTHORN.\p"
	.string "As a result, there\n"
	.string "are many legends\p"
	.string "about dragons in\n"
	.string "this town.$"
