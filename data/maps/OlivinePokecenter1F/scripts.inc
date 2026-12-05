OlivinePokecenter1F_MapScripts::
	.byte 0


OlivinePokecenter1FFisherScript::
	msgbox OlivinePokecenter1FFisherScript_Text_0, MSGBOX_NPC
	return


OlivinePokecenter1FTeacherScript::
	msgbox OlivinePokecenter1FTeacherScript_Text_0, MSGBOX_NPC
	return


OlivinePokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript

OlivinePokecenter1FFishingGuruScript::
	lock
	goto Crystal_Std_HappinessCheckScript

OlivinePokecenter1FFisherScript_Text_0:
	.string "The SAILOR in the\n"
	.string "OLIVINE CAFE next\p"
	.string "door is really\n"
	.string "generous.\p"
	.string "He taught my\n"
	.string "POKéMON STRENGTH.\p"
	.string "Now it can move\n"
	.string "big boulders.$"

OlivinePokecenter1FTeacherScript_Text_0:
	.string "There's a person\n"
	.string "in CIANWOOD CITY\l"
	.string "across the sea.\p"
	.string "I heard him brag-\n"
	.string "ging about his\l"
	.string "rare POKéMON.$"
