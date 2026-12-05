Route44_MapScripts::
	.byte 0


Route44MaxRevive::
	finditem ITEM_MAX_REVIVE
	return


Route44UltraBall::
	finditem ITEM_ULTRA_BALL
	return


Route44MaxRepel::
	finditem ITEM_MAX_REPEL
	return


Route44Sign1::
	msgbox Route44Sign1_Text_0, MSGBOX_SIGN
	return


Route44Sign2::
	msgbox Route44Sign2_Text_0, MSGBOX_SIGN
	return


Route44_TrainerFisherWilton1::
	trainerbattle_single TRAINER_FISHER_WILTON_1, Route44_FisherWilton1SeenText, Route44_FisherWilton1BeatenText
	goto Route44_TrainerFisherWilton1_Script

Route44_FisherWilton1SeenText:
	.string "Aack! You made me\n"
	.string "lose a POLIWAG!\p"
	.string "What are you going\n"
	.string "to do about it?$"

Route44_FisherWilton1BeatenText:
	.string "Just forget about\n"
	.string "it.$"

Route44_TrainerFisherWilton1_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_FISHER_WILTON
	goto_if_set FLAG_ENGINE_WILTON_READY_FOR_REMATCH, Route44_TrainerFisherWilton1_WantsBattle
	goto_if_set FLAG_ENGINE_WILTON_HAS_ITEM, Route44_TrainerFisherWilton1_HasItem
	@ TODO: checkcellnum PHONE_FISHER_WILTON
	goto_if_set FLAG_ENGINE_WILTON_HAS_ITEM, Route44NumberAcceptedM
	goto_if_set FLAG_WILTON_ASKED_FOR_PHONE_NUMBER, Route44_TrainerFisherWilton1_AskedAlready
	message Route44_FisherWiltonHugePoliwagText
	waitmessage
	waitbuttonpress
	setflag FLAG_WILTON_ASKED_FOR_PHONE_NUMBER
	call Route44AskNumber1M_Call
	goto Route44_TrainerFisherWilton1_AskForNumber

Route44_TrainerFisherWilton1_WantsBattle::
	call Route44RematchM_Call
	@ TODO: readmem wWiltonFightCount
	compare VAR_RESULT, 2
	goto_if_eq Route44_TrainerFisherWilton1_Fight2
	compare VAR_RESULT, 1
	goto_if_eq Route44_TrainerFisherWilton1_Fight1
	compare VAR_RESULT, 0
	goto_if_eq Route44_TrainerFisherWilton1_LoadFight0
	goto Route44_TrainerFisherWilton1_Fight2

Route44_TrainerFisherWilton1_HasItem::
	call Route44GiftM_Call
	goto_if_set FLAG_WILTON_HAS_ULTRA_BALL, Route44_TrainerFisherWilton1_UltraBall
	goto_if_set FLAG_WILTON_HAS_GREAT_BALL, Route44_TrainerFisherWilton1_GreatBall
	goto_if_set FLAG_WILTON_HAS_POKE_BALL, Route44_TrainerFisherWilton1_PokeBall
	goto Route44_TrainerFisherWilton1_UltraBall

Route44NumberAcceptedM::
	goto Crystal_Std_NumberAcceptedMScript

Route44_TrainerFisherWilton1_AskedAlready::
	call Route44AskNumber2M_Call
	goto Route44_TrainerFisherWilton1_AskForNumber

Route44_FisherWiltonHugePoliwagText:
	.string "That POLIWAG that\n"
	.string "got away…\l"
	.string "It was huge.\p"
	.string "I swear it must've\n"
	.string "been 16 feet long!$"

Route44AskNumber1M_Call::
	goto Crystal_Std_AskNumber1MScript_Call

Route44_TrainerName_WILTON1:
	.string "WILTON$"

Route44_TrainerFisherWilton1_AskForNumber::
	@ TODO: askforphonenumber PHONE_FISHER_WILTON
	compare VAR_RESULT, 1
	goto_if_eq Route44PhoneFullM
	compare VAR_RESULT, 2
	goto_if_eq Route44NumberDeclinedM
	bufferstring 0, Route44_TrainerName_WILTON1
	call Route44RegisteredNumberM_Call
	goto Route44NumberAcceptedM

Route44RematchM_Call::
	goto Crystal_Std_RematchMScript_Call

Route44_TrainerFisherWilton1_Fight2::
	goto_if_set FLAG_RESTORED_POWER_TO_KANTO, Route44_TrainerFisherWilton1_LoadFight2
	goto Route44_TrainerFisherWilton1_Fight1

