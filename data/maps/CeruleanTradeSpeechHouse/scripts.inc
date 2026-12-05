CeruleanTradeSpeechHouse_MapScripts::
	.byte 0


CeruleanTradeSpeechHouseGrannyScript::
	msgbox CeruleanTradeSpeechHouseGrannyScript_Text_0, MSGBOX_NPC
	return


CeruleanTradeSpeechHouseGrampsScript::
	msgbox CeruleanTradeSpeechHouseGrampsScript_Text_0, MSGBOX_NPC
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

CeruleanTradeSpeechHouseRhydonText:
	.string "KANGASKHAN: Garu\n"
	.string "garuu.$"

CeruleanTradeSpeechHouseZubatScript::
	lock
	message CeruleanTradeSpeechHouseZubatText
	waitmessage
	playmoncry SPECIES_ZUBAT, 0
	waitbuttonpress
	closemessage
	releaseall
	end

CeruleanTradeSpeechHouseZubatText:
	.string "ZUBAT: Zuba zubaa.$"

CeruleanTradeSpeechHouseGrannyScript_Text_0:
	.string "My husband lives\n"
	.string "happily with POKé-\l"
	.string "MON he got through\l"
	.string "trades.$"

CeruleanTradeSpeechHouseGrampsScript_Text_0:
	.string "Ah… I'm so happy…$"
