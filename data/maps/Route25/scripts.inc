Route25_MapScripts::
	.byte 0


Route25Protein::
	finditem ITEM_PROTEIN
	return


BillsHouseSign::
	msgbox BillsHouseSign_Text_0, MSGBOX_SIGN
	return


Route25_ObjectEvent::
	lock
	faceplayer
	message Route25_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route25_ObjectEventText:
	.string "Object event$"

Route25_TrainerSchoolboyDudley::
	trainerbattle_single TRAINER_SCHOOLBOY_DUDLEY, Route25_SchoolboyDudleySeenText, Route25_SchoolboyDudleyBeatenText
	goto Route25_TrainerSchoolboyDudley_Script

Route25_SchoolboyDudleySeenText:
	.string "Beat the six of us\n"
	.string "trainers to win a\l"
	.string "fabulous prize!\p"
	.string "Think you've got\n"
	.string "what it takes?$"

Route25_SchoolboyDudleyBeatenText:
	.string "Whoo! Good stuff.$"

Route25_TrainerSchoolboyDudley_Script::
	message Route25_SchoolboyDudleyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route25_SchoolboyDudleyAfterBattleText:
	.string "I did my best.\n"
	.string "I have no regrets.$"

Route25_TrainerLassEllen::
	trainerbattle_single TRAINER_LASS_ELLEN, Route25_LassEllenSeenText, Route25_LassEllenBeatenText
	goto Route25_TrainerLassEllen_Script

Route25_LassEllenSeenText:
	.string "I'm second.\n"
	.string "Now it's serious!$"

Route25_LassEllenBeatenText:
	.string "How could I lose?$"

Route25_TrainerLassEllen_Script::
	message Route25_LassEllenAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route25_LassEllenAfterBattleText:
	.string "I did my best.\n"
	.string "I have no regrets.$"

Route25_TrainerSchoolboyJoe::
	trainerbattle_single TRAINER_SCHOOLBOY_JOE, Route25_SchoolboyJoeSeenText, Route25_SchoolboyJoeBeatenText
	goto Route25_TrainerSchoolboyJoe_Script

Route25_SchoolboyJoeSeenText:
	.string "Here's No. 3!\n"
	.string "I won't be easy.$"

Route25_SchoolboyJoeBeatenText:
	.string "Ow! Stomped flat!$"

Route25_TrainerSchoolboyJoe_Script::
	message Route25_SchoolboyJoeAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route25_SchoolboyJoeAfterBattleText:
	.string "I did my best.\n"
	.string "I have no regrets.$"

Route25_TrainerLassLaura::
	trainerbattle_single TRAINER_LASS_LAURA, Route25_LassLauraSeenText, Route25_LassLauraBeatenText
	goto Route25_TrainerLassLaura_Script

Route25_LassLauraSeenText:
	.string "I'm No. 4!\n"
	.string "Getting tired?$"

Route25_LassLauraBeatenText:
	.string "I lost too…$"

Route25_TrainerLassLaura_Script::
	message Route25_LassLauraAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route25_LassLauraAfterBattleText:
	.string "I did my best.\n"
	.string "I have no regrets.$"

Route25_TrainerCamperLloyd::
	trainerbattle_single TRAINER_CAMPER_LLOYD, Route25_CamperLloydSeenText, Route25_CamperLloydBeatenText
	goto Route25_TrainerCamperLloyd_Script

Route25_CamperLloydSeenText:
	.string "OK! I'm No. 5.\n"
	.string "I'll stomp you!$"

Route25_CamperLloydBeatenText:
	.string "Whoa! Too much.$"

Route25_TrainerCamperLloyd_Script::
	message Route25_CamperLloydAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route25_CamperLloydAfterBattleText:
	.string "I did my best.\n"
	.string "I have no regrets.$"

Route25_TrainerLassShannon::
	trainerbattle_single TRAINER_LASS_SHANNON, Route25_LassShannonSeenText, Route25_LassShannonBeatenText
	goto Route25_TrainerLassShannon_Script

Route25_LassShannonSeenText:
	.string "I'm the last in\n"
	.string "line, but I tell\l"
	.string "you, I'm tough!$"

Route25_LassShannonBeatenText:
	.string "You're kidding.$"

Route25_TrainerLassShannon_Script::
	message Route25_LassShannonAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route25_LassShannonAfterBattleText:
	.string "I did my best.\n"
	.string "I have no regrets.$"

Route25_TrainerSupernerdPat::
	trainerbattle_single TRAINER_SUPER_NERD_PAT, Route25_SupernerdPatSeenText, Route25_SupernerdPatBeatenText
	goto Route25_TrainerSupernerdPat_Script

Route25_SupernerdPatSeenText:
	.string "Mufufufu…\p"
	.string "I have nothing to\n"
	.string "do with the six-\l"
	.string "pack trainers.\p"
	.string "I waited here to\n"
	.string "beat you when you\p"
	.string "were tired out by\n"
	.string "all the battles.$"

Route25_SupernerdPatBeatenText:
	.string "Aren't you tired\n"
	.string "at all?$"

Route25_TrainerSupernerdPat_Script::
	message Route25_SupernerdPatAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route25_SupernerdPatAfterBattleText:
	.string "I'm sorry… I won't\n"
	.string "cheat anymore…$"

