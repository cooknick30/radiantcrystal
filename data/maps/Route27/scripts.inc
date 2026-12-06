Route27_MapScripts::
	.byte 0


Route27TMSolarbeam::
	finditem ITEM_TM22_SOLARBEAM
	return


Route27RareCandy::
	finditem ITEM_RARE_CANDY
	return


Route27FisherScript::
	msgbox Route27_Text_Route27FisherText, MSGBOX_NPC
	return


TohjoFallsSign::
	msgbox Route27_Text_TohjoFallsSignText, MSGBOX_SIGN
	return


Route27_TrainerCooltrainermBlake::
	trainerbattle_single TRAINER_COOLTRAINER_M_BLAKE, Route27_CooltrainermBlakeSeenText, Route27_CooltrainermBlakeBeatenText
	goto Route27_TrainerCooltrainermBlake_Script



Route27_TrainerCooltrainermBlake_Script::
	message Route27_CooltrainermBlakeAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route27_TrainerCooltrainermBrian::
	trainerbattle_single TRAINER_COOLTRAINER_M_BRIAN, Route27_CooltrainermBrianSeenText, Route27_CooltrainermBrianBeatenText
	goto Route27_TrainerCooltrainermBrian_Script



Route27_TrainerCooltrainermBrian_Script::
	message Route27_CooltrainermBrianAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route27_TrainerCooltrainerfReena::
	trainerbattle_single TRAINER_COOLTRAINER_F_REENA_1, Route27_CooltrainerfReenaSeenText, Route27_CooltrainerfReenaBeatenText
	goto Route27_TrainerCooltrainerfReena_Script



Route27_TrainerCooltrainerfReena_Script::
	setvar VAR_0x8008, 5
	call CrystalPhoneRematchNpcScript
	releaseall
	end

Route27_TrainerCooltrainerfMegan::
	trainerbattle_single TRAINER_COOLTRAINER_F_MEGAN, Route27_CooltrainerfMeganSeenText, Route27_CooltrainerfMeganBeatenText
	goto Route27_TrainerCooltrainerfMegan_Script



Route27_TrainerCooltrainerfMegan_Script::
	message Route27_CooltrainerfMeganAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route27_TrainerPsychicGilbert::
	trainerbattle_single TRAINER_PSYCHIC_GILBERT, Route27_PsychicGilbertSeenText, Route27_PsychicGilbertBeatenText
	goto Route27_TrainerPsychicGilbert_Script



Route27_TrainerPsychicGilbert_Script::
	message Route27_PsychicGilbertAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route27_TrainerBirdKeeperJose2::
	trainerbattle_single TRAINER_BIRD_KEEPER_JOSE_2, Route27_BirdKeeperJose2SeenText, Route27_BirdKeeperJose2BeatenText
	goto Route27_TrainerBirdKeeperJose2_Script



Route27_TrainerBirdKeeperJose2_Script::
	setvar VAR_0x8008, 4
	call CrystalPhoneRematchNpcScript
	releaseall
	end

Route27_FirstStepIntoKantoLeftScene::
	lockall
	turnobject 9, DIR_WEST
	applymovement 9, Crystal_Movement_EmoteShock
	waitmovement 0
	applymovement 9, Route27FisherStepLeftTwiceMovement
	waitmovement 0
	goto Route27_FirstStepIntoKantoScene_Continue

Route27FisherStepLeftTwiceMovement:
	walk_left
	walk_left
	step_end

Route27_FirstStepIntoKantoScene_Continue::
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	message Route27FisherHeyText
	waitmessage
	waitbuttonpress
	message Route27FisherText
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_SCENE_ROUTE_27, SCENE_ROUTE27_NOOP
	releaseall
	end



Route27_FirstStepIntoKantoRightScene::
	lockall
	turnobject 9, DIR_WEST
	applymovement 9, Crystal_Movement_EmoteShock
	waitmovement 0
	applymovement 9, Route27FisherStepLeftOnceMovement
	waitmovement 0
	goto Route27_FirstStepIntoKantoScene_Continue

Route27FisherStepLeftOnceMovement:
	walk_left
	step_end
