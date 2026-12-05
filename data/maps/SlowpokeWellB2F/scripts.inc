SlowpokeWellB2F_MapScripts::
	.byte 0


SlowpokeWellB2FTMRainDance::
	finditem ITEM_TM18_RAIN_DANCE
	return


SlowpokeWellB2FGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_KINGS_ROCK_IN_SLOWPOKE_WELL, SlowpokeWellB2FGymGuideScript_GotKingsRock
	message SlowpokeWellB2FGymGuideText
	waitmessage
	waitbuttonpress
	giveitem ITEM_KINGS_ROCK, 1
	compare VAR_RESULT, FALSE
	goto_if_eq SlowpokeWellB2FGymGuideScript_NoRoom
	setflag FLAG_GOT_KINGS_ROCK_IN_SLOWPOKE_WELL
	goto SlowpokeWellB2FGymGuideScript_NoRoom

SlowpokeWellB2FGymGuideScript_GotKingsRock::
	message SlowpokeWellB2FGymGuideText_GotKingsRock
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SlowpokeWellB2FGymGuideText:
	.string "I'm waiting to see\n"
	.string "SLOWPOKE's moment\l"
	.string "of evolution.\p"
	.string "Through observa-\n"
	.string "tion, I made a new\l"
	.string "discovery.\p"
	.string "A SLOWPOKE with a\n"
	.string "KING'S ROCK often\p"
	.string "gets bitten by a\n"
	.string "SHELLDER.\p"
	.string "Here, I'll share a\n"
	.string "KING'S ROCK with\l"
	.string "you.$"

SlowpokeWellB2FGymGuideScript_NoRoom::
	closemessage
	releaseall
	end

SlowpokeWellB2FGymGuideText_GotKingsRock:
	.string "I'm going to be\n"
	.string "like SLOWPOKE.\p"
	.string "I'll wait patient-\n"
	.string "ly, so I can see\l"
	.string "one evolve.$"
