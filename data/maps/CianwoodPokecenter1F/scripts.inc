CianwoodPokecenter1F_MapScripts::
	.byte 0


CianwoodPokecenter1FLassScript::
	msgbox CianwoodPokecenter1FLassScript_Text_0, MSGBOX_NPC
	return


CianwoodPokecenter1FSuperNerdScript::
	msgbox CianwoodPokecenter1FSuperNerdScript_Text_0, MSGBOX_NPC
	return


CianwoodPokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript

CianwoodPokecenter1F_CianwoodGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_CHUCK, CianwoodPokecenter1F_CianwoodGymGuideScript_CianwoodGymGuideWinScript
	message CianwoodPokecenter1F_CianwoodGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CianwoodPokecenter1F_CianwoodGymGuideScript_CianwoodGymGuideWinScript::
	message CianwoodPokecenter1F_CianwoodGymGuideWinText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CianwoodPokecenter1F_CianwoodGymGuideText:
	.string "The POKéMON GYM\n"
	.string "trainers here are\l"
	.string "macho bullies.\p"
	.string "If I stick around,\n"
	.string "they might come\l"
	.string "after me.\p"
	.string "Here's some ad-\n"
	.string "vice: the GYM\p"
	.string "LEADER uses the\n"
	.string "fighting-type.\p"
	.string "So you should\n"
	.string "confound him with\l"
	.string "psychic POKéMON.\p"
	.string "Wipe out his POKé-\n"
	.string "MON before they\p"
	.string "can use their\n"
	.string "physical strength.\p"
	.string "And those boulders\n"
	.string "in the middle of\l"
	.string "the GYM?\p"
	.string "If you don't move\n"
	.string "them correctly,\p"
	.string "you won't reach\n"
	.string "the GYM LEADER.\p"
	.string "If you get stuck,\n"
	.string "go outside.$"

CianwoodPokecenter1F_CianwoodGymGuideWinText:
	.string "{PLAYER}! You won!\n"
	.string "I could tell by\l"
	.string "looking at you!$"

CianwoodPokecenter1FLassScript_Text_0:
	.string "Did you meet the\n"
	.string "POKéMANIAC?\p"
	.string "He's always brag-\n"
	.string "ging about his\l"
	.string "rare POKéMON.$"

CianwoodPokecenter1FSuperNerdScript_Text_0:
	.string "I love showing off\n"
	.string "the POKéMON that\p"
	.string "I've raised.\n"
	.string "Don't you?\p"
	.string "I'm going to get\n"
	.string "into a bunch of\p"
	.string "battles, and show\n"
	.string "off my POKéMON!$"
