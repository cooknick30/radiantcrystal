Route45_MapScripts::
	.byte 0


Route45Nugget::
	finditem ITEM_NUGGET
	return


Route45Revive::
	finditem ITEM_REVIVE
	return


Route45Elixer::
	finditem ITEM_ELIXIR
	return


Route45MaxPotion::
	finditem ITEM_MAX_POTION
	return


Route45Sign::
	msgbox Route45Sign_Text_0, MSGBOX_SIGN
	return


Route45_TrainerHikerErik::
	trainerbattle_single TRAINER_HIKER_ERIK, Route45_HikerErikSeenText, Route45_HikerErikBeatenText
	goto Route45_TrainerHikerErik_Script

Route45_HikerErikSeenText:
	.string "Be prepared for\n"
	.string "anything!\p"
	.string "Let me see if your\n"
	.string "POKéMON have been\l"
	.string "raised properly!$"

Route45_HikerErikBeatenText:
	.string "Oh, I lost that!$"

Route45_TrainerHikerErik_Script::
	message Route45_HikerErikAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route45_HikerErikAfterBattleText:
	.string "I'll head back to\n"
	.string "BLACKTHORN's ICE\p"
	.string "PATH and train\n"
	.string "some more.$"

Route45_TrainerHikerMichael::
	trainerbattle_single TRAINER_HIKER_MICHAEL, Route45_HikerMichaelSeenText, Route45_HikerMichaelBeatenText
	goto Route45_TrainerHikerMichael_Script

Route45_HikerMichaelSeenText:
	.string "Yo! You're spunky!\n"
	.string "But you know what?\p"
	.string "When it comes to\n"
	.string "sheer spunkiness,\l"
	.string "I'm the man!$"

Route45_HikerMichaelBeatenText:
	.string "My POKéMON weren't\n"
	.string "spunky enough!$"

Route45_TrainerHikerMichael_Script::
	message Route45_HikerMichaelAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route45_HikerMichaelAfterBattleText:
	.string "Boy, do I love\n"
	.string "HP UP! Mmmm, yum!\p"
	.string "I keep drinking my\n"
	.string "POKéMON's!\p"
	.string "I can't help it!$"

Route45_TrainerHikerParry::
	trainerbattle_single TRAINER_HIKER_PARRY_3, Route45_HikerParry3SeenText, Route45_HikerParry3BeatenText
	goto Route45_TrainerHikerParry_Script

Route45_HikerParry3SeenText:
	.string "My POKéMON are\n"
	.string "power packed!$"

Route45_HikerParry3BeatenText:
	.string "Wahahah! I'm the\n"
	.string "big loser!$"

Route45_TrainerHikerParry_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_HIKER_PARRY
	goto_if_set FLAG_ENGINE_PARRY_READY_FOR_REMATCH, Route45_TrainerHikerParry_WantsBattle
	@ TODO: checkcellnum PHONE_HIKER_PARRY
	goto_if_set FLAG_ENGINE_PARRY_READY_FOR_REMATCH, Route45NumberAcceptedM
	goto_if_set FLAG_PARRY_ASKED_FOR_PHONE_NUMBER, Route45_TrainerHikerParry_AskedAlready
	message Route45_HikerParryAfterBattleText
	waitmessage
	waitbuttonpress
	setflag FLAG_PARRY_ASKED_FOR_PHONE_NUMBER
	call Route45AskNumber1M_Call
	goto Route45_TrainerHikerParry_AskForNumber

Route45_TrainerHikerParry_WantsBattle::
	call Route45RematchM_Call
	@ TODO: readmem wParryFightCount
	compare VAR_RESULT, 2
	goto_if_eq Route45_TrainerHikerParry_Fight2
	compare VAR_RESULT, 1
	goto_if_eq Route45_TrainerHikerParry_Fight1
	compare VAR_RESULT, 0
	goto_if_eq Route45_TrainerHikerParry_LoadFight0
	goto Route45_TrainerHikerParry_Fight2

Route45NumberAcceptedM::
	goto Crystal_Std_NumberAcceptedMScript

