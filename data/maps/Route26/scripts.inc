Route26_MapScripts::
	.byte 0


Route26MaxElixer::
	finditem ITEM_MAX_ELIXIR
	return


Route26Sign::
	msgbox Route26Sign_Text_0, MSGBOX_SIGN
	return


Route26_TrainerCooltrainermJake::
	trainerbattle_single TRAINER_COOLTRAINER_M_JAKE, Route26_CooltrainermJakeSeenText, Route26_CooltrainermJakeBeatenText
	goto Route26_TrainerCooltrainermJake_Script

Route26_CooltrainermJakeSeenText:
	.string "I'm making my\n"
	.string "final preparations\p"
	.string "for the POKéMON\n"
	.string "LEAGUE.$"

Route26_CooltrainermJakeBeatenText:
	.string "I blew it!$"

Route26_TrainerCooltrainermJake_Script::
	message Route26_CooltrainermJakeAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route26_CooltrainermJakeAfterBattleText:
	.string "It's going to be\n"
	.string "tough to win at\l"
	.string "the LEAGUE.\p"
	.string "I need to do some\n"
	.string "more training.\p"
	.string "I hear that the\n"
	.string "LEAGUE's ELITE\p"
	.string "FOUR are tougher\n"
	.string "than GYM LEADERS.$"

Route26_TrainerCooltrainermGaven3::
	trainerbattle_single TRAINER_COOLTRAINER_M_GAVEN_3, Route26_CooltrainermGaven3SeenText, Route26_CooltrainermGaven3BeatenText
	goto Route26_TrainerCooltrainermGaven3_Script

Route26_CooltrainermGaven3SeenText:
	.string "By experiencing\n"
	.string "tough battles, you\l"
	.string "gain power.$"

Route26_CooltrainermGaven3BeatenText:
	.string "Gaah! Life is even\n"
	.string "tougher!$"

Route26_TrainerCooltrainermGaven3_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_COOLTRAINERM_GAVEN
	goto_if_set FLAG_ENGINE_GAVEN_READY_FOR_REMATCH, Route26_TrainerCooltrainermGaven3_WantsBattle
	@ TODO: checkcellnum PHONE_COOLTRAINERM_GAVEN
	goto_if_set FLAG_ENGINE_GAVEN_READY_FOR_REMATCH, Route26_TrainerCooltrainermGaven3_NumberAccepted
	goto_if_set FLAG_GAVEN_ASKED_FOR_PHONE_NUMBER, Route26_TrainerCooltrainermGaven3_AskedAlready
	message Route26_CooltrainermGavenAfterText
	waitmessage
	waitbuttonpress
	setflag FLAG_GAVEN_ASKED_FOR_PHONE_NUMBER
	call Route26_TrainerCooltrainermGaven3_AskNumber1_Call
	goto Route26_TrainerCooltrainermGaven3_AskForNumber

Route26_TrainerCooltrainermGaven3_WantsBattle::
	call Route26_TrainerCooltrainermGaven3_Rematch_Call
	@ TODO: readmem wGavenFightCount
	compare VAR_RESULT, 2
	goto_if_eq Route26_TrainerCooltrainermGaven3_Fight2
	compare VAR_RESULT, 1
	goto_if_eq Route26_TrainerCooltrainermGaven3_Fight1
	compare VAR_RESULT, 0
	goto_if_eq Route26_TrainerCooltrainermGaven3_LoadFight0
	goto Route26_TrainerCooltrainermGaven3_Fight2

Route26_TrainerCooltrainermGaven3_NumberAccepted::
	goto Crystal_Std_NumberAcceptedMScript

Route26_TrainerCooltrainermGaven3_AskedAlready::
	call Route26_TrainerCooltrainermGaven3_AskNumber2_Call
	goto Route26_TrainerCooltrainermGaven3_AskForNumber

Route26_CooltrainermGavenAfterText:
	.string "To get to POKéMON\n"
	.string "LEAGUE, you have\p"
	.string "to get through\n"
	.string "VICTORY ROAD.\p"
	.string "But VICTORY ROAD\n"
	.string "is tough.\p"
	.string "Practically nobody\n"
	.string "goes there!$"

