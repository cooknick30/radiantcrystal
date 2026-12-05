ViridianNicknameSpeechHouse_MapScripts::
	.byte 0


ViridianNicknameSpeechHousePokefanMScript::
	msgbox ViridianNicknameSpeechHousePokefanMScript_Text_0, MSGBOX_NPC
	return


ViridianNicknameSpeechHouseLassScript::
	msgbox ViridianNicknameSpeechHouseLassScript_Text_0, MSGBOX_NPC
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

ViridianNicknameSpeechHouse_SpearyText:
	.string "SPEARY: Ch-chun!$"

ViridianNicknameSpeechHouse_Rattey::
	lock
	message ViridianNicknameSpeechHouse_RatteyText
	waitmessage
	playmoncry SPECIES_RATTATA, 0
	waitbuttonpress
	closemessage
	releaseall
	end

ViridianNicknameSpeechHouse_RatteyText:
	.string "RATTEY: Kikiii!$"

ViridianNicknameSpeechHousePokefanMScript_Text_0:
	.string "Do you put a lot\n"
	.string "of thought into\p"
	.string "naming your\n"
	.string "POKéMON?\p"
	.string "Giving them good\n"
	.string "nicknames adds to\p"
	.string "the fun of trading\n"
	.string "with others.$"

ViridianNicknameSpeechHouseLassScript_Text_0:
	.string "They're SPEARY--\n"
	.string "a SPEAROW--and\l"
	.string "RATTEY--a RATTATA.$"