Route45_TrainerHikerParry_AskedAlready::
	call Route45AskNumber2M_Call
	goto Route45_TrainerHikerParry_AskForNumber

Route45_HikerParryAfterBattleText:
	.string "I'm not much good\n"
	.string "at thinking, see?\p"
	.string "So, I just plow\n"
	.string "ahead with power!$"

Route45AskNumber1M_Call::
	goto Crystal_Std_AskNumber1MScript_Call

Route45_TrainerName_PARRY1:
	.string "PARRY$"

Route45_TrainerHikerParry_AskForNumber::
	@ TODO: askforphonenumber PHONE_HIKER_PARRY
	compare VAR_RESULT, 1
	goto_if_eq Route45PhoneFullM
	compare VAR_RESULT, 2
	goto_if_eq Route45NumberDeclinedM
	bufferstring 0, Route45_TrainerName_PARRY1
	call Route45RegisteredNumberM_Call
	goto Route45NumberAcceptedM

Route45RematchM_Call::
	goto Crystal_Std_RematchMScript_Call

Route45_TrainerHikerParry_Fight2::
	goto_if_set FLAG_RESTORED_POWER_TO_KANTO, Route45_TrainerHikerParry_LoadFight2
	goto Route45_TrainerHikerParry_Fight1

Route45_TrainerHikerParry_Fight1::
	goto_if_set FLAG_BEAT_ELITE_FOUR, Route45_TrainerHikerParry_LoadFight1
	goto Route45_TrainerHikerParry_LoadFight0

Route45_TrainerHikerParry_LoadFight0::
	trainerbattle_no_intro TRAINER_HIKER_PARRY_3, Crystal_Text_Empty
	@ TODO: loadmem wParryFightCount, 1
	clearflag FLAG_ENGINE_PARRY_READY_FOR_REMATCH
	releaseall
	end

Route45AskNumber2M_Call::
	goto Crystal_Std_AskNumber2MScript_Call

Route45PhoneFullM::
	goto Crystal_Std_PhoneFullMScript

Route45NumberDeclinedM::
	goto Crystal_Std_NumberDeclinedMScript

Route45RegisteredNumberM_Call::
	goto Crystal_Std_RegisteredNumberMScript_Call

Route45_TrainerHikerParry_LoadFight2::
	trainerbattle_no_intro TRAINER_HIKER_PARRY_2, Crystal_Text_Empty
	clearflag FLAG_ENGINE_PARRY_READY_FOR_REMATCH
	goto_if_set FLAG_PARRY_IRON, Route45_TrainerHikerParry_HasIron
	goto_if_set FLAG_GOT_IRON_FROM_PARRY, Route45_TrainerHikerParry_GotIron
	call Route45RematchGiftM_Call
	giveitem ITEM_IRON, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route45_HikerParryHasIron
	setflag FLAG_GOT_IRON_FROM_PARRY
	goto Route45NumberAcceptedM

Route45_TrainerHikerParry_LoadFight1::
	trainerbattle_no_intro TRAINER_HIKER_PARRY_1, Crystal_Text_Empty
	@ TODO: loadmem wParryFightCount, 2
	clearflag FLAG_ENGINE_PARRY_READY_FOR_REMATCH
	releaseall
	end

Route45_TrainerHikerParry_HasIron::
	message Route45_HikerParryGivesIronText
	waitmessage
	waitbuttonpress
	giveitem ITEM_IRON, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route45_HikerParryHasIron
	clearflag FLAG_PARRY_IRON
	setflag FLAG_GOT_IRON_FROM_PARRY
	goto Route45NumberAcceptedM

Route45_TrainerHikerParry_GotIron::
	releaseall
	end

Route45RematchGiftM_Call::
	goto Crystal_Std_RematchGiftMScript_Call

Route45_HikerParryHasIron::
	setflag FLAG_PARRY_IRON
	goto Crystal_Std_PackFullMScript

