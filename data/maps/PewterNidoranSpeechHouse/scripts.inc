PewterNidoranSpeechHouse_MapScripts::
	.byte 0


PewterNidoranSpeechHouseSuperNerdScript::
	msgbox PewterNidoranSpeechHouse_Text_PewterNidoranSpeechHouseSuperNerdText, MSGBOX_NPC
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
