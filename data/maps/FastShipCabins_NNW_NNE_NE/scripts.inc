FastShipCabins_NNW_NNE_NE_MapScripts::
	.byte 0


FastShipCabins_NNW_NNE_NE_TrainerCooltrainermSean::
	trainerbattle_single TRAINER_COOLTRAINER_M_SEAN, FastShipCabins_NNW_NNE_NE_CooltrainermSeanSeenText, FastShipCabins_NNW_NNE_NE_CooltrainermSeanBeatenText
	goto FastShipCabins_NNW_NNE_NE_TrainerCooltrainermSean_Script

FastShipCabins_NNW_NNE_NE_CooltrainermSeanSeenText:
	.string "I'm going to KANTO\n"
	.string "to test my skills.$"

FastShipCabins_NNW_NNE_NE_CooltrainermSeanBeatenText:
	.string "I wanted to win!$"

FastShipCabins_NNW_NNE_NE_TrainerCooltrainermSean_Script::
	message FastShipCabins_NNW_NNE_NE_CooltrainermSeanAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipCabins_NNW_NNE_NE_CooltrainermSeanAfterBattleText:
	.string "Trainers from\n"
	.string "JOHTO can battle\p"
	.string "with KANTO GYM\n"
	.string "LEADERS.$"

FastShipCabins_NNW_NNE_NE_TrainerCooltrainerfCarol::
	trainerbattle_single TRAINER_COOLTRAINER_F_CAROL, FastShipCabins_NNW_NNE_NE_CooltrainerfCarolSeenText, FastShipCabins_NNW_NNE_NE_CooltrainerfCarolBeatenText
	goto FastShipCabins_NNW_NNE_NE_TrainerCooltrainerfCarol_Script

FastShipCabins_NNW_NNE_NE_CooltrainerfCarolSeenText:
	.string "I'm training to\n"
	.string "become the CHAMP!$"

FastShipCabins_NNW_NNE_NE_CooltrainerfCarolBeatenText:
	.string "What's so differ-\n"
	.string "ent between us?$"

FastShipCabins_NNW_NNE_NE_TrainerCooltrainerfCarol_Script::
	message FastShipCabins_NNW_NNE_NE_CooltrainerfCarolAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipCabins_NNW_NNE_NE_CooltrainerfCarolAfterBattleText:
	.string "I'm going to beat\n"
	.string "you someday!$"

FastShipCabins_NNW_NNE_NE_TrainerPokemaniacEthan::
	trainerbattle_single TRAINER_POKEMANIAC_ETHAN, FastShipCabins_NNW_NNE_NE_PokemaniacEthanSeenText, FastShipCabins_NNW_NNE_NE_PokemaniacEthanBeatenText
	goto FastShipCabins_NNW_NNE_NE_TrainerPokemaniacEthan_Script

FastShipCabins_NNW_NNE_NE_PokemaniacEthanSeenText:
	.string "Do you know LILY?\n"
	.string "She's a hot DJ in\l"
	.string "KANTO.$"

FastShipCabins_NNW_NNE_NE_PokemaniacEthanBeatenText:
	.string "Gyaaaah!$"

FastShipCabins_NNW_NNE_NE_TrainerPokemaniacEthan_Script::
	message FastShipCabins_NNW_NNE_NE_PokemaniacEthanAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipCabins_NNW_NNE_NE_PokemaniacEthanAfterBattleText:
	.string "LILY's nice, but\n"
	.string "MARY's the best!\p"
	.string "I want to check\n"
	.string "out JOHTO's radio\l"
	.string "programs!$"

FastShipCabins_NNW_NNE_NE_TrainerHikerNoland::
	trainerbattle_single TRAINER_HIKER_NOLAND, FastShipCabins_NNW_NNE_NE_HikerNolandSeenText, FastShipCabins_NNW_NNE_NE_HikerNolandBeatenText
	goto FastShipCabins_NNW_NNE_NE_TrainerHikerNoland_Script

FastShipCabins_NNW_NNE_NE_HikerNolandSeenText:
	.string "Are you alone?\n"
	.string "Then let's battle!$"

FastShipCabins_NNW_NNE_NE_HikerNolandBeatenText:
	.string "That's too much to\n"
	.string "handle!$"

FastShipCabins_NNW_NNE_NE_TrainerHikerNoland_Script::
	message FastShipCabins_NNW_NNE_NE_HikerNolandAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipCabins_NNW_NNE_NE_HikerNolandAfterBattleText:
	.string "I wonder if there\n"
	.string "are any mountains\p"
	.string "worth climbing in\n"
	.string "KANTO?$"

