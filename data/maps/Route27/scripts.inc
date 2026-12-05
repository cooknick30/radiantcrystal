Route27_MapScripts::
	.byte 0


Route27TMSolarbeam::
	finditem ITEM_TM22_SOLARBEAM
	return


Route27RareCandy::
	finditem ITEM_RARE_CANDY
	return


Route27FisherScript::
	msgbox Route27FisherScript_Text_0, MSGBOX_NPC
	return


TohjoFallsSign::
	msgbox TohjoFallsSign_Text_0, MSGBOX_SIGN
	return


Route27_TrainerCooltrainermBlake::
	trainerbattle_single TRAINER_COOLTRAINER_M_BLAKE, Route27_CooltrainermBlakeSeenText, Route27_CooltrainermBlakeBeatenText
	goto Route27_TrainerCooltrainermBlake_Script

Route27_CooltrainermBlakeSeenText:
	.string "You look pretty\n"
	.string "strong.\l"
	.string "Let me battle you!$"

Route27_CooltrainermBlakeBeatenText:
	.string "Yow!$"

Route27_TrainerCooltrainermBlake_Script::
	message Route27_CooltrainermBlakeAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route27_CooltrainermBlakeAfterBattleText:
	.string "If you prevail on\n"
	.string "this harsh trek,\p"
	.string "the truth will be\n"
	.string "revealed!\p"
	.string "Heh, sorry, I just\n"
	.string "wanted to say\l"
	.string "something cool.$"

Route27_TrainerCooltrainermBrian::
	trainerbattle_single TRAINER_COOLTRAINER_M_BRIAN, Route27_CooltrainermBrianSeenText, Route27_CooltrainermBrianBeatenText
	goto Route27_TrainerCooltrainermBrian_Script

Route27_CooltrainermBrianSeenText:
	.string "Hm? You're good,\n"
	.string "aren't you?$"

Route27_CooltrainermBrianBeatenText:
	.string "Just as I thought!$"

Route27_TrainerCooltrainermBrian_Script::
	message Route27_CooltrainermBrianAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route27_CooltrainermBrianAfterBattleText:
	.string "A good trainer can\n"
	.string "recognize other\l"
	.string "good trainers.$"

Route27_TrainerCooltrainerfReena::
	trainerbattle_single TRAINER_COOLTRAINER_F_REENA_1, Route27_CooltrainerfReenaSeenText, Route27_CooltrainerfReenaBeatenText
	goto Route27_TrainerCooltrainerfReena_Script

Route27_CooltrainerfReenaSeenText:
	.string "You shouldn't\n"
	.string "underestimate the\p"
	.string "wild POKéMON in\n"
	.string "these parts.$"

Route27_CooltrainerfReenaBeatenText:
	.string "Oh! You're much\n"
	.string "too strong!$"

Route27_TrainerCooltrainerfReena_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_COOLTRAINERF_REENA
	goto_if_set FLAG_ENGINE_REENA_READY_FOR_REMATCH, Route27_TrainerCooltrainerfReena_WantsBattle
	@ TODO: checkcellnum PHONE_COOLTRAINERF_REENA
	goto_if_set FLAG_ENGINE_REENA_READY_FOR_REMATCH, Route27_TrainerCooltrainerfReena_NumberAccepted
	goto_if_set FLAG_REENA_ASKED_FOR_PHONE_NUMBER, Route27_TrainerCooltrainerfReena_AskedAlready
	message Route27_CooltrainerfReenaAfterBattleText
	waitmessage
	waitbuttonpress
	setflag FLAG_REENA_ASKED_FOR_PHONE_NUMBER
	call Route27_TrainerCooltrainerfReena_AskNumber1_Call
	goto Route27_TrainerCooltrainerfReena_AskForNumber

Route27_TrainerCooltrainerfReena_WantsBattle::
	call Route27_TrainerCooltrainerfReena_Rematch_Call
	@ TODO: readmem wReenaFightCount
	compare VAR_RESULT, 2
	goto_if_eq Route27_TrainerCooltrainerfReena_Fight2
	compare VAR_RESULT, 1
	goto_if_eq Route27_TrainerCooltrainerfReena_Fight1
	compare VAR_RESULT, 0
	goto_if_eq Route27_TrainerCooltrainerfReena_LoadFight0
	goto Route27_TrainerCooltrainerfReena_Fight2

