PewterPokecenter1F_MapScripts::
	.byte 0


PewterPokecenter1FTeacherScript::
	msgbox PewterPokecenter1FTeacherScript_Text_0, MSGBOX_NPC
	return


PewterPokecenter1FBugCatcherScript::
	msgbox PewterPokecenter1FBugCatcherScript_Text_0, MSGBOX_NPC
	return


PewterPokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript

PewterPokecenter1F_PewterJigglypuff::
	lock
	message PewterPokecenter1F_PewterJigglypuffText
	waitmessage
	playmoncry SPECIES_JIGGLYPUFF, 0
	waitbuttonpress
	closemessage
	releaseall
	end

PewterPokecenter1F_PewterJigglypuffText:
	.string "JIGGLYPUFF: Puu\n"
	.string "pupuu.$"

PewterPokecenter1F_Chris::
	lock
	faceplayer
	@ TODO: trade NPC_TRADE_CHRIS
	waitbuttonpress
	closemessage
	releaseall
	end

PewterPokecenter1FTeacherScript_Text_0:
	.string "…Yeah, and the\n"
	.string "GYM in CINNABAR's\p"
	.string "gone. I was really\n"
	.string "amazed.\p"
	.string "…Yes? I'm on the\n"
	.string "phone. Go away!$"

PewterPokecenter1FBugCatcherScript_Text_0:
	.string "Most POKéMON get\n"
	.string "drowsy if they\p"
	.string "hear a JIGGLYPUFF\n"
	.string "singing.\p"
	.string "There are several\n"
	.string "moves that can be\p"
	.string "used only while a\n"
	.string "POKéMON is asleep.$"
