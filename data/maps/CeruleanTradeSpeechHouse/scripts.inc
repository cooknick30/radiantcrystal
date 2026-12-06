CeruleanTradeSpeechHouse_MapScripts::
	.byte 0


CeruleanTradeSpeechHouseGrannyScript::
	msgbox CeruleanTradeSpeechHouse_Text_CeruleanTradeSpeechHouseGrannyText, MSGBOX_NPC
	return


CeruleanTradeSpeechHouseGrampsScript::
	msgbox CeruleanTradeSpeechHouse_Text_CeruleanTradeSpeechHouseGrampsText, MSGBOX_NPC
	return


CeruleanTradeSpeechHouseRhydonScript::
	lock
	message CeruleanTradeSpeechHouseRhydonText
	waitmessage
	playmoncry SPECIES_KANGASKHAN, 0
	waitbuttonpress
	closemessage
	releaseall
	end


CeruleanTradeSpeechHouseZubatScript::
	lock
	message CeruleanTradeSpeechHouseZubatText
	waitmessage
	playmoncry SPECIES_ZUBAT, 0
	waitbuttonpress
	closemessage
	releaseall
	end
