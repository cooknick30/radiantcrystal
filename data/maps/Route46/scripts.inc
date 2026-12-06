Route46_MapScripts::
	.byte 0


Route46XSpeed::
	finditem ITEM_X_SPEED
	return


Route46Sign::
	msgbox Route46_Text_Route46SignText, MSGBOX_SIGN
	return


Route46_TrainerHikerBailey::
	trainerbattle_single TRAINER_BAILEY, Route46_HikerBaileySeenText, Route46_HikerBaileyBeatenText
	goto Route46_TrainerHikerBailey_Script



Route46_TrainerHikerBailey_Script::
	message Route46_HikerBaileyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route46_TrainerCamperTed::
	trainerbattle_single TRAINER_TED, Route46_CamperTedSeenText, Route46_CamperTedBeatenText
	goto Route46_TrainerCamperTed_Script



Route46_TrainerCamperTed_Script::
	message Route46_CamperTedAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route46_TrainerPicnickerErin1::
	trainerbattle_single TRAINER_ERIN, Route46_PicnickerErin1SeenText, Route46_PicnickerErin1BeatenText
	goto Route46_TrainerPicnickerErin1_Script



Route46_TrainerPicnickerErin1_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_PICNICKER_ERIN
	goto_if_set FLAG_ENGINE_ERIN_READY_FOR_REMATCH, Route46_TrainerPicnickerErin1_WantsBattle
	@ TODO: checkcellnum PHONE_PICNICKER_ERIN
	goto_if_set FLAG_ENGINE_ERIN_READY_FOR_REMATCH, Route46NumberAcceptedF
	goto_if_set FLAG_ERIN_ASKED_FOR_PHONE_NUMBER, Route46_TrainerPicnickerErin1_AskedAlready
	message Route46_PicnickerErinAfterBattleText
	waitmessage
	waitbuttonpress
	setflag FLAG_ERIN_ASKED_FOR_PHONE_NUMBER
	call Route46AskNumber1F_Call
	goto Route46_TrainerPicnickerErin1_AskForNumber

Route46_TrainerPicnickerErin1_WantsBattle::
	call Route46RematchF_Call
	@ TODO: readmem wErinFightCount
	compare VAR_RESULT, 2
	goto_if_eq Route46_TrainerPicnickerErin1_Fight2
	compare VAR_RESULT, 1
	goto_if_eq Route46_TrainerPicnickerErin1_Fight1
	compare VAR_RESULT, 0
	goto_if_eq Route46_TrainerPicnickerErin1_LoadFight0
	goto Route46_TrainerPicnickerErin1_Fight2

Route46NumberAcceptedF::
	goto Crystal_Std_NumberAcceptedFScript

Route46_TrainerPicnickerErin1_AskedAlready::
	call Route46AskNumber2F_Call
	goto Route46_TrainerPicnickerErin1_AskForNumber


Route46AskNumber1F_Call::
	goto Crystal_Std_AskNumber1FScript_Call

Route46_TrainerName_ERIN1:
	.string "ERIN$"

Route46_TrainerPicnickerErin1_AskForNumber::
	@ TODO: askforphonenumber PHONE_PICNICKER_ERIN
	compare VAR_RESULT, 1
	goto_if_eq Route46PhoneFullF
	compare VAR_RESULT, 2
	goto_if_eq Route46NumberDeclinedF
	bufferstring 0, Route46_TrainerName_ERIN1
	call Route46RegisteredNumberF_Call
	goto Route46NumberAcceptedF

Route46RematchF_Call::
	goto Crystal_Std_RematchFScript_Call

Route46_TrainerPicnickerErin1_Fight2::
	goto_if_set FLAG_RESTORED_POWER_TO_KANTO, Route46_TrainerPicnickerErin1_LoadFight2
	goto Route46_TrainerPicnickerErin1_Fight1

Route46_TrainerPicnickerErin1_Fight1::
	goto_if_set FLAG_BEAT_ELITE_FOUR, Route46_TrainerPicnickerErin1_LoadFight1
	goto Route46_TrainerPicnickerErin1_LoadFight0

Route46_TrainerPicnickerErin1_LoadFight0::
	trainerbattle_no_intro TRAINER_ERIN, Crystal_Text_Empty
	@ TODO: loadmem wErinFightCount, 1
	clearflag FLAG_ENGINE_ERIN_READY_FOR_REMATCH
	releaseall
	end

Route46AskNumber2F_Call::
	goto Crystal_Std_AskNumber2FScript_Call

Route46PhoneFullF::
	goto Crystal_Std_PhoneFullFScript

Route46NumberDeclinedF::
	goto Crystal_Std_NumberDeclinedFScript

Route46RegisteredNumberF_Call::
	goto Crystal_Std_RegisteredNumberFScript_Call

Route46_TrainerPicnickerErin1_LoadFight2::
	trainerbattle_no_intro TRAINER_PICNICKER_ERIN_3, Crystal_Text_Empty
	clearflag FLAG_ENGINE_ERIN_READY_FOR_REMATCH
	goto_if_set FLAG_ERIN_CALCIUM, Route46_TrainerPicnickerErin1_HasCalcium
	goto_if_set FLAG_GOT_CALCIUM_FROM_ERIN, Route46_TrainerPicnickerErin1_GotCalciumAlready
	call Route46RematchGiftF_Call
	giveitem ITEM_CALCIUM, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route46_ErinNoRoomForCalcium
	setflag FLAG_GOT_CALCIUM_FROM_ERIN
	goto Route46NumberAcceptedF

Route46_TrainerPicnickerErin1_LoadFight1::
	trainerbattle_no_intro TRAINER_PICNICKER_ERIN_2, Crystal_Text_Empty
	@ TODO: loadmem wErinFightCount, 2
	clearflag FLAG_ENGINE_ERIN_READY_FOR_REMATCH
	releaseall
	end

Route46_TrainerPicnickerErin1_HasCalcium::
	message Route46_PicnickerErin2BeatenText
	waitmessage
	waitbuttonpress
	giveitem ITEM_CALCIUM, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route46_ErinNoRoomForCalcium
	clearflag FLAG_ERIN_CALCIUM
	setflag FLAG_GOT_CALCIUM_FROM_ERIN
	goto Route46NumberAcceptedF

Route46_TrainerPicnickerErin1_GotCalciumAlready::
	releaseall
	end

Route46RematchGiftF_Call::
	goto Crystal_Std_RematchGiftFScript_Call

Route46_ErinNoRoomForCalcium::
	setflag FLAG_ERIN_CALCIUM
	goto Crystal_Std_PackFullFScript
