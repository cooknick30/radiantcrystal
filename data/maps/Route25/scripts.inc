Route25_MapScripts::
	.byte 0


Route25Protein::
	finditem ITEM_PROTEIN
	return


BillsHouseSign::
	msgbox Route25_Text_BillsHouseSignText, MSGBOX_SIGN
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


Route25_TrainerSchoolboyDudley::
	trainerbattle_single TRAINER_SCHOOLBOY_DUDLEY, Route25_SchoolboyDudleySeenText, Route25_SchoolboyDudleyBeatenText
	goto Route25_TrainerSchoolboyDudley_Script



Route25_TrainerSchoolboyDudley_Script::
	message Route25_SchoolboyDudleyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route25_TrainerLassEllen::
	trainerbattle_single TRAINER_LASS_ELLEN, Route25_LassEllenSeenText, Route25_LassEllenBeatenText
	goto Route25_TrainerLassEllen_Script



Route25_TrainerLassEllen_Script::
	message Route25_LassEllenAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route25_TrainerSchoolboyJoe::
	trainerbattle_single TRAINER_SCHOOLBOY_JOE, Route25_SchoolboyJoeSeenText, Route25_SchoolboyJoeBeatenText
	goto Route25_TrainerSchoolboyJoe_Script



Route25_TrainerSchoolboyJoe_Script::
	message Route25_SchoolboyJoeAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route25_TrainerLassLaura::
	trainerbattle_single TRAINER_LASS_LAURA, Route25_LassLauraSeenText, Route25_LassLauraBeatenText
	goto Route25_TrainerLassLaura_Script



Route25_TrainerLassLaura_Script::
	message Route25_LassLauraAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route25_TrainerCamperLloyd::
	trainerbattle_single TRAINER_CAMPER_LLOYD, Route25_CamperLloydSeenText, Route25_CamperLloydBeatenText
	goto Route25_TrainerCamperLloyd_Script



Route25_TrainerCamperLloyd_Script::
	message Route25_CamperLloydAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route25_TrainerLassShannon::
	trainerbattle_single TRAINER_LASS_SHANNON, Route25_LassShannonSeenText, Route25_LassShannonBeatenText
	goto Route25_TrainerLassShannon_Script



Route25_TrainerLassShannon_Script::
	message Route25_LassShannonAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route25_TrainerSupernerdPat::
	trainerbattle_single TRAINER_SUPER_NERD_PAT, Route25_SupernerdPatSeenText, Route25_SupernerdPatBeatenText
	goto Route25_TrainerSupernerdPat_Script



Route25_TrainerSupernerdPat_Script::
	message Route25_SupernerdPatAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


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


Route25_TrainerCooltrainermKevin_NoRoomForNugget::
	closemessage
	releaseall
	end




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
