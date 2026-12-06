OlivinePokecenter1F_MapScripts::
	.byte 0


OlivinePokecenter1FFisherScript::
	msgbox OlivinePokecenter1F_Text_OlivinePokecenter1FFisherText, MSGBOX_NPC
	return


OlivinePokecenter1FTeacherScript::
	msgbox OlivinePokecenter1F_Text_OlivinePokecenter1FTeacherText, MSGBOX_NPC
	return


OlivinePokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript

OlivinePokecenter1FFishingGuruScript::
	lock
	goto Crystal_Std_HappinessCheckScript