Route44_TrainerFisherWilton1_Fight1::
	goto_if_set FLAG_BEAT_ELITE_FOUR, Route44_TrainerFisherWilton1_LoadFight1
	goto Route44_TrainerFisherWilton1_LoadFight0

Route44_TrainerFisherWilton1_LoadFight0::
	trainerbattle_no_intro TRAINER_FISHER_WILTON_1, Crystal_Text_Empty
	@ TODO: loadmem wWiltonFightCount, 1
	clearflag FLAG_ENGINE_WILTON_READY_FOR_REMATCH
	releaseall
	end

Route44GiftM_Call::
	goto Crystal_Std_GiftMScript_Call

Route44_TrainerFisherWilton1_UltraBall::
	giveitem ITEM_ULTRA_BALL, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route44_TrainerFisherWilton1_Route44PackFullM
	goto Route44_TrainerFisherWilton1_ItemReceived

Route44_TrainerFisherWilton1_GreatBall::
	giveitem ITEM_GREAT_BALL, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route44_TrainerFisherWilton1_Route44PackFullM
	goto Route44_TrainerFisherWilton1_ItemReceived

Route44_TrainerFisherWilton1_PokeBall::
	giveitem ITEM_POKE_BALL, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route44_TrainerFisherWilton1_Route44PackFullM
	goto Route44_TrainerFisherWilton1_ItemReceived

Route44AskNumber2M_Call::
	goto Crystal_Std_AskNumber2MScript_Call

Route44PhoneFullM::
	goto Crystal_Std_PhoneFullMScript

Route44NumberDeclinedM::
	goto Crystal_Std_NumberDeclinedMScript

Route44RegisteredNumberM_Call::
	goto Crystal_Std_RegisteredNumberMScript_Call

Route44_TrainerFisherWilton1_LoadFight2::
	trainerbattle_no_intro TRAINER_FISHER_WILTON_3, Crystal_Text_Empty
	clearflag FLAG_ENGINE_WILTON_READY_FOR_REMATCH
	releaseall
	end

Route44_TrainerFisherWilton1_LoadFight1::
	trainerbattle_no_intro TRAINER_FISHER_WILTON_2, Crystal_Text_Empty
	@ TODO: loadmem wWiltonFightCount, 2
	clearflag FLAG_ENGINE_WILTON_READY_FOR_REMATCH
	releaseall
	end

Route44_TrainerFisherWilton1_Route44PackFullM::
	goto Route44PackFullM

Route44_TrainerFisherWilton1_ItemReceived::
	clearflag FLAG_ENGINE_WILTON_HAS_ITEM
	goto Route44NumberAcceptedM

Route44PackFullM::
	goto Crystal_Std_PackFullMScript

Route44_TrainerFisherEdgar::
	trainerbattle_single TRAINER_FISHER_EDGAR, Route44_FisherEdgarSeenText, Route44_FisherEdgarBeatenText
	goto Route44_TrainerFisherEdgar_Script

Route44_FisherEdgarSeenText:
	.string "I fish until I\n"
	.string "can't anymore.\p"
	.string "I also battle\n"
	.string "until I drop.\p"
	.string "That's my\n"
	.string "relationship\l"
	.string "with my POKéMON.$"

Route44_FisherEdgarBeatenText:
	.string "Hmmmm… \n"
	.string "This isn't right.$"

Route44_TrainerFisherEdgar_Script::
	message Route44_FisherEdgarAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route44_FisherEdgarAfterBattleText:
	.string "That's 100 wins\n"
	.string "to 101 losses.\p"
	.string "I won't battle\n"
	.string "again for a while.$"

Route44_TrainerPsychicPhil::
	trainerbattle_single TRAINER_PSYCHIC_PHIL, Route44_PsychicPhilSeenText, Route44_PsychicPhilBeatenText
	goto Route44_TrainerPsychicPhil_Script

Route44_PsychicPhilSeenText:
	.string "I'm gonna win,\n"
	.string "for sure!$"

Route44_PsychicPhilBeatenText:
	.string "Arrgh… That's a\n"
	.string "shocking loss…$"

Route44_TrainerPsychicPhil_Script::
	message Route44_PsychicPhilAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route44_PsychicPhilAfterBattleText:
	.string "It's important to\n"
	.string "have conviction\l"
	.string "on your side.$"

Route44_TrainerPokemaniacZach::
	trainerbattle_single TRAINER_POKEMANIAC_ZACH, Route44_PokemaniacZachSeenText, Route44_PokemaniacZachBeatenText
	goto Route44_TrainerPokemaniacZach_Script

