PewterNidoranSpeechHouse_MapScripts::
	.byte 0


PewterNidoranSpeechHouseSuperNerdScript::
	msgbox PewterNidoranSpeechHouseSuperNerdScript_Text_0, MSGBOX_NPC
	return


PewterNidoranSpeechHouse_PewterNidoran::
	lock
	message PewterNidoranSpeechHouse_PewterNidoranText
	waitmessage
	playmoncry SPECIES_NIDORAN_M, 0
	waitbuttonpress
	closemessage
	releaseall
	end

PewterNidoranSpeechHouse_PewterNidoranText:
	.string "NIDORAN: Gau gau!$"

PewterNidoranSpeechHouseSuperNerdScript_Text_0:
	.string "NIDORAN, shake!$"
