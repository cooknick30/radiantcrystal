CinnabarPokecenter1F_MapScripts::
	.byte 0


CinnabarPokecenter1FCooltrainerFScript::
	msgbox CinnabarPokecenter1F_Text_CinnabarPokecenter1FCooltrainerFText, MSGBOX_NPC
	return


CinnabarPokecenter1FFisherScript::
	msgbox CinnabarPokecenter1F_Text_CinnabarPokecenter1FFisherText, MSGBOX_NPC
	return


CinnabarPokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript
