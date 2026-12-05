Route10Pokecenter1F_MapScripts::
	.byte 0


Route10Pokecenter1FGentlemanScript::
	msgbox Route10Pokecenter1FGentlemanScript_Text_0, MSGBOX_NPC
	return


Route10Pokecenter1FCooltrainerFScript::
	msgbox Route10Pokecenter1FCooltrainerFScript_Text_0, MSGBOX_NPC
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

Route10Pokecenter1FGymGuideText:
	.string "The POWER PLANT's\n"
	.string "MANAGER is looking\p"
	.string "for a strong POKé-\n"
	.string "MON trainer.\p"
	.string "He needs help\n"
	.string "getting back\p"
	.string "something that\n"
	.string "was stolen.$"

Route10Pokecenter1FGymGuideText_ReturnedMachinePart:
	.string "I hear TEAM ROCKET\n"
	.string "got back together\p"
	.string "in JOHTO but fell\n"
	.string "apart right away.\p"
	.string "I didn't know any-\n"
	.string "thing about that.$"

Route10Pokecenter1FGentlemanScript_Text_0:
	.string "A POKéMON CENTER\n"
	.string "near a cave?\p"
	.string "That's mighty\n"
	.string "convenient.$"

Route10Pokecenter1FCooltrainerFScript_Text_0:
	.string "When you go out-\n"
	.string "side, you can see\p"
	.string "the roof of a big\n"
	.string "building.\p"
	.string "That's the POWER\n"
	.string "PLANT.$"
