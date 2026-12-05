MahoganyPokecenter1F_MapScripts::
	.byte 0


MahoganyPokecenter1FPokefanMScript::
	msgbox MahoganyPokecenter1FPokefanMScript_Text_0, MSGBOX_NPC
	return


MahoganyPokecenter1FYoungsterScript::
	msgbox MahoganyPokecenter1FYoungsterScript_Text_0, MSGBOX_NPC
	return


MahoganyPokecenter1FCooltrainerFScript::
	msgbox MahoganyPokecenter1FCooltrainerFScript_Text_0, MSGBOX_NPC
	return


MahoganyPokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript

MahoganyPokecenter1FPokefanMScript_Text_0:
	.string "What's this? TEAM\n"
	.string "ROCKET has come\l"
	.string "back?\p"
	.string "I saw some men in\n"
	.string "black at LAKE OF\l"
	.string "RAGE…$"

MahoganyPokecenter1FYoungsterScript_Text_0:
	.string "I stop my POKéMON\n"
	.string "from evolving too\l"
	.string "early.\p"
	.string "I make them learn\n"
	.string "certain moves be-\l"
	.string "fore I let them\l"
	.string "evolve.$"

MahoganyPokecenter1FCooltrainerFScript_Text_0:
	.string "POKéMON do become\n"
	.string "stronger when they\p"
	.string "evolve, but they\n"
	.string "also learn moves\l"
	.string "more slowly.$"
