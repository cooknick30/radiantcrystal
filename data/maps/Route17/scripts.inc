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



Route17_TrainerBikerRiley_Script::
	message Route17_BikerRileyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route17_TrainerBikerJoel::
	trainerbattle_single TRAINER_BIKER_JOEL, Route17_BikerJoelSeenText, Route17_BikerJoelBeatenText
	goto Route17_TrainerBikerJoel_Script



Route17_TrainerBikerJoel_Script::
	message Route17_BikerJoelAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route17_TrainerBikerGlenn::
	trainerbattle_single TRAINER_BIKER_GLENN, Route17_BikerGlennSeenText, Route17_BikerGlennBeatenText
	goto Route17_TrainerBikerGlenn_Script



Route17_TrainerBikerGlenn_Script::
	message Route17_BikerGlennAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route17_TrainerBikerCharles::
	trainerbattle_single TRAINER_BIKER_CHARLES, Route17_BikerCharlesSeenText, Route17_BikerCharlesBeatenText
	goto Route17_TrainerBikerCharles_Script



Route17_TrainerBikerCharles_Script::
	message Route17_BikerCharlesAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
