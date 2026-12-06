ViridianPokecenter1F_MapScripts::
	.byte 0


ViridianPokecenter1FCooltrainerFScript::
	msgbox ViridianPokecenter1F_Text_ViridianPokecenter1FCooltrainerFText, MSGBOX_NPC
	return


ViridianPokecenter1FBugCatcherScript::
	msgbox ViridianPokecenter1F_Text_ViridianPokecenter1FBugCatcherText, MSGBOX_NPC
	return


ViridianPokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript

ViridianPokecenter1FCooltrainerMScript::
	lock
	faceplayer
	goto_if_set FLAG_BLUE_IN_CINNABAR, ViridianPokecenter1FCooltrainerMScript_BlueReturned
	message ViridianPokecenter1FCooltrainerMText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ViridianPokecenter1FCooltrainerMScript_BlueReturned::
	message ViridianPokecenter1FCooltrainerMText_BlueReturned
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
