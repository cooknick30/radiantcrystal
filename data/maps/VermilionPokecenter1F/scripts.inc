VermilionPokecenter1F_MapScripts::
	.byte 0


VermilionPokecenter1FSailorScript::
	msgbox VermilionPokecenter1F_Text_VermilionPokecenter1FSailorText, MSGBOX_NPC
	return


VermilionPokecenter1FBugCatcherScript::
	msgbox VermilionPokecenter1F_Text_VermilionPokecenter1FBugCatcherText, MSGBOX_NPC
	return


VermilionPokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript

VermilionPokecenter1FFishingGuruScript::
	lock
	faceplayer
	goto_if_set FLAG_FOUGHT_SNORLAX, VermilionPokecenter1FFishingGuruScript_FoughtSnorlax
	message VermilionPokecenter1FFishingGuruText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

VermilionPokecenter1FFishingGuruScript_FoughtSnorlax::
	message VermilionPokecenter1FFishingGuruText_FoughtSnorlax
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