Route27_TrainerCooltrainerfReena_NumberAccepted::
	goto Crystal_Std_NumberAcceptedFScript

Route27_TrainerCooltrainerfReena_AskedAlready::
	call Route27_TrainerCooltrainerfReena_AskNumber2_Call
	goto Route27_TrainerCooltrainerfReena_AskForNumber

Route27_CooltrainerfReenaAfterBattleText:
	.string "You're just a kid,\n"
	.string "but you're not to\p"
	.string "be underestimated\n"
	.string "either.$"

Route27_TrainerCooltrainerfReena_AskNumber1_Call::
	goto Crystal_Std_AskNumber1FScript_Call

Route27_TrainerName_REENA1:
	.string "REENA$"

Route27_TrainerCooltrainerfReena_AskForNumber::
	@ TODO: askforphonenumber PHONE_COOLTRAINERF_REENA
	compare VAR_RESULT, 1
	goto_if_eq Route27_TrainerCooltrainerfReena_PhoneFull
	compare VAR_RESULT, 2
	goto_if_eq Route27_TrainerCooltrainerfReena_NumberDeclined
	bufferstring 0, Route27_TrainerName_REENA1
	call Route27_TrainerCooltrainerfReena_RegisteredNumber_Call
	goto Route27_TrainerCooltrainerfReena_NumberAccepted

Route27_TrainerCooltrainerfReena_Rematch_Call::
	goto Crystal_Std_RematchFScript_Call

Route27_TrainerCooltrainerfReena_Fight2::
	goto_if_set FLAG_RESTORED_POWER_TO_KANTO, Route27_TrainerCooltrainerfReena_LoadFight2
	goto Route27_TrainerCooltrainerfReena_Fight1

Route27_TrainerCooltrainerfReena_Fight1::
	goto_if_set FLAG_BEAT_ELITE_FOUR, Route27_TrainerCooltrainerfReena_LoadFight1
	goto Route27_TrainerCooltrainerfReena_LoadFight0

Route27_TrainerCooltrainerfReena_LoadFight0::
	trainerbattle_no_intro TRAINER_COOLTRAINER_F_REENA_1, Crystal_Text_Empty
	@ TODO: loadmem wReenaFightCount, 1
	clearflag FLAG_ENGINE_REENA_READY_FOR_REMATCH
	releaseall
	end

Route27_TrainerCooltrainerfReena_AskNumber2_Call::
	goto Crystal_Std_AskNumber2FScript_Call

Route27_TrainerCooltrainerfReena_PhoneFull::
	goto Crystal_Std_PhoneFullFScript

Route27_TrainerCooltrainerfReena_NumberDeclined::
	goto Crystal_Std_NumberDeclinedFScript

Route27_TrainerCooltrainerfReena_RegisteredNumber_Call::
	goto Crystal_Std_RegisteredNumberFScript_Call

Route27_TrainerCooltrainerfReena_LoadFight2::
	trainerbattle_no_intro TRAINER_COOLTRAINER_F_REENA_3, Crystal_Text_Empty
	clearflag FLAG_ENGINE_REENA_READY_FOR_REMATCH
	releaseall
	end

Route27_TrainerCooltrainerfReena_LoadFight1::
	trainerbattle_no_intro TRAINER_COOLTRAINER_F_REENA_2, Crystal_Text_Empty
	@ TODO: loadmem wReenaFightCount, 2
	clearflag FLAG_ENGINE_REENA_READY_FOR_REMATCH
	releaseall
	end

Route27_TrainerCooltrainerfMegan::
	trainerbattle_single TRAINER_COOLTRAINER_F_MEGAN, Route27_CooltrainerfMeganSeenText, Route27_CooltrainerfMeganBeatenText
	goto Route27_TrainerCooltrainerfMegan_Script

Route27_CooltrainerfMeganSeenText:
	.string "It's rare to see\n"
	.string "anyone come here.\p"
	.string "Are you training\n"
	.string "on your own?$"

Route27_CooltrainerfMeganBeatenText:
	.string "Oh! You're really\n"
	.string "strong!$"

