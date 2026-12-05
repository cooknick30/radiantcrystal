CinnabarPokecenter1F_MapScripts::
	.byte 0


CinnabarPokecenter1FCooltrainerFScript::
	msgbox CinnabarPokecenter1FCooltrainerFScript_Text_0, MSGBOX_NPC
	return


CinnabarPokecenter1FFisherScript::
	msgbox CinnabarPokecenter1FFisherScript_Text_0, MSGBOX_NPC
	return


CinnabarPokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript

CinnabarPokecenter1FCooltrainerFScript_Text_0:
	.string "CINNABAR GYM's\n"
	.string "BLAINE apparently\p"
	.string "lives alone in the\n"
	.string "SEAFOAM ISLANDS\l"
	.string "cave…$"

CinnabarPokecenter1FFisherScript_Text_0:
	.string "It's been a year\n"
	.string "since the volcano\l"
	.string "erupted.$"
