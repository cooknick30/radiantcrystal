SilverCavePokecenter1F_MapScripts::
	.byte 0


SilverCavePokecenter1FGrannyScript::
	msgbox SilverCavePokecenter1F_Text_SilverCavePokecenter1FGrannyText, MSGBOX_NPC
	return


SilverCavePokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript
