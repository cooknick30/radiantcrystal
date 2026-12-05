UnionCave_B2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, UnionCaveB2FLaprasCallback_Callback
	.byte 0


UnionCaveB2FElixer::
	finditem ITEM_ELIXIR
	return


UnionCaveB2FHyperPotion::
	finditem ITEM_HYPER_POTION
	return


UnionCaveB2FLaprasCallback_Callback::
	goto_if_set FLAG_ENGINE_UNION_CAVE_LAPRAS, UnionCaveB2FLaprasCallback_NoAppear_Callback
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 5
	goto_if_eq UnionCaveB2FLaprasCallback_Appear_Callback
	goto UnionCaveB2FLaprasCallback_NoAppear_Callback

UnionCaveB2FLaprasCallback_NoAppear_Callback::
	setflag FLAG_UNION_CAVE_B2F_LAPRAS
	end

UnionCaveB2FLaprasCallback_Appear_Callback::
	clearflag FLAG_UNION_CAVE_B2F_LAPRAS
	end

UnionCaveB2F_TrainerCooltrainermNick::
	trainerbattle_single TRAINER_COOLTRAINER_M_NICK, UnionCaveB2F_CooltrainermNickSeenText, UnionCaveB2F_CooltrainermNickBeatenText
	goto UnionCaveB2F_TrainerCooltrainermNick_Script

UnionCaveB2F_CooltrainermNickSeenText:
	.string "There are two\n"
	.string "kinds of people.\p"
	.string "Those who have\n"
	.string "style, and those\l"
	.string "who don't.\p"
	.string "What kind of\n"
	.string "person are you?$"

UnionCaveB2F_CooltrainermNickBeatenText:
	.string "You've got\n"
	.string "dazzling style!$"

UnionCaveB2F_TrainerCooltrainermNick_Script::
	message UnionCaveB2F_CooltrainermNickAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

UnionCaveB2F_CooltrainermNickAfterBattleText:
	.string "Your POKéMON style\n"
	.string "is stunning and\l"
	.string "colorful, I admit.\p"
	.string "You'll just keep\n"
	.string "getting better!$"

UnionCaveB2F_TrainerCooltrainerfGwen::
	trainerbattle_single TRAINER_COOLTRAINER_F_GWEN, UnionCaveB2F_CooltrainerfGwenSeenText, UnionCaveB2F_CooltrainerfGwenBeatenText
	goto UnionCaveB2F_TrainerCooltrainerfGwen_Script

UnionCaveB2F_CooltrainerfGwenSeenText:
	.string "I'm in training.\n"
	.string "Care for a round?$"

UnionCaveB2F_CooltrainerfGwenBeatenText:
	.string "Aww, no! You're\n"
	.string "too good for me.$"

UnionCaveB2F_TrainerCooltrainerfGwen_Script::
	message UnionCaveB2F_CooltrainerfGwenAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

UnionCaveB2F_CooltrainerfGwenAfterBattleText:
	.string "I'm going to train\n"
	.string "by myself until I\l"
	.string "improve.$"

UnionCaveB2F_TrainerCooltrainerfEmma::
	trainerbattle_single TRAINER_COOLTRAINER_F_EMMA, UnionCaveB2F_CooltrainerfEmmaSeenText, UnionCaveB2F_CooltrainerfEmmaBeatenText
	goto UnionCaveB2F_TrainerCooltrainerfEmma_Script

UnionCaveB2F_CooltrainerfEmmaSeenText:
	.string "If the POKéMON I\n"
	.string "liked were there,\l"
	.string "I'd go anywhere.\p"
	.string "That's what a real\n"
	.string "trainer does.$"

UnionCaveB2F_CooltrainerfEmmaBeatenText:
	.string "I'd rather pet my\n"
	.string "babies than this!$"

UnionCaveB2F_TrainerCooltrainerfEmma_Script::
	message UnionCaveB2F_CooltrainerfEmmaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

UnionCaveB2F_CooltrainerfEmmaAfterBattleText:
	.string "Just once a week,\n"
	.string "a POKéMON comes to\l"
	.string "the water's edge.\p"
	.string "I wanted to see\n"
	.string "that POKéMON…$"

UnionCaveB2F_UnionCaveLapras::
	lock
	faceplayer
	playmoncry SPECIES_LAPRAS, 0
	setwildbattle SPECIES_LAPRAS, 20, ITEM_NONE
	dowildbattle
	removeobject 6
	setflag FLAG_ENGINE_UNION_CAVE_LAPRAS
	releaseall
	end
