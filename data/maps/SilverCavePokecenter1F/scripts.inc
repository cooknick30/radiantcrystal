SilverCavePokecenter1F_MapScripts::
	.byte 0


SilverCavePokecenter1FGrannyScript::
	msgbox SilverCavePokecenter1FGrannyScript_Text_0, MSGBOX_NPC
	return


SilverCavePokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript

SilverCavePokecenter1FGrannyScript_Text_0:
	.string "Trainers who seek\n"
	.string "power climb MT.\p"
	.string "SILVER despite its\n"
	.string "many dangers…\p"
	.string "With their trusted\n"
	.string "POKéMON, they must\p"
	.string "feel they can go\n"
	.string "anywhere…$"