Route26_TrainerCooltrainermGaven3_AskNumber1_Call::
	goto Crystal_Std_AskNumber1MScript_Call

Route26_TrainerName_GAVEN3:
	.string "GAVEN$"

Route26_TrainerCooltrainermGaven3_AskForNumber::
	@ TODO: askforphonenumber PHONE_COOLTRAINERM_GAVEN
	compare VAR_RESULT, 1
	goto_if_eq Route26_TrainerCooltrainermGaven3_PhoneFull
	compare VAR_RESULT, 2
	goto_if_eq Route26_TrainerCooltrainermGaven3_NumberDeclined
	bufferstring 0, Route26_TrainerName_GAVEN3
	call Route26_TrainerCooltrainermGaven3_RegisteredNumber_Call
	goto Route26_TrainerCooltrainermGaven3_NumberAccepted

Route26_TrainerCooltrainermGaven3_Rematch_Call::
	goto Crystal_Std_RematchMScript_Call

Route26_TrainerCooltrainermGaven3_Fight2::
	goto_if_set FLAG_RESTORED_POWER_TO_KANTO, Route26_TrainerCooltrainermGaven3_LoadFight2
	goto Route26_TrainerCooltrainermGaven3_Fight1

Route26_TrainerCooltrainermGaven3_Fight1::
	goto_if_set FLAG_BEAT_ELITE_FOUR, Route26_TrainerCooltrainermGaven3_LoadFight1
	goto Route26_TrainerCooltrainermGaven3_LoadFight0

Route26_TrainerCooltrainermGaven3_LoadFight0::
	trainerbattle_no_intro TRAINER_COOLTRAINER_M_GAVEN_3, Crystal_Text_Empty
	@ TODO: loadmem wGavenFightCount, 1
	clearflag FLAG_ENGINE_GAVEN_READY_FOR_REMATCH
	releaseall
	end

Route26_TrainerCooltrainermGaven3_AskNumber2_Call::
	goto Crystal_Std_AskNumber2MScript_Call

Route26_TrainerCooltrainermGaven3_PhoneFull::
	goto Crystal_Std_PhoneFullMScript

Route26_TrainerCooltrainermGaven3_NumberDeclined::
	goto Crystal_Std_NumberDeclinedMScript

Route26_TrainerCooltrainermGaven3_RegisteredNumber_Call::
	goto Crystal_Std_RegisteredNumberMScript_Call

Route26_TrainerCooltrainermGaven3_LoadFight2::
	trainerbattle_no_intro TRAINER_COOLTRAINER_M_GAVEN_2, Crystal_Text_Empty
	clearflag FLAG_ENGINE_GAVEN_READY_FOR_REMATCH
	releaseall
	end

Route26_TrainerCooltrainermGaven3_LoadFight1::
	trainerbattle_no_intro TRAINER_COOLTRAINER_M_GAVEN_1, Crystal_Text_Empty
	@ TODO: loadmem wGavenFightCount, 2
	clearflag FLAG_ENGINE_GAVEN_READY_FOR_REMATCH
	releaseall
	end

Route26_TrainerCooltrainerfJoyce::
	trainerbattle_single TRAINER_COOLTRAINER_F_JOYCE, Route26_CooltrainerfJoyceSeenText, Route26_CooltrainerfJoyceBeatenText
	goto Route26_TrainerCooltrainerfJoyce_Script

Route26_CooltrainerfJoyceSeenText:
	.string "Since you've come\n"
	.string "this far, you must\l"
	.string "be good.\p"
	.string "I'm going to give\n"
	.string "this battle every-\l"
	.string "thing I've got!$"

Route26_CooltrainerfJoyceBeatenText:
	.string "No! I don't\n"
	.string "believe this!$"

Route26_TrainerCooltrainerfJoyce_Script::
	message Route26_CooltrainerfJoyceAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route26_CooltrainerfJoyceAfterBattleText:
	.string "I've defeated\n"
	.string "eight GYM LEADERS,\p"
	.string "so I was feeling\n"
	.string "confident.\p"
	.string "I'll have to try\n"
	.string "harder next time.$"

Route26_TrainerCooltrainerfBeth1::
	trainerbattle_single TRAINER_COOLTRAINER_F_BETH_1, Route26_CooltrainerfBeth1SeenText, Route26_CooltrainerfBeth1BeatenText
	goto Route26_TrainerCooltrainerfBeth1_Script

Route26_CooltrainerfBeth1SeenText:
	.string "I lost to a train-\n"
	.string "er named {RIVAL}.\p"
	.string "He was really\n"
	.string "strong, but…\p"
	.string "It was as if he\n"
	.string "absolutely had to\l"
	.string "win at any cost.\p"
	.string "I felt sorry for\n"
	.string "his POKéMON.$"

Route26_CooltrainerfBeth1BeatenText:
	.string "POKéMON aren't\n"
	.string "tools of war.$"

Route26_TrainerCooltrainerfBeth1_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_COOLTRAINERF_BETH
	goto_if_set FLAG_ENGINE_BETH_READY_FOR_REMATCH, Route26_TrainerCooltrainerfBeth1_WantsBattle
	@ TODO: checkcellnum PHONE_COOLTRAINERF_BETH
	goto_if_set FLAG_ENGINE_BETH_READY_FOR_REMATCH, Route26_TrainerCooltrainerfBeth1_NumberAccepted
	goto_if_set FLAG_BETH_ASKED_FOR_PHONE_NUMBER, Route26_TrainerCooltrainerfBeth1_AskedAlready
	message Route26_CooltrainerfBethAfterText
	waitmessage
	waitbuttonpress
	setflag FLAG_BETH_ASKED_FOR_PHONE_NUMBER
	call Route26_TrainerCooltrainerfBeth1_AskNumber1_Call
	goto Route26_TrainerCooltrainerfBeth1_AskForNumber

Route26_TrainerCooltrainerfBeth1_WantsBattle::
	call Route26_TrainerCooltrainerfBeth1_Rematch_Call
	@ TODO: readmem wBethFightCount
	compare VAR_RESULT, 2
	goto_if_eq Route26_TrainerCooltrainerfBeth1_Fight2
	compare VAR_RESULT, 1
	goto_if_eq Route26_TrainerCooltrainerfBeth1_Fight1
	compare VAR_RESULT, 0
	goto_if_eq Route26_TrainerCooltrainerfBeth1_LoadFight0
	goto Route26_TrainerCooltrainerfBeth1_Fight2

Route26_TrainerCooltrainerfBeth1_NumberAccepted::
	goto Crystal_Std_NumberAcceptedFScript

Route26_TrainerCooltrainerfBeth1_AskedAlready::
	call Route26_TrainerCooltrainerfBeth1_AskNumber2_Call
	goto Route26_TrainerCooltrainerfBeth1_AskForNumber

Route26_CooltrainerfBethAfterText:
	.string "POKéMON are in-\n"
	.string "valuable, lifelong\l"
	.string "partners.$"

Route26_TrainerCooltrainerfBeth1_AskNumber1_Call::
	goto Crystal_Std_AskNumber1FScript_Call

Route26_TrainerName_BETH1:
	.string "BETH$"

Route26_TrainerCooltrainerfBeth1_AskForNumber::
	@ TODO: askforphonenumber PHONE_COOLTRAINERF_BETH
	compare VAR_RESULT, 1
	goto_if_eq Route26_TrainerCooltrainerfBeth1_PhoneFull
	compare VAR_RESULT, 2
	goto_if_eq Route26_TrainerCooltrainerfBeth1_NumberDeclined
	bufferstring 0, Route26_TrainerName_BETH1
	call Route26_TrainerCooltrainerfBeth1_RegisteredNumber_Call
	goto Route26_TrainerCooltrainerfBeth1_NumberAccepted

