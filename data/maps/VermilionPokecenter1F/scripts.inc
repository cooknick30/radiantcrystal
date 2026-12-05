VermilionPokecenter1F_MapScripts::
	.byte 0


VermilionPokecenter1FSailorScript::
	msgbox VermilionPokecenter1FSailorScript_Text_0, MSGBOX_NPC
	return


VermilionPokecenter1FBugCatcherScript::
	msgbox VermilionPokecenter1FBugCatcherScript_Text_0, MSGBOX_NPC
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

VermilionPokecenter1FFishingGuruText:
	.string "A sleeping POKéMON\n"
	.string "is lying in front\l"
	.string "of DIGLETT'S CAVE.\p"
	.string "It's a fantastic\n"
	.string "opportunity to get\p"
	.string "it, but how do you\n"
	.string "wake it up?$"

VermilionPokecenter1FFishingGuruText_FoughtSnorlax:
	.string "There used to be a\n"
	.string "sleeping POKéMON\p"
	.string "lying in front of\n"
	.string "DIGLETT'S CAVE.\p"
	.string "But it seems to\n"
	.string "have disappeared.$"

VermilionPokecenter1FSailorScript_Text_0:
	.string "The FAST SHIP is a\n"
	.string "great place to\p"
	.string "meet and battle\n"
	.string "trainers.$"

VermilionPokecenter1FBugCatcherScript_Text_0:
	.string "Oh? You have some\n"
	.string "BADGES I've never\l"
	.string "seen before.\p"
	.string "Oh, I get it. You\n"
	.string "got them in JOHTO.$"