Route25_TrainerCooltrainermKevin::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_COOLTRAINERM_KEVIN, Route25_TrainerCooltrainermKevin_AfterBattle
	goto_if_set FLAG_CLEARED_NUGGET_BRIDGE, Route25_TrainerCooltrainermKevin_AfterNuggetBridge
	message Route25_CooltrainermKevinNuggetText
	waitmessage
	waitbuttonpress
	giveitem ITEM_NUGGET, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route25_TrainerCooltrainermKevin_NoRoomForNugget
	setflag FLAG_CLEARED_NUGGET_BRIDGE
	goto Route25_TrainerCooltrainermKevin_AfterNuggetBridge

Route25_TrainerCooltrainermKevin_AfterBattle::
	message Route25_CooltrainermKevinAfterBattleText
	waitmessage
	waitbuttonpress
	goto Route25_TrainerCooltrainermKevin_NoRoomForNugget

Route25_TrainerCooltrainermKevin_AfterNuggetBridge::
	message Route25_CooltrainermKevinSeenText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_COOLTRAINER_M_KEVIN, Route25_CooltrainermKevinBeatenText
	setflag FLAG_BEAT_COOLTRAINERM_KEVIN
	goto Route25_TrainerCooltrainermKevin_AfterBattle

Route25_CooltrainermKevinNuggetText:
	.string "You took on one\n"
	.string "more battle than\p"
	.string "you expected, but\n"
	.string "you won anyway.\p"
	.string "As promised, you\n"
	.string "win a prize.$"

Route25_TrainerCooltrainermKevin_NoRoomForNugget::
	closemessage
	releaseall
	end

Route25_CooltrainermKevinAfterBattleText:
	.string "That was a great\n"
	.string "battle!\p"
	.string "You and your POKé-\n"
	.string "MON are truly out-\l"
	.string "standing!$"

Route25_CooltrainermKevinSeenText:
	.string "But after seeing\n"
	.string "how you battle, I\p"
	.string "want to see how\n"
	.string "I'll fare.\p"
	.string "How about it? Let\n"
	.string "me take you on.$"

Route25_CooltrainermKevinBeatenText:
	.string "I've never had a\n"
	.string "battle this good!$"

Route25MistyDate1Script::
	lockall
	applymovement 1, Crystal_Movement_EmoteHappy
	waitmovement 0
	delay 60
	applymovement 2, Crystal_Movement_EmoteShock
	waitmovement 0
	turnobject 1, DIR_SOUTH
	applymovement 2, Route25MistysDateLeavesMovement1
	waitmovement 0
	removeobject 2
	delay 30
	playbgm MUS_ENCOUNTER_FEMALE, FALSE
	turnobject 1, DIR_NORTH
	delay 20
	applymovement 1, Route25MistyApproachesPlayerMovement1
	waitmovement 0
	message Route25MistyDateText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	applymovement 1, Route25MistyLeavesPlayerMovement1
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	applymovement 1, Route25MistyLeavesMovement
	waitmovement 0
	removeobject 1
	clearflag FLAG_TRAINERS_IN_CERULEAN_GYM
	setvar VAR_SCENE_ROUTE_25, SCENE_ROUTE25_NOOP
	fadedefaultbgm
	releaseall
	end

Route25MistysDateLeavesMovement1:
	walk_fast_down
	step_end

Route25MistyApproachesPlayerMovement1:
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	step_end

Route25MistyDateText:
	.string "MISTY: Aww! Why\n"
	.string "did you have to\p"
	.string "show up and bug us\n"
	.string "now?\p"
	.string "Do you know what\n"
	.string "they call people\l"
	.string "like you?\p"
	.string "Pests! You heard\n"
	.string "me right, pest!\p"
	.string "…\p"
	.string "…Oh? Those BADGES\n"
	.string "you have… Are they\l"
	.string "JOHTO GYM BADGES?\p"
	.string "If you have eight,\n"
	.string "you must be good.\p"
	.string "OK, then. Come to\n"
	.string "CERULEAN GYM.\p"
	.string "I'll be happy to\n"
	.string "take you on.\p"
	.string "I'm MISTY, the\n"
	.string "GYM LEADER in\l"
	.string "CERULEAN.$"

Route25MistyLeavesPlayerMovement1:
	walk_down
	walk_left
	step_end

Route25MistyLeavesMovement:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

Route25MistyDate2Script::
	lockall
	applymovement 1, Crystal_Movement_EmoteHappy
	waitmovement 0
	delay 60
	applymovement 2, Crystal_Movement_EmoteShock
	waitmovement 0
	turnobject 1, DIR_SOUTH
	applymovement 2, Route25MistysDateLeavesMovement2
	waitmovement 0
	removeobject 2
	delay 30
	playbgm MUS_ENCOUNTER_FEMALE, FALSE
	turnobject 1, DIR_NORTH
	delay 20
	applymovement 1, Route25MistyApproachesPlayerMovement2
	waitmovement 0
	message Route25MistyDateText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	applymovement 1, Route25MistyLeavesPlayerMovement2
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	applymovement 1, Route25MistyLeavesMovement
	waitmovement 0
	removeobject 1
	clearflag FLAG_TRAINERS_IN_CERULEAN_GYM
	setvar VAR_SCENE_ROUTE_25, SCENE_ROUTE25_NOOP
	fadedefaultbgm
	releaseall
	end

Route25MistysDateLeavesMovement2:
	walk_fast_down
	walk_fast_down
	step_end

Route25MistyApproachesPlayerMovement2:
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	step_end

Route25MistyLeavesPlayerMovement2:
	walk_up
	walk_left
	step_end

BillsHouseSign_Text_0:
	.string "SEA COTTAGE\n"
	.string "BILL'S HOUSE$"
