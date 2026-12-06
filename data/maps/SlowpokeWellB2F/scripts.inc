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


SlowpokeWellB2FGymGuideScript_NoRoom::
	closemessage
	releaseall
	end