Route27_TrainerCooltrainerfMegan_Script::
	message Route27_CooltrainerfMeganAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route27_CooltrainerfMeganAfterBattleText:
	.string "I'm checking out\n"
	.string "pre- and post-\l"
	.string "evolution POKéMON.\p"
	.string "Evolution really\n"
	.string "does make POKéMON\l"
	.string "stronger.\p"
	.string "But evolved forms\n"
	.string "also learn moves\l"
	.string "later on.$"

Route27_TrainerPsychicGilbert::
	trainerbattle_single TRAINER_PSYCHIC_GILBERT, Route27_PsychicGilbertSeenText, Route27_PsychicGilbertBeatenText
	goto Route27_TrainerPsychicGilbert_Script

Route27_PsychicGilbertSeenText:
	.string "Don't say a thing!\p"
	.string "Let me guess what\n"
	.string "you're thinking.\p"
	.string "Mmmmmmm…\p"
	.string "I got it! You're\n"
	.string "on the POKéMON\l"
	.string "LEAGUE challenge!$"

Route27_PsychicGilbertBeatenText:
	.string "You're too much!$"

Route27_TrainerPsychicGilbert_Script::
	message Route27_PsychicGilbertAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route27_PsychicGilbertAfterBattleText:
	.string "With your skills,\n"
	.string "you'll do well at\l"
	.string "the LEAGUE.\p"
	.string "That's what my\n"
	.string "premonition says.$"

Route27_TrainerBirdKeeperJose2::
	trainerbattle_single TRAINER_BIRD_KEEPER_JOSE_2, Route27_BirdKeeperJose2SeenText, Route27_BirdKeeperJose2BeatenText
	goto Route27_TrainerBirdKeeperJose2_Script

Route27_BirdKeeperJose2SeenText:
	.string "Tweet! Tweet!\n"
	.string "Tetweet!$"

Route27_BirdKeeperJose2BeatenText:
	.string "Tweet!$"

Route27_TrainerBirdKeeperJose2_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_BIRDKEEPER_JOSE
	goto_if_set FLAG_ENGINE_JOSE_READY_FOR_REMATCH, Route27_TrainerBirdKeeperJose2_WantsBattle
	goto_if_set FLAG_ENGINE_JOSE_HAS_STAR_PIECE, Route27_TrainerBirdKeeperJose2_HasStarPiece
	@ TODO: checkcellnum PHONE_BIRDKEEPER_JOSE
	goto_if_set FLAG_ENGINE_JOSE_HAS_STAR_PIECE, Route27_TrainerBirdKeeperJose2_NumberAccepted
	goto_if_set FLAG_JOSE_ASKED_FOR_PHONE_NUMBER, Route27_TrainerBirdKeeperJose2_AskedAlready
	message Route27_BirdKeeperJose2AfterBattleText
	waitmessage
	waitbuttonpress
	setflag FLAG_JOSE_ASKED_FOR_PHONE_NUMBER
	call Route27_TrainerBirdKeeperJose2_AskNumber1_Call
	goto Route27_TrainerBirdKeeperJose2_AskForNumber

Route27_TrainerBirdKeeperJose2_WantsBattle::
	call Route27_TrainerBirdKeeperJose2_Rematch_Call
	@ TODO: readmem wJoseFightCount
	compare VAR_RESULT, 2
	goto_if_eq Route27_TrainerBirdKeeperJose2_Fight2
	compare VAR_RESULT, 1
	goto_if_eq Route27_TrainerBirdKeeperJose2_Fight1
	compare VAR_RESULT, 0
	goto_if_eq Route27_TrainerBirdKeeperJose2_LoadFight0
	goto Route27_TrainerBirdKeeperJose2_Fight2

Route27_TrainerBirdKeeperJose2_HasStarPiece::
	call Route27_TrainerBirdKeeperJose2_Gift_Call
	giveitem ITEM_STAR_PIECE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route27_TrainerBirdKeeperJose2_NoRoom
	clearflag FLAG_ENGINE_JOSE_HAS_STAR_PIECE
	goto Route27_TrainerBirdKeeperJose2_NumberAccepted

Route27_TrainerBirdKeeperJose2_NumberAccepted::
	goto Crystal_Std_NumberAcceptedMScript

Route27_TrainerBirdKeeperJose2_AskedAlready::
	call Route27_TrainerBirdKeeperJose2_AskNumber2_Call
	goto Route27_TrainerBirdKeeperJose2_AskForNumber

