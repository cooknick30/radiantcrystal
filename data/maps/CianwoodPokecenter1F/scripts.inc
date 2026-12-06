CianwoodPokecenter1F_MapScripts::
	.byte 0


CianwoodPokecenter1FLassScript::
	msgbox CianwoodPokecenter1F_Text_CianwoodPokecenter1FLassText, MSGBOX_NPC
	return


CianwoodPokecenter1FSuperNerdScript::
	msgbox CianwoodPokecenter1F_Text_CianwoodPokecenter1FSuperNerdText, MSGBOX_NPC
	return


CianwoodPokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript

CianwoodPokecenter1F_CianwoodGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_CHUCK, CianwoodPokecenter1F_CianwoodGymGuideScript_CianwoodGymGuideWinScript
	message CianwoodPokecenter1F_CianwoodGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CianwoodPokecenter1F_CianwoodGymGuideScript_CianwoodGymGuideWinScript::
	message CianwoodPokecenter1F_CianwoodGymGuideWinText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
