BlackthornPokecenter1F_MapScripts::
	.byte 0


BlackthornPokecenter1FGentlemanScript::
	msgbox BlackthornPokecenter1F_Text_BlackthornPokecenter1FGentlemanText, MSGBOX_NPC
	return


BlackthornPokecenter1FTwinScript::
	msgbox BlackthornPokecenter1F_Text_BlackthornPokecenter1FTwinText, MSGBOX_NPC
	return


BlackthornPokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript

BlackthornPokecenter1FCooltrainerMScript::
	lock
	goto Crystal_Std_HappinessCheckScript