Route27_BirdKeeperJose2AfterBattleText:
	.string "BIRD KEEPERS like\n"
	.string "me mimic bird\p"
	.string "whistles to com-\n"
	.string "mand POKéMON.$"

Route27_TrainerBirdKeeperJose2_AskNumber1_Call::
	goto Crystal_Std_AskNumber1MScript_Call

Route27_TrainerName_JOSE2:
	.string "JOSE$"

Route27_TrainerBirdKeeperJose2_AskForNumber::
	@ TODO: askforphonenumber PHONE_BIRDKEEPER_JOSE
	compare VAR_RESULT, 1
	goto_if_eq Route27_TrainerBirdKeeperJose2_PhoneFull
	compare VAR_RESULT, 2
	goto_if_eq Route27_TrainerBirdKeeperJose2_NumberDeclined
	bufferstring 0, Route27_TrainerName_JOSE2
	call Route27_TrainerBirdKeeperJose2_RegisteredNumber_Call
	goto Route27_TrainerBirdKeeperJose2_NumberAccepted

Route27_TrainerBirdKeeperJose2_Rematch_Call::
	goto Crystal_Std_RematchMScript_Call

Route27_TrainerBirdKeeperJose2_Fight2::
	goto_if_set FLAG_RESTORED_POWER_TO_KANTO, Route27_TrainerBirdKeeperJose2_LoadFight2
	goto Route27_TrainerBirdKeeperJose2_Fight1

Route27_TrainerBirdKeeperJose2_Fight1::
	goto_if_set FLAG_BEAT_ELITE_FOUR, Route27_TrainerBirdKeeperJose2_LoadFight1
	goto Route27_TrainerBirdKeeperJose2_LoadFight0

Route27_TrainerBirdKeeperJose2_LoadFight0::
	trainerbattle_no_intro TRAINER_BIRD_KEEPER_JOSE_2, Crystal_Text_Empty
	@ TODO: loadmem wJoseFightCount, 1
	clearflag FLAG_ENGINE_JOSE_READY_FOR_REMATCH
	releaseall
	end

Route27_TrainerBirdKeeperJose2_Gift_Call::
	goto Crystal_Std_GiftMScript_Call

Route27_TrainerBirdKeeperJose2_NoRoom::
	goto Route27_TrainerBirdKeeperJose2_PackFull

Route27_TrainerBirdKeeperJose2_AskNumber2_Call::
	goto Crystal_Std_AskNumber2MScript_Call

Route27_TrainerBirdKeeperJose2_PhoneFull::
	goto Crystal_Std_PhoneFullMScript

Route27_TrainerBirdKeeperJose2_NumberDeclined::
	goto Crystal_Std_NumberDeclinedMScript

Route27_TrainerBirdKeeperJose2_RegisteredNumber_Call::
	goto Crystal_Std_RegisteredNumberMScript_Call

Route27_TrainerBirdKeeperJose2_LoadFight2::
	trainerbattle_no_intro TRAINER_BIRD_KEEPER_JOSE_3, Crystal_Text_Empty
	clearflag FLAG_ENGINE_JOSE_READY_FOR_REMATCH
	releaseall
	end

Route27_TrainerBirdKeeperJose2_LoadFight1::
	trainerbattle_no_intro TRAINER_BIRD_KEEPER_JOSE_1, Crystal_Text_Empty
	@ TODO: loadmem wJoseFightCount, 2
	clearflag FLAG_ENGINE_JOSE_READY_FOR_REMATCH
	releaseall
	end

Route27_TrainerBirdKeeperJose2_PackFull::
	goto Crystal_Std_PackFullMScript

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

Route27FisherHeyText:
	.string "Hey!$"

Route27FisherText:
	.string "Do you know what\n"
	.string "you just did?\p"
	.string "You've taken your\n"
	.string "first step into\l"
	.string "KANTO.\p"
	.string "Check your POKé-\n"
	.string "GEAR MAP and see.$"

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

Route27FisherScript_Text_0:
	.string "Do you know what\n"
	.string "you just did?\p"
	.string "You've taken your\n"
	.string "first step into\l"
	.string "KANTO.\p"
	.string "Check your POKé-\n"
	.string "GEAR MAP and see.$"

TohjoFallsSign_Text_0:
	.string "TOHJO FALLS\p"
	.string "THE LINK BETWEEN\n"
	.string "KANTO AND JOHTO$"
