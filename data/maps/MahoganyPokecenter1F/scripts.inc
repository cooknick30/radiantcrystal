MahoganyPokecenter1F_MapScripts::
	.byte 0


MahoganyPokecenter1FPokefanMScript::
	msgbox MahoganyPokecenter1F_Text_MahoganyPokecenter1FPokefanMText, MSGBOX_NPC
	return


MahoganyPokecenter1FYoungsterScript::
	msgbox MahoganyPokecenter1F_Text_MahoganyPokecenter1FYoungsterText, MSGBOX_NPC
	return


MahoganyPokecenter1FCooltrainerFScript::
	msgbox MahoganyPokecenter1F_Text_MahoganyPokecenter1FCooltrainerFText, MSGBOX_NPC
	return


MahoganyPokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript
