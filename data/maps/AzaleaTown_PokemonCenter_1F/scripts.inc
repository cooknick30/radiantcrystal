AzaleaTown_PokemonCenter_1F_MapScripts::
	.byte 0


AzaleaPokecenter1FGentlemanScript::
	msgbox AzaleaPokecenter1F_Text_AzaleaPokecenter1FGentlemanText, MSGBOX_NPC
	return


AzaleaPokecenter1FFishingGuruScript::
	msgbox AzaleaPokecenter1F_Text_AzaleaPokecenter1FFishingGuruText, MSGBOX_NPC
	return


AzaleaPokecenter1FPokefanFScript::
	msgbox AzaleaPokecenter1F_Text_AzaleaPokecenter1FPokefanFText, MSGBOX_NPC
	return


AzaleaPokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript
