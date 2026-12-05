LavenderPokecenter1F_MapScripts::
	.byte 0


LavenderPokecenter1FGentlemanScript::
	msgbox LavenderPokecenter1FGentlemanScript_Text_0, MSGBOX_NPC
	return


LavenderPokecenter1FTeacherScript::
	msgbox LavenderPokecenter1FTeacherScript_Text_0, MSGBOX_NPC
	return


LavenderPokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript

LavenderPokecenter1FYoungsterScript::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_MACHINE_PART, LavenderPokecenter1FYoungsterScript_ReturnedMachinePart
	message LavenderPokecenter1FYoungsterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

LavenderPokecenter1FYoungsterScript_ReturnedMachinePart::
	message LavenderPokecenter1FYoungsterText_ReturnedMachinePart
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

LavenderPokecenter1FYoungsterText:
	.string "If the POWER PLANT\n"
	.string "isn't running, the\p"
	.string "MAGNET TRAIN won't\n"
	.string "run either…\p"
	.string "It also means the\n"
	.string "RADIO STATION\l"
	.string "can't broadcast…$"

LavenderPokecenter1FYoungsterText_ReturnedMachinePart:
	.string "The DIRECTOR of\n"
	.string "the RADIO STATION\l"
	.string "sure was happy.\p"
	.string "He said they're\n"
	.string "back on the air\p"
	.string "because the POWER\n"
	.string "PLANT is running\l"
	.string "smoothly again.$"

LavenderPokecenter1FGentlemanScript_Text_0:
	.string "To the north of\n"
	.string "LAVENDER is ROCK\p"
	.string "TUNNEL. Go through\n"
	.string "it to get to the\l"
	.string "POWER PLANT.$"

LavenderPokecenter1FTeacherScript_Text_0:
	.string "There's a radio\n"
	.string "program that plays\l"
	.string "POKé FLUTE music.\p"
	.string "Oh? Ah, your radio\n"
	.string "needs an EXPN CARD\l"
	.string "to tune into it.$"
