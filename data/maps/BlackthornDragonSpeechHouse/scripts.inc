BlackthornDragonSpeechHouse_MapScripts::
	.byte 0


BlackthornDragonSpeechHouseGrannyScript::
	msgbox BlackthornDragonSpeechHouse_Text_BlackthornDragonSpeechHouseGrannyText, MSGBOX_NPC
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
