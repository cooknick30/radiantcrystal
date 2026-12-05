CherrygroveCity_PokemonCenter_1F_MapScripts::
	.byte 0


CherrygrovePokecenter1FFisherScript::
	msgbox CherrygrovePokecenter1FFisherScript_Text_0, MSGBOX_NPC
	return


CherrygrovePokecenter1FGentlemanScript::
	msgbox CherrygrovePokecenter1FGentlemanScript_Text_0, MSGBOX_NPC
	return


CherrygrovePokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript

CherrygrovePokecenter1FTeacherScript::
	lock
	faceplayer
	goto_if_set FLAG_GAVE_MYSTERY_EGG_TO_ELM, CherrygrovePokecenter1FTeacherScript_CommCenterOpen
	message CherrygrovePokecenter1FTeacherText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CherrygrovePokecenter1FTeacherScript_CommCenterOpen::
	message CherrygrovePokecenter1FTeacherText_CommCenterOpen
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CherrygrovePokecenter1FTeacherText:
	.string "The COMMUNICATION\n"
	.string "CENTER upstairs\l"
	.string "was just built.\p"
	.string "But they're still\n"
	.string "finishing it up.$"

CherrygrovePokecenter1FTeacherText_CommCenterOpen:
	.string "The COMMUNICATION\n"
	.string "CENTER upstairs\l"
	.string "was just built.\p"
	.string "I traded POKéMON\n"
	.string "there already!$"

CherrygrovePokecenter1FFisherScript_Text_0:
	.string "It's great. I can\n"
	.string "store any number\p"
	.string "of POKéMON, and\n"
	.string "it's all free.$"

CherrygrovePokecenter1FGentlemanScript_Text_0:
	.string "That PC is free\n"
	.string "for any trainer\l"
	.string "to use.$"
