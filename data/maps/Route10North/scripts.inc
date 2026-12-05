Route10North_MapScripts::
	.byte 0


PowerPlantSign::
	msgbox PowerPlantSign_Text_0, MSGBOX_SIGN
	return


Route10PokecenterSign::
	msgbox Route10PokecenterSign_Text_0, MSGBOX_SIGN
	return


PowerPlantSign_Text_0:
	.string "KANTO POWER PLANT$"

Route10PokecenterSign_Text_0:
	.string "Heal Your POKéMON!\n"
	.string "POKéMON CENTER$"