FastShipCabins_NNW_NNE_NE_FastShipLazySailorScript::
	lock
	playbgm MUS_ENCOUNTER_MALE, FALSE
	faceplayer
	message FastShipCabins_NNW_NNE_NE_SailorStanlySeenText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_SAILOR_STANLY, FastShipCabins_NNW_NNE_NE_SailorStanlyBeatenText
	special HealPlayerParty
	setflag FLAG_BEAT_SAILOR_STANLY
	message FastShipCabins_NNW_NNE_NE_SailorStanlyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_FAST_SHIP_LAZY_SAILOR
	setvar VAR_SCENE_FAST_SHIP_B1F, SCENE_FASTSHIPB1F_NOOP
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 3
	goto_if_eq FastShipCabins_NNW_NNE_NE_FastShipLazySailorScript_Movement2
	applymovement 5, FastShipCabins_NNW_NNE_NE_FastShipLazySailorLeavesMovement1
	waitmovement 0
	playse SE_EXIT
	removeobject 5
	waitse
	releaseall
	end

FastShipCabins_NNW_NNE_NE_SailorStanlySeenText:
	.string "Yeah, I'm a sail-\n"
	.string "or, all right.\p"
	.string "I wasn't goofing\n"
	.string "off!\p"
	.string "This cabin was\n"
	.string "vacant, so I just\l"
	.string "took a quick nap!\p"
	.string "Ah, forget it!\n"
	.string "Let's battle!$"

FastShipCabins_NNW_NNE_NE_SailorStanlyBeatenText:
	.string "Sorry! It's all my\n"
	.string "fault!$"

FastShipCabins_NNW_NNE_NE_SailorStanlyAfterBattleText:
	.string "Being a sailor, I\n"
	.string "have to do phys-\l"
	.string "ical labor. It's\l"
	.string "exhausting!$"

FastShipCabins_NNW_NNE_NE_FastShipLazySailorScript_Movement2::
	applymovement 5, FastShipCabins_NNW_NNE_NE_FastShipLazySailorLeavesMovement2
	waitmovement 0
	playse SE_EXIT
	removeobject 5
	waitse
	releaseall
	end

FastShipCabins_NNW_NNE_NE_FastShipLazySailorLeavesMovement1:
	walk_left
	walk_left
	walk_up
	walk_up
	step_end

FastShipCabins_NNW_NNE_NE_FastShipLazySailorLeavesMovement2:
	walk_down
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	step_end

FastShipCabins_NNW_NNE_NE_TrainerGentlemanEdward::
	trainerbattle_single TRAINER_GENTLEMAN_EDWARD, FastShipCabins_NNW_NNE_NE_GentlemanEdwardSeenText, FastShipCabins_NNW_NNE_NE_GentlemanEdwardBeatenText
	goto FastShipCabins_NNW_NNE_NE_TrainerGentlemanEdward_Script

FastShipCabins_NNW_NNE_NE_GentlemanEdwardSeenText:
	.string "Oh, no. I've lost\n"
	.string "something that's\l"
	.string "very important.$"

FastShipCabins_NNW_NNE_NE_GentlemanEdwardBeatenText:
	.string "I… I can't find\n"
	.string "it…$"

FastShipCabins_NNW_NNE_NE_TrainerGentlemanEdward_Script::
	message FastShipCabins_NNW_NNE_NE_GentlemanEdwardAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipCabins_NNW_NNE_NE_GentlemanEdwardAfterBattleText:
	.string "I give up.\n"
	.string "You don't have to\p"
	.string "look. Just forget\n"
	.string "about it!$"

FastShipCabins_NNW_NNE_NE_TrainerBurglarCorey::
	trainerbattle_single TRAINER_BURGLAR_COREY, FastShipCabins_NNW_NNE_NE_BurglarCoreySeenText, FastShipCabins_NNW_NNE_NE_BurglarCoreyBeatenText
	goto FastShipCabins_NNW_NNE_NE_TrainerBurglarCorey_Script

FastShipCabins_NNW_NNE_NE_BurglarCoreySeenText:
	.string "Yeehaw!\n"
	.string "Lucky!$"

FastShipCabins_NNW_NNE_NE_BurglarCoreyBeatenText:
	.string "How unlucky!\n"
	.string "I lost!$"

FastShipCabins_NNW_NNE_NE_TrainerBurglarCorey_Script::
	message FastShipCabins_NNW_NNE_NE_BurglarCoreyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipCabins_NNW_NNE_NE_BurglarCoreyAfterBattleText:
	.string "I found a pretty\n"
	.string "coin here.\p"
	.string "Someone must have\n"
	.string "lost it…$"

FastShipCabins_NNW_NNE_NETrashcan::
	lockall
	goto Crystal_Std_TrashCanScript
