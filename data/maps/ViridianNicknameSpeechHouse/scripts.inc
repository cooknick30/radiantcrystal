ViridianNicknameSpeechHouse_MapScripts::
	.byte 0


ViridianNicknameSpeechHousePokefanMScript::
	msgbox ViridianNicknameSpeechHouse_Text_ViridianNicknameSpeechHousePokefanMText, MSGBOX_NPC
	return


ViridianNicknameSpeechHouseLassScript::
	msgbox ViridianNicknameSpeechHouse_Text_ViridianNicknameSpeechHouseLassText, MSGBOX_NPC
	return


ViridianNicknameSpeechHouse_Speary::
	lock
	message ViridianNicknameSpeechHouse_SpearyText
	waitmessage
	playmoncry SPECIES_SPEAROW, 0
	waitbuttonpress
	closemessage
	releaseall
	end


ViridianNicknameSpeechHouse_Rattey::
	lock
	message ViridianNicknameSpeechHouse_RatteyText
	waitmessage
	playmoncry SPECIES_RATTATA, 0
	waitbuttonpress
	closemessage
	releaseall
	end
