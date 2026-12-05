Route33_MapScripts::
	.byte 0


Route33LassScript::
	msgbox Route33LassScript_Text_0, MSGBOX_NPC
	return


Route33Sign::
	msgbox Route33Sign_Text_0, MSGBOX_SIGN
	return


Route33_TrainerHikerAnthony::
	trainerbattle_single TRAINER_ANTHONY_1, Route33_HikerAnthony2SeenText, Route33_HikerAnthony2BeatenText
	goto Route33_TrainerHikerAnthony_Script

Route33_HikerAnthony2SeenText:
	.string "I came through the\n"
	.string "tunnel, but I\p"
	.string "still have plenty\n"
	.string "of energy left.$"

Route33_HikerAnthony2BeatenText:
	.string "Whoa! You've got\n"
	.string "more zip than me!$"

Route33_TrainerHikerAnthony_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_HIKER_ANTHONY
	goto_if_set FLAG_ENGINE_ANTHONY_READY_FOR_REMATCH, Route33_TrainerHikerAnthony_Rematch
	goto_if_set FLAG_ENGINE_DUNSPARCE_SWARM, Route33_TrainerHikerAnthony_Swarm
	@ TODO: checkcellnum PHONE_HIKER_ANTHONY
	goto_if_set FLAG_ENGINE_DUNSPARCE_SWARM, Route33_TrainerHikerAnthony_NumberAccepted
	goto_if_set FLAG_ANTHONY_ASKED_FOR_PHONE_NUMBER, Route33_TrainerHikerAnthony_AskAgain
	message Route33_HikerAnthony2AfterText
	waitmessage
	waitbuttonpress
	setflag FLAG_ANTHONY_ASKED_FOR_PHONE_NUMBER
	call Route33_TrainerHikerAnthony_AskNumber1_Call
	goto Route33_TrainerHikerAnthony_AskForPhoneNumber

Route33_TrainerHikerAnthony_Rematch::
	call Route33_TrainerHikerAnthony_RematchStd_Call
	@ TODO: readmem wAnthonyFightCount
	compare VAR_RESULT, 4
	goto_if_eq Route33_TrainerHikerAnthony_Fight4
	compare VAR_RESULT, 3
	goto_if_eq Route33_TrainerHikerAnthony_Fight3
	compare VAR_RESULT, 2
	goto_if_eq Route33_TrainerHikerAnthony_Fight2
	compare VAR_RESULT, 1
	goto_if_eq Route33_TrainerHikerAnthony_Fight1
	compare VAR_RESULT, 0
	goto_if_eq Route33_TrainerHikerAnthony_LoadFight0
	goto Route33_TrainerHikerAnthony_Fight4

Route33_TrainerHikerAnthony_Swarm::
	message Route33_HikerAnthonyDunsparceText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route33_TrainerHikerAnthony_NumberAccepted::
	goto Crystal_Std_NumberAcceptedMScript

Route33_TrainerHikerAnthony_AskAgain::
	call Route33_TrainerHikerAnthony_AskNumber2_Call
	goto Route33_TrainerHikerAnthony_AskForPhoneNumber

Route33_HikerAnthony2AfterText:
	.string "We HIKERS are at\n"
	.string "our best in the\l"
	.string "mountains.$"

Route33_TrainerHikerAnthony_AskNumber1_Call::
	goto Crystal_Std_AskNumber1MScript_Call

Route33_TrainerName_ANTHONY2:
	.string "ANTHONY$"

Route33_TrainerHikerAnthony_AskForPhoneNumber::
	@ TODO: askforphonenumber PHONE_HIKER_ANTHONY
	compare VAR_RESULT, 1
	goto_if_eq Route33_TrainerHikerAnthony_PhoneFull
	compare VAR_RESULT, 2
	goto_if_eq Route33_TrainerHikerAnthony_NumberDeclined
	bufferstring 0, Route33_TrainerName_ANTHONY2
	call Route33_TrainerHikerAnthony_RegisteredNumber_Call
	goto Route33_TrainerHikerAnthony_NumberAccepted