Route44_PokemaniacZachSeenText:
	.string "I'll do anything\n"
	.string "to get my hands on\l"
	.string "rare POKéMON!$"

Route44_PokemaniacZachBeatenText:
	.string "Oooh, your POKéMON\n"
	.string "are so appealing.$"

Route44_TrainerPokemaniacZach_Script::
	message Route44_PokemaniacZachAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route44_PokemaniacZachAfterBattleText:
	.string "If a POKéMON has\n"
	.string "different colors\p"
	.string "from usual, it's\n"
	.string "more valuable.\p"
	.string "What? You mean\n"
	.string "that's not true?$"

Route44_TrainerBirdKeeperVance1::
	trainerbattle_single TRAINER_BIRD_KEEPER_VANCE_1, Route44_BirdKeeperVance1SeenText, Route44_BirdKeeperVance1BeatenText
	goto Route44_TrainerBirdKeeperVance1_Script

Route44_BirdKeeperVance1SeenText:
	.string "Do you know about\n"
	.string "the legendary bird\l"
	.string "POKéMON?$"

Route44_BirdKeeperVance1BeatenText:
	.string "Whew! You're hot\n"
	.string "stuff.$"

Route44_TrainerBirdKeeperVance1_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_BIRDKEEPER_VANCE
	goto_if_set FLAG_ENGINE_VANCE_READY_FOR_REMATCH, Route44_TrainerBirdKeeperVance1_WantsBattle
	@ TODO: checkcellnum PHONE_BIRDKEEPER_VANCE
	goto_if_set FLAG_ENGINE_VANCE_READY_FOR_REMATCH, Route44NumberAcceptedM
	goto_if_set FLAG_VANCE_ASKED_FOR_PHONE_NUMBER, Route44_TrainerBirdKeeperVance1_AskedAlready
	message Route44_BirdKeeperVanceLegendaryBirdsText
	waitmessage
	waitbuttonpress
	setflag FLAG_VANCE_ASKED_FOR_PHONE_NUMBER
	call Route44AskNumber1M_Call
	goto Route44_TrainerBirdKeeperVance1_AskForNumber

Route44_TrainerBirdKeeperVance1_WantsBattle::
	call Route44RematchM_Call
	@ TODO: readmem wVanceFightCount
	compare VAR_RESULT, 2
	goto_if_eq Route44_TrainerBirdKeeperVance1_Fight2
	compare VAR_RESULT, 1
	goto_if_eq Route44_TrainerBirdKeeperVance1_Fight1
	compare VAR_RESULT, 0
	goto_if_eq Route44_TrainerBirdKeeperVance1_LoadFight0
	goto Route44_TrainerBirdKeeperVance1_Fight2

Route44_TrainerBirdKeeperVance1_AskedAlready::
	call Route44AskNumber2M_Call
	goto Route44_TrainerBirdKeeperVance1_AskForNumber

Route44_BirdKeeperVanceLegendaryBirdsText:
	.string "ARTICUNO, ZAPDOS\n"
	.string "and MOLTRES are\p"
	.string "the three legend-\n"
	.string "ary bird POKéMON.\p"
	.string "I heard there are\n"
	.string "other legendary\l"
	.string "birds, though.$"

Route44_TrainerName_VANCE1:
	.string "VANCE$"

Route44_TrainerBirdKeeperVance1_AskForNumber::
	@ TODO: askforphonenumber PHONE_BIRDKEEPER_VANCE
	compare VAR_RESULT, 1
	goto_if_eq Route44PhoneFullM
	compare VAR_RESULT, 2
	goto_if_eq Route44NumberDeclinedM
	bufferstring 0, Route44_TrainerName_VANCE1
	call Route44RegisteredNumberM_Call
	goto Route44NumberAcceptedM

Route44_TrainerBirdKeeperVance1_Fight2::
	goto_if_set FLAG_RESTORED_POWER_TO_KANTO, Route44_TrainerBirdKeeperVance1_LoadFight2
	goto Route44_TrainerBirdKeeperVance1_Fight1

Route44_TrainerBirdKeeperVance1_Fight1::
	goto_if_set FLAG_BEAT_ELITE_FOUR, Route44_TrainerBirdKeeperVance1_LoadFight1
	goto Route44_TrainerBirdKeeperVance1_LoadFight0

Route44_TrainerBirdKeeperVance1_LoadFight0::
	trainerbattle_no_intro TRAINER_BIRD_KEEPER_VANCE_1, Crystal_Text_Empty
	@ TODO: loadmem wVanceFightCount, 1
	clearflag FLAG_ENGINE_VANCE_READY_FOR_REMATCH
	releaseall
	end

