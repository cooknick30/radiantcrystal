ViridianPokecenter1F_MapScripts::
	.byte 0


ViridianPokecenter1FCooltrainerFScript::
	msgbox ViridianPokecenter1FCooltrainerFScript_Text_0, MSGBOX_NPC
	return


ViridianPokecenter1FBugCatcherScript::
	msgbox ViridianPokecenter1FBugCatcherScript_Text_0, MSGBOX_NPC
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

ViridianPokecenter1FCooltrainerMText:
	.string "Where in the world\n"
	.string "is VIRIDIAN's GYM\p"
	.string "LEADER? I wanted\n"
	.string "to challenge him.$"

ViridianPokecenter1FCooltrainerMText_BlueReturned:
	.string "There are no GYM\n"
	.string "TRAINERS at the\l"
	.string "VIRIDIAN GYM.\p"
	.string "The LEADER claims\n"
	.string "his policy is to\p"
	.string "win without having\n"
	.string "any underlings.$"

ViridianPokecenter1FCooltrainerFScript_Text_0:
	.string "I heard that the\n"
	.string "GYM in CINNABAR is\l"
	.string "gone.\p"
	.string "I wonder what be-\n"
	.string "came of BLAINE,\l"
	.string "the GYM LEADER.$"

ViridianPokecenter1FBugCatcherScript_Text_0:
	.string "My dream is to be-\n"
	.string "come a GYM LEADER.$"
