CeruleanPokecenter1F_MapScripts::
	.byte 0


CeruleanPokecenter1FGymGuideScript::
	msgbox CeruleanPokecenter1F_Text_CeruleanPokecenter1FGymGuideText, MSGBOX_NPC
	return


CeruleanPokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript

CeruleanPokecenter1FSuperNerdScript::
	lock
	@ TODO(link): special CheckMobileAdapterStatusSpecial
	compare VAR_RESULT, FALSE
	goto_if_ne CeruleanPokecenter1FSuperNerdScript_mobile
	faceplayer
	message CeruleanPokecenter1FSuperNerdText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeruleanPokecenter1FSuperNerdScript_mobile::
	faceplayer
	message CeruleanPokecenter1FSuperNerdText_Mobile
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
