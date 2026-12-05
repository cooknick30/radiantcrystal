CeruleanPoliceStation_MapScripts::
	.byte 0


CeruleanPoliceStationFishingGuruScript::
	msgbox CeruleanPoliceStationFishingGuruScript_Text_0, MSGBOX_NPC
	return


CeruleanPoliceStationPokefanFScript::
	msgbox CeruleanPoliceStationPokefanFScript_Text_0, MSGBOX_NPC
	return


CeruleanPoliceStation_CeruleanDiglett::
	lock
	message CeruleanPoliceStation_CeruleanDiglettText
	waitmessage
	playmoncry SPECIES_DIGLETT, 0
	waitbuttonpress
	closemessage
	releaseall
	end

CeruleanPoliceStation_CeruleanDiglettText:
	.string "DIGLETT: Dug dug.$"

CeruleanPoliceStationFishingGuruScript_Text_0:
	.string "I heard that some\n"
	.string "shady character is\l"
	.string "skulking about.\p"
	.string "I won't stand for\n"
	.string "it if he turns out\l"
	.string "to be a thief.$"

CeruleanPoliceStationPokefanFScript_Text_0:
	.string "We were held up by\n"
	.string "robbers before.$"
