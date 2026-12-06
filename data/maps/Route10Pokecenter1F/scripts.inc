Route10Pokecenter1F_MapScripts::
	.byte 0


Route10Pokecenter1FGentlemanScript::
	msgbox Route10Pokecenter1F_Text_Route10Pokecenter1FGentlemanText, MSGBOX_NPC
	return


Route10Pokecenter1FCooltrainerFScript::
	msgbox Route10Pokecenter1F_Text_Route10Pokecenter1FCooltrainerFText, MSGBOX_NPC
	return


Route10Pokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript

Route10Pokecenter1FGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_MACHINE_PART, Route10Pokecenter1FGymGuideScript_ReturnedMachinePart
	message Route10Pokecenter1FGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route10Pokecenter1FGymGuideScript_ReturnedMachinePart::
	message Route10Pokecenter1FGymGuideText_ReturnedMachinePart
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