Route26_TrainerCooltrainerfBeth1_Rematch_Call::
	goto Crystal_Std_RematchFScript_Call

Route26_TrainerCooltrainerfBeth1_Fight2::
	goto_if_set FLAG_RESTORED_POWER_TO_KANTO, Route26_TrainerCooltrainerfBeth1_LoadFight2
	goto Route26_TrainerCooltrainerfBeth1_Fight1

Route26_TrainerCooltrainerfBeth1_Fight1::
	goto_if_set FLAG_BEAT_ELITE_FOUR, Route26_TrainerCooltrainerfBeth1_LoadFight1
	goto Route26_TrainerCooltrainerfBeth1_LoadFight0

Route26_TrainerCooltrainerfBeth1_LoadFight0::
	trainerbattle_no_intro TRAINER_COOLTRAINER_F_BETH_1, Crystal_Text_Empty
	@ TODO: loadmem wBethFightCount, 1
	clearflag FLAG_ENGINE_BETH_READY_FOR_REMATCH
	releaseall
	end

Route26_TrainerCooltrainerfBeth1_AskNumber2_Call::
	goto Crystal_Std_AskNumber2FScript_Call

Route26_TrainerCooltrainerfBeth1_PhoneFull::
	goto Crystal_Std_PhoneFullFScript

Route26_TrainerCooltrainerfBeth1_NumberDeclined::
	goto Crystal_Std_NumberDeclinedFScript

Route26_TrainerCooltrainerfBeth1_RegisteredNumber_Call::
	goto Crystal_Std_RegisteredNumberFScript_Call

Route26_TrainerCooltrainerfBeth1_LoadFight2::
	trainerbattle_no_intro TRAINER_COOLTRAINER_F_BETH_3, Crystal_Text_Empty
	clearflag FLAG_ENGINE_BETH_READY_FOR_REMATCH
	releaseall
	end

Route26_TrainerCooltrainerfBeth1_LoadFight1::
	trainerbattle_no_intro TRAINER_COOLTRAINER_F_BETH_2, Crystal_Text_Empty
	@ TODO: loadmem wBethFightCount, 2
	clearflag FLAG_ENGINE_BETH_READY_FOR_REMATCH
	releaseall
	end

Route26_TrainerPsychicRichard::
	trainerbattle_single TRAINER_PSYCHIC_RICHARD, Route26_PsychicRichardSeenText, Route26_PsychicRichardBeatenText
	goto Route26_TrainerPsychicRichard_Script

Route26_PsychicRichardSeenText:
	.string "Wow, look at all\n"
	.string "those BADGES!\l"
	.string "I'm impressed.\p"
	.string "But you're not\n"
	.string "satisfied by just\p"
	.string "collecting them,\n"
	.string "right?$"

Route26_PsychicRichardBeatenText:
	.string "Good battle!$"

Route26_TrainerPsychicRichard_Script::
	message Route26_PsychicRichardAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route26_PsychicRichardAfterBattleText:
	.string "People and POKéMON\n"
	.string "grow from their\l"
	.string "experiences.\p"
	.string "Don't get lazy and\n"
	.string "complacent.$"

Route26_TrainerFisherScott::
	trainerbattle_single TRAINER_FISHER_SCOTT, Route26_FisherScottSeenText, Route26_FisherScottBeatenText
	goto Route26_TrainerFisherScott_Script

Route26_FisherScottSeenText:
	.string "I'm feeling great\n"
	.string "today!\p"
	.string "I feel like I\n"
	.string "could boot even\l"
	.string "the LEAGUE CHAMP!$"

Route26_FisherScottBeatenText:
	.string "No! Not in this\n"
	.string "battle!$"

Route26_TrainerFisherScott_Script::
	message Route26_FisherScottAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route26_FisherScottAfterBattleText:
	.string "Just like in fish-\n"
	.string "ing, it's all over\p"
	.string "in POKéMON if you\n"
	.string "give up.$"

Route26Sign_Text_0:
	.string "ROUTE 26\p"
	.string "POKéMON LEAGUE\n"
	.string "RECEPTION GATE$"