Route44_TrainerBirdKeeperVance1_LoadFight2::
	trainerbattle_no_intro TRAINER_BIRD_KEEPER_VANCE_3, Crystal_Text_Empty
	clearflag FLAG_ENGINE_VANCE_READY_FOR_REMATCH
	goto_if_set FLAG_VANCE_CARBOS, Route44_TrainerBirdKeeperVance1_Carbos
	goto_if_set FLAG_GOT_CARBOS_FROM_VANCE, Route44_TrainerBirdKeeperVance1_ReceivedCarbosBefore
	call Route44RematchGiftM_Call
	giveitem ITEM_CARBOS, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route44_VancePackFull
	setflag FLAG_GOT_CARBOS_FROM_VANCE
	goto Route44NumberAcceptedM

Route44_TrainerBirdKeeperVance1_LoadFight1::
	trainerbattle_no_intro TRAINER_BIRD_KEEPER_VANCE_2, Crystal_Text_Empty
	@ TODO: loadmem wVanceFightCount, 2
	clearflag FLAG_ENGINE_VANCE_READY_FOR_REMATCH
	releaseall
	end

Route44_TrainerBirdKeeperVance1_Carbos::
	message Route44_BirdKeeperVance2BeatenText
	waitmessage
	waitbuttonpress
	giveitem ITEM_CARBOS, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route44_VancePackFull
	clearflag FLAG_VANCE_CARBOS
	setflag FLAG_GOT_CARBOS_FROM_VANCE
	goto Route44NumberAcceptedM

Route44_TrainerBirdKeeperVance1_ReceivedCarbosBefore::
	releaseall
	end

Route44RematchGiftM_Call::
	goto Crystal_Std_RematchGiftMScript_Call

Route44_VancePackFull::
	setflag FLAG_VANCE_CARBOS
	goto Crystal_Std_PackFullMScript

Route44_BirdKeeperVance2BeatenText:
	.string "Why can't I ever\n"
	.string "beat you?\p"
	.string "Oh yeah, here you\n"
	.string "go. It's that gift\p"
	.string "I couldn't give\n"
	.string "you last time.$"

Route44_TrainerCooltrainermAllen::
	trainerbattle_single TRAINER_COOLTRAINER_M_ALLEN, Route44_CooltrainermAllenSeenText, Route44_CooltrainermAllenBeatenText
	goto Route44_TrainerCooltrainermAllen_Script

Route44_CooltrainermAllenSeenText:
	.string "I can tell you're\n"
	.string "a good trainer by\l"
	.string "looking at you.\p"
	.string "I'm good at POKé-\n"
	.string "MON, and I can see\l"
	.string "that you are too.$"

Route44_CooltrainermAllenBeatenText:
	.string "Tch! It's a total\n"
	.string "loss on my part.$"

Route44_TrainerCooltrainermAllen_Script::
	message Route44_CooltrainermAllenAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route44_CooltrainermAllenAfterBattleText:
	.string "Wow. You have a\n"
	.string "lot of BADGES.\p"
	.string "No wonder you're\n"
	.string "so tough.\p"
	.string "I wonder if\n"
	.string "ECRUTEAK GYM's\p"
	.string "MORTY is still in\n"
	.string "training?\p"
	.string "He really hammered\n"
	.string "me.$"

Route44_TrainerCooltrainerfCybil::
	trainerbattle_single TRAINER_COOLTRAINER_F_CYBIL, Route44_CooltrainerfCybilSeenText, Route44_CooltrainerfCybilBeatenText
	goto Route44_TrainerCooltrainerfCybil_Script

Route44_CooltrainerfCybilSeenText:
	.string "You look strong.\p"
	.string "Good trainers seek\n"
	.string "tough opponents\l"
	.string "instinctively.$"

Route44_CooltrainerfCybilBeatenText:
	.string "Nope! This won't\n"
	.string "do at all.$"

Route44_TrainerCooltrainerfCybil_Script::
	message Route44_CooltrainerfCybilAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route44_CooltrainerfCybilAfterBattleText:
	.string "We all get better\n"
	.string "by experiencing\l"
	.string "many battles.\p"
	.string "I battled a lot to\n"
	.string "become what I am\l"
	.string "today--an elite.$"

Route44Sign1_Text_0:
	.string "ROUTE 44\n"
	.string "ICE PATH AHEAD$"

Route44Sign2_Text_0:
	.string "ROUTE 44\p"
	.string "MAHOGANY TOWN -\n"
	.string "BLACKTHORN CITY$"