Route33_TrainerHikerAnthony_RematchStd_Call::
	goto Crystal_Std_RematchMScript_Call

Route33_TrainerHikerAnthony_Fight4::
	goto_if_set FLAG_RESTORED_POWER_TO_KANTO, Route33_TrainerHikerAnthony_LoadFight4
	goto Route33_TrainerHikerAnthony_Fight3

Route33_TrainerHikerAnthony_Fight3::
	goto_if_set FLAG_BEAT_ELITE_FOUR, Route33_TrainerHikerAnthony_LoadFight3
	goto Route33_TrainerHikerAnthony_Fight2

Route33_TrainerHikerAnthony_Fight2::
	goto_if_set FLAG_CLEARED_RADIO_TOWER, Route33_TrainerHikerAnthony_LoadFight2
	goto Route33_TrainerHikerAnthony_Fight1

Route33_TrainerHikerAnthony_Fight1::
	goto_if_set FLAG_ENGINE_FLYPOINT_OLIVINE, Route33_TrainerHikerAnthony_LoadFight1
	goto Route33_TrainerHikerAnthony_LoadFight0

Route33_TrainerHikerAnthony_LoadFight0::
	trainerbattle_no_intro TRAINER_ANTHONY_1, Crystal_Text_Empty
	@ TODO: loadmem wAnthonyFightCount, 1
	clearflag FLAG_ENGINE_ANTHONY_READY_FOR_REMATCH
	releaseall
	end

Route33_HikerAnthonyDunsparceText:
	.string "Hey, did you get a\n"
	.string "DUNSPARCE?\p"
	.string "I caught one too.\p"
	.string "Take a look at it\n"
	.string "in the light. It's\l"
	.string "got a funny face!$"

Route33_TrainerHikerAnthony_AskNumber2_Call::
	goto Crystal_Std_AskNumber2MScript_Call

Route33_TrainerHikerAnthony_PhoneFull::
	goto Crystal_Std_PhoneFullMScript

Route33_TrainerHikerAnthony_NumberDeclined::
	goto Crystal_Std_NumberDeclinedMScript

Route33_TrainerHikerAnthony_RegisteredNumber_Call::
	goto Crystal_Std_RegisteredNumberMScript_Call

Route33_TrainerHikerAnthony_LoadFight4::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_ANTHONY_4, Crystal_Text_Empty
	clearflag FLAG_ENGINE_ANTHONY_READY_FOR_REMATCH
	releaseall
	end

Route33_TrainerHikerAnthony_LoadFight3::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_ANTHONY_3, Crystal_Text_Empty
	@ TODO: loadmem wAnthonyFightCount, 4
	clearflag FLAG_ENGINE_ANTHONY_READY_FOR_REMATCH
	releaseall
	end

Route33_TrainerHikerAnthony_LoadFight2::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_ANTHONY_2, Crystal_Text_Empty
	@ TODO: loadmem wAnthonyFightCount, 3
	clearflag FLAG_ENGINE_ANTHONY_READY_FOR_REMATCH
	releaseall
	end

Route33_TrainerHikerAnthony_LoadFight1::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_ANTHONY_1, Crystal_Text_Empty
	@ TODO: loadmem wAnthonyFightCount, 2
	clearflag FLAG_ENGINE_ANTHONY_READY_FOR_REMATCH
	releaseall
	end

Route33LassScript_Text_0:
	.string "Pant, pant…\p"
	.string "I finally got\n"
	.string "through that cave.\p"
	.string "It was much bigger\n"
	.string "than I'd expected.\p"
	.string "I got too tired to\n"
	.string "explore the whole\p"
	.string "thing, so I came\n"
	.string "outside.$"

Route33Sign_Text_0:
	.string "ROUTE 33$"
