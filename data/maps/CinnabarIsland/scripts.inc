CinnabarIsland_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CinnabarIslandFlypointCallback_Callback
	.byte 0


CinnabarIslandPokecenterSign::
	msgbox CinnabarIslandPokecenterSign_Text_0, MSGBOX_SIGN
	return


CinnabarIslandGymSign::
	msgbox CinnabarIslandGymSign_Text_0, MSGBOX_SIGN
	return


CinnabarIslandSign::
	msgbox CinnabarIslandSign_Text_0, MSGBOX_SIGN
	return


CinnabarIslandFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_CINNABAR
	end

CinnabarIslandBlue::
	lock
	faceplayer
	message CinnabarIslandBlueText
	waitmessage
	waitbuttonpress
	closemessage
	playse SE_WARP_IN
	applymovement 1, CinnabarIslandBlueTeleport
	waitmovement 0
	removeobject 1
	clearflag FLAG_VIRIDIAN_GYM_BLUE
	releaseall
	end

CinnabarIslandBlueText:
	.string "Who are you?\p"
	.string "Well, it's plain\n"
	.string "to see that you're\l"
	.string "a trainer…\p"
	.string "My name's BLUE.\p"
	.string "I was once the\n"
	.string "CHAMPION, although\p"
	.string "it was for only a\n"
	.string "short time…\p"
	.string "That meddling RED\n"
	.string "did me in…\p"
	.string "Anyway, what do\n"
	.string "you want? You want\p"
	.string "to challenge me or\n"
	.string "something?\p"
	.string "…I hate to say\n"
	.string "it, but I'm not in\p"
	.string "the mood for a\n"
	.string "battle now.\p"
	.string "Take a good look\n"
	.string "around you…\p"
	.string "A volcano erupts,\n"
	.string "and just like\p"
	.string "that, a whole town\n"
	.string "disappears.\p"
	.string "We can go on win-\n"
	.string "ning and losing in\p"
	.string "POKéMON. But if\n"
	.string "nature so much as\p"
	.string "twitches, we can\n"
	.string "lose in a second.\p"
	.string "…\p"
	.string "That's the way it\n"
	.string "is…\p"
	.string "But, anyway, I'm\n"
	.string "still a trainer.\p"
	.string "If I see a strong\n"
	.string "opponent, it makes\l"
	.string "me want to battle.\p"
	.string "If you want to\n"
	.string "battle me, come to\l"
	.string "the VIRIDIAN GYM.\p"
	.string "I'll take you on\n"
	.string "then.$"

CinnabarIslandBlueTeleport:
	@ TODO: teleport_from
	step_end

CinnabarIslandPokecenterSign_Text_0:
	.string "Heal Your POKéMON!\n"
	.string "POKéMON CENTER$"

CinnabarIslandGymSign_Text_0:
	.string "There's a notice\n"
	.string "here…\p"
	.string "CINNABAR GYM has\n"
	.string "relocated to SEA-\l"
	.string "FOAM ISLANDS.\p"
	.string "BLAINE$"

CinnabarIslandSign_Text_0:
	.string "CINNABAR ISLAND\p"
	.string "The Fiery Town of\n"
	.string "Burning Desire$"
