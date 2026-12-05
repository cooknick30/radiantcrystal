BlackthornPokecenter1F_MapScripts::
	.byte 0


BlackthornPokecenter1FGentlemanScript::
	msgbox BlackthornPokecenter1FGentlemanScript_Text_0, MSGBOX_NPC
	return


BlackthornPokecenter1FTwinScript::
	msgbox BlackthornPokecenter1FTwinScript_Text_0, MSGBOX_NPC
	return


BlackthornPokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript

BlackthornPokecenter1FCooltrainerMScript::
	lock
	goto Crystal_Std_HappinessCheckScript

BlackthornPokecenter1FGentlemanScript_Text_0:
	.string "Deep inside far-\n"
	.string "off INDIGO PLATEAU\p"
	.string "is the POKéMON\n"
	.string "LEAGUE.\p"
	.string "I hear the best\n"
	.string "trainers gather\p"
	.string "there from around\n"
	.string "the country.$"

BlackthornPokecenter1FTwinScript_Text_0:
	.string "There was this\n"
	.string "move I just had\p"
	.string "to teach my POKé-\n"
	.string "MON.\p"
	.string "So I got the MOVE\n"
	.string "DELETER to make it\l"
	.string "forget an HM move.$"
