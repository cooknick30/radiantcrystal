Route17_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route17AlwaysOnBikeCallback_Callback
	.byte 0


Route17AlwaysOnBikeCallback_Callback::
	setflag FLAG_ENGINE_ALWAYS_ON_BIKE
	setflag FLAG_ENGINE_DOWNHILL
	end

Route17_TrainerBikerRiley::
	trainerbattle_single TRAINER_BIKER_RILEY, Route17_BikerRileySeenText, Route17_BikerRileyBeatenText
	goto Route17_TrainerBikerRiley_Script

Route17_BikerRileySeenText:
	.string "Hey, you! You're\n"
	.string "from JOHTO, huh?$"

Route17_BikerRileyBeatenText:
	.string "Whoa, you kick!$"

Route17_TrainerBikerRiley_Script::
	message Route17_BikerRileyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route17_BikerRileyAfterBattleText:
	.string "Don't get cocky,\n"
	.string "you JOHTO punk!$"

Route17_TrainerBikerJoel::
	trainerbattle_single TRAINER_BIKER_JOEL, Route17_BikerJoelSeenText, Route17_BikerJoelBeatenText
	goto Route17_TrainerBikerJoel_Script

Route17_BikerJoelSeenText:
	.string "Wow. That's a cool\n"
	.string "BICYCLE!$"

Route17_BikerJoelBeatenText:
	.string "But you don't just\n"
	.string "look cool…$"

Route17_TrainerBikerJoel_Script::
	message Route17_BikerJoelAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route17_BikerJoelAfterBattleText:
	.string "I look cool, but\n"
	.string "I'm weak, so I'm\l"
	.string "not really cool.\p"
	.string "I have to train\n"
	.string "harder…$"

Route17_TrainerBikerGlenn::
	trainerbattle_single TRAINER_BIKER_GLENN, Route17_BikerGlennSeenText, Route17_BikerGlennBeatenText
	goto Route17_TrainerBikerGlenn_Script

Route17_BikerGlennSeenText:
	.string "Hey! Want to have\n"
	.string "a speed battle?$"

Route17_BikerGlennBeatenText:
	.string "Yikes! You've got\n"
	.string "awesome torque!$"

Route17_TrainerBikerGlenn_Script::
	message Route17_BikerGlennAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route17_BikerGlennAfterBattleText:
	.string "Hands-free riding\n"
	.string "is considered cool\l"
	.string "on CYCLING ROAD.$"

Route17_TrainerBikerCharles::
	trainerbattle_single TRAINER_BIKER_CHARLES, Route17_BikerCharlesSeenText, Route17_BikerCharlesBeatenText
	goto Route17_TrainerBikerCharles_Script

Route17_BikerCharlesSeenText:
	.string "We're fearless\n"
	.string "highway stars!$"

Route17_BikerCharlesBeatenText:
	.string "Arrrgh! Crash and\n"
	.string "burn!$"

Route17_TrainerBikerCharles_Script::
	message Route17_BikerCharlesAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route17_BikerCharlesAfterBattleText:
	.string "Reckless driving\n"
	.string "causes accidents!\l"
	.string "Take it easy!$"
