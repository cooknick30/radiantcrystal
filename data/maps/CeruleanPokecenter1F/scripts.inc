CeruleanPokecenter1F_MapScripts::
	.byte 0


CeruleanPokecenter1FGymGuideScript::
	msgbox CeruleanPokecenter1FGymGuideScript_Text_0, MSGBOX_NPC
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

CeruleanPokecenter1FSuperNerdText:
	.string "For battles, I'd\n"
	.string "much rather use\p"
	.string "POKéMON I've been\n"
	.string "raising, even if\p"
	.string "they're weaker\n"
	.string "than some newly\l"
	.string "caught POKéMON.$"

CeruleanPokecenter1FSuperNerdText_Mobile:
	.string "Do you battle by\n"
	.string "mobile phone?\p"
	.string "If time runs out\n"
	.string "during a battle,\p"
	.string "waiting to see who\n"
	.string "won is really\l"
	.string "nerve wracking.$"

CeruleanPokecenter1FGymGuideScript_Text_0:
	.string "The MAGNET TRAIN\n"
	.string "travels at over\p"
	.string "340 mph. It goes\n"
	.string "between KANTO and\p"
	.string "JOHTO in almost no\n"
	.string "time at all.\p"
	.string "It really makes\n"
	.string "JOHTO accessible.$"