Route45_HikerParryGivesIronText:
	.string "I just can't find\n"
	.string "a way to win!\p"
	.string "Keep it up!\p"
	.string "Oh, and take this\n"
	.string "--it's the gift\p"
	.string "you couldn't take\n"
	.string "when we last met.$"

Route45_TrainerHikerTimothy::
	trainerbattle_single TRAINER_HIKER_TIMOTHY, Route45_HikerTimothySeenText, Route45_HikerTimothyBeatenText
	goto Route45_TrainerHikerTimothy_Script

Route45_HikerTimothySeenText:
	.string "Why do I climb\n"
	.string "mountains?\p"
	.string "Because they're\n"
	.string "there.\p"
	.string "Why do I train\n"
	.string "POKéMON?\p"
	.string "Because they're\n"
	.string "there!$"

Route45_HikerTimothyBeatenText:
	.string "Losses…\n"
	.string "They're there too!$"

Route45_TrainerHikerTimothy_Script::
	message Route45_HikerTimothyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route45_HikerTimothyAfterBattleText:
	.string "The best thing to\n"
	.string "ever happen to me\p"
	.string "was discovering\n"
	.string "POKéMON.$"

Route45_TrainerBlackbeltKenji::
	trainerbattle_single TRAINER_BLACKBELT_KENJI_3, Route45_BlackbeltKenji3SeenText, Route45_BlackbeltKenji3BeatenText
	goto Route45_TrainerBlackbeltKenji_Script

Route45_BlackbeltKenji3SeenText:
	.string "I was training\n"
	.string "here alone.\p"
	.string "Behold the fruits\n"
	.string "of my labor!$"

Route45_BlackbeltKenji3BeatenText:
	.string "Waaaargh!$"

Route45_TrainerBlackbeltKenji_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_BLACKBELT_KENJI
	@ TODO: checkcellnum PHONE_BLACKBELT_KENJI
	compare VAR_RESULT, FALSE
	goto_if_ne Route45_TrainerBlackbeltKenji_Registered
	goto_if_set FLAG_KENJI_ASKED_FOR_PHONE_NUMBER, Route45_TrainerBlackbeltKenji_AskedAlready
	@ TODO: special SampleKenjiBreakCountdown
	message Route45_BlackbeltKenjiAfterBattleText
	waitmessage
	waitbuttonpress
	setflag FLAG_KENJI_ASKED_FOR_PHONE_NUMBER
	call Route45AskNumber1M_Call
	goto Route45_TrainerBlackbeltKenji_AskForNumber

Route45_TrainerBlackbeltKenji_Registered::
	@ TODO: readvar VAR_KENJI_BREAK
	compare VAR_RESULT, 1
	goto_if_ne Route45NumberAcceptedM
	specialvar VAR_RESULT, Crystal_GetTimeOfDay
	compare VAR_RESULT, TIME_MORNING
	goto_if_eq Route45_TrainerBlackbeltKenji_Morning
	specialvar VAR_RESULT, Crystal_GetTimeOfDay
	compare VAR_RESULT, TIME_NIGHT
	goto_if_eq Route45_TrainerBlackbeltKenji_Night
	goto_if_unset FLAG_KENJI_ON_BREAK, Route45NumberAcceptedM
	call Route45GiftM_Call
	giveitem ITEM_PP_UP, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route45_TrainerBlackbeltKenji_NoRoom
	clearflag FLAG_KENJI_ON_BREAK
	@ TODO: special SampleKenjiBreakCountdown
	goto Route45NumberAcceptedM

Route45_TrainerBlackbeltKenji_AskedAlready::
	call Route45AskNumber2M_Call
	goto Route45_TrainerBlackbeltKenji_AskForNumber

Route45_BlackbeltKenjiAfterBattleText:
	.string "This calls for\n"
	.string "extreme measures.\p"
	.string "I must take to the\n"
	.string "hills and train in\l"
	.string "solitude.$"

Route45_TrainerName_KENJI3:
	.string "KENJI$"

