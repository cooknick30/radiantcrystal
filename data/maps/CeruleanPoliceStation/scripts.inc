CeruleanPoliceStation_MapScripts::
	.byte 0


CeruleanPoliceStationFishingGuruScript::
	msgbox CeruleanPoliceStation_Text_CeruleanPoliceStationFishingGuruText, MSGBOX_NPC
	return


CeruleanPoliceStationPokefanFScript::
	msgbox CeruleanPoliceStation_Text_CeruleanPoliceStationPokefanFText, MSGBOX_NPC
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
