LavenderPokecenter1F_MapScripts::
	.byte 0


LavenderPokecenter1FGentlemanScript::
	msgbox LavenderPokecenter1F_Text_LavenderPokecenter1FGentlemanText, MSGBOX_NPC
	return


LavenderPokecenter1FTeacherScript::
	msgbox LavenderPokecenter1F_Text_LavenderPokecenter1FTeacherText, MSGBOX_NPC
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