Route45_TrainerBlackbeltKenji_AskForNumber::
	@ TODO: askforphonenumber PHONE_BLACKBELT_KENJI
	compare VAR_RESULT, 1
	goto_if_eq Route45PhoneFullM
	compare VAR_RESULT, 2
	goto_if_eq Route45NumberDeclinedM
	bufferstring 0, Route45_TrainerName_KENJI3
	call Route45RegisteredNumberM_Call
	goto Route45NumberAcceptedM

Route45_TrainerBlackbeltKenji_Morning::
	message Route45_BlackbeltKenjiMorningText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route45_TrainerBlackbeltKenji_Night::
	message Route45_BlackbeltKenjiNightText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route45GiftM_Call::
	goto Crystal_Std_GiftMScript_Call

Route45_TrainerBlackbeltKenji_NoRoom::
	goto Route45PackFullM

Route45_BlackbeltKenjiMorningText:
	.string "I'm going to train\n"
	.string "a bit more before\l"
	.string "I break for lunch.$"

Route45_BlackbeltKenjiNightText:
	.string "We had plenty of\n"
	.string "rest at lunch, so\p"
	.string "now we're all\n"
	.string "ready to go again!\p"
	.string "We're going to\n"
	.string "train again!$"

Route45PackFullM::
	goto Crystal_Std_PackFullMScript

Route45_TrainerCooltrainermRyan::
	trainerbattle_single TRAINER_COOLTRAINER_M_RYAN, Route45_CooltrainermRyanSeenText, Route45_CooltrainermRyanBeatenText
	goto Route45_TrainerCooltrainermRyan_Script

Route45_CooltrainermRyanSeenText:
	.string "What are your\n"
	.string "thoughts on rais-\l"
	.string "ing POKéMON?$"

Route45_CooltrainermRyanBeatenText:
	.string "You've won my\n"
	.string "respect.$"

Route45_TrainerCooltrainermRyan_Script::
	message Route45_CooltrainermRyanAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route45_CooltrainermRyanAfterBattleText:
	.string "I see you're rais-\n"
	.string "ing your POKéMON\l"
	.string "with care.\p"
	.string "The bond you build\n"
	.string "will save you in\l"
	.string "tough situations.$"

Route45_TrainerCooltrainerfKelly::
	trainerbattle_single TRAINER_COOLTRAINER_F_KELLY, Route45_CooltrainerfKellySeenText, Route45_CooltrainerfKellyBeatenText
	goto Route45_TrainerCooltrainerfKelly_Script

Route45_CooltrainerfKellySeenText:
	.string "What is your\n"
	.string "battle strategy?\p"
	.string "It is foolish to\n"
	.string "use strong moves\l"
	.string "indiscriminately.$"

Route45_CooltrainerfKellyBeatenText:
	.string "Fine. I lost.$"

Route45_TrainerCooltrainerfKelly_Script::
	message Route45_CooltrainerfKellyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route45_CooltrainerfKellyAfterBattleText:
	.string "I'm not in favor\n"
	.string "of overly power-\l"
	.string "ful moves.\p"
	.string "I want to win, but\n"
	.string "I also don't want\l"
	.string "to harm POKéMON.$"

Route45_TrainerCamperQuentin::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_CAMPER_QUENTIN, Route45_TrainerCamperQuentin_Defeated
	message Route45_CamperQuentinSeenText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_CAMPER_QUENTIN, Route45_CamperQuentinBeatenText
	setflag FLAG_BEAT_CAMPER_QUENTIN
	closemessage
	releaseall
	end

Route45_TrainerCamperQuentin_Defeated::
	message Route45_CamperQuentinAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route45_CamperQuentinSeenText:
	.string "I'm really, really\n"
	.string "tough!$"

Route45_CamperQuentinBeatenText:
	.string "I was tough at the\n"
	.string "BATTLE TOWER…$"

Route45_CamperQuentinAfterBattleText:
	.string "Have you been to\n"
	.string "the BATTLE TOWER?\p"
	.string "I never, ever lose\n"
	.string "there, but…$"

Route45Sign_Text_0:
	.string "ROUTE 45\n"
	.string "MOUNTAIN RD. AHEAD$"
