RadioTower_2F_MapScripts::
	.byte 0


RadioTower2FSuperNerdScript::
	msgbox RadioTower2F_Text_RadioTower2FSuperNerdText, MSGBOX_NPC
	return


RadioTower2FBlackBelt1Script::
	msgbox RadioTower2F_Text_RadioTower2FBlackBelt1Text, MSGBOX_NPC
	return


RadioTower2FBlackBelt2Script::
	msgbox RadioTower2F_Text_RadioTower2FBlackBelt2Text, MSGBOX_NPC
	return


RadioTower2FSalesSign::
	msgbox RadioTower2F_Text_RadioTower2FSalesSignText, MSGBOX_SIGN
	return


RadioTower2FOaksPKMNTalkSign::
	msgbox RadioTower2F_Text_RadioTower2FOaksPKMNTalkSignText, MSGBOX_SIGN
	return


RadioTower2FPokemonRadioSign::
	msgbox RadioTower2F_Text_RadioTower2FPokemonRadioSignText, MSGBOX_SIGN
	return


RadioTower2FTeacherScript::
	lock
	faceplayer
	goto_if_set FLAG_ENGINE_ROCKETS_IN_RADIO_TOWER, RadioTower2FTeacherScript_Rockets
	message RadioTower2FTeacherText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower2FTeacherScript_Rockets::
	message RadioTower2FTeacherText_Rockets
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



RadioTower2F_TrainerGruntM4::
	trainerbattle_single TRAINER_GRUNT_M_4, RadioTower2F_GruntM4SeenText, RadioTower2F_GruntM4BeatenText
	goto RadioTower2F_TrainerGruntM4_Script



RadioTower2F_TrainerGruntM4_Script::
	message RadioTower2F_GruntM4AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


RadioTower2F_TrainerGruntM5::
	trainerbattle_single TRAINER_GRUNT_M_5, RadioTower2F_GruntM5SeenText, RadioTower2F_GruntM5BeatenText
	goto RadioTower2F_TrainerGruntM5_Script



RadioTower2F_TrainerGruntM5_Script::
	message RadioTower2F_GruntM5AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


RadioTower2F_TrainerGruntM6::
	trainerbattle_single TRAINER_GRUNT_M_6, RadioTower2F_GruntM6SeenText, RadioTower2F_GruntM6BeatenText
	goto RadioTower2F_TrainerGruntM6_Script



RadioTower2F_TrainerGruntM6_Script::
	message RadioTower2F_GruntM6AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


RadioTower2F_TrainerGruntF2::
	trainerbattle_single TRAINER_GRUNT_F_2, RadioTower2F_GruntF2SeenText, RadioTower2F_GruntF2BeatenText
	goto RadioTower2F_TrainerGruntF2_Script



RadioTower2F_TrainerGruntF2_Script::
	message RadioTower2F_GruntF2AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


RadioTower2F_RadioTowerJigglypuff::
	lock
	message RadioTower2F_RadioTowerJigglypuffText
	waitmessage
	playmoncry SPECIES_JIGGLYPUFF, 0
	waitbuttonpress
	closemessage
	releaseall
	end


RadioTower2F_Buena::
	lock
	faceplayer
	goto_if_set FLAG_ENGINE_ROCKETS_IN_RADIO_TOWER, RadioTower2F_Buena_MidRocketTakeover
	goto_if_unset FLAG_MET_BUENA, RadioTower2F_Buena_Introduction
	goto_if_set FLAG_DAILY_PLAYED_BUENAS_PASSWORD, RadioTower2F_Buena_PlayedAlready
	specialvar VAR_RESULT, Crystal_GetHour
	compare VAR_RESULT, 18
	goto_if_lt RadioTower2F_Buena_TooEarly
	goto_if_unset FLAG_BUENAS_PASSWORD_SET, RadioTower2F_Buena_TuneIn
	checkitem ITEM_BLUE_CARD, 1
	compare VAR_RESULT, FALSE
	goto_if_eq RadioTower2F_Buena_NoBlueCard
	copyvar VAR_RESULT, VAR_BLUE_CARD_BALANCE
	compare VAR_RESULT, 30
	goto_if_eq RadioTower2F_Buena_BlueCardCapped0
	playbgm MUS_BUENAS_THEME, FALSE
	message RadioTower2FBuenaDoYouKnowPasswordText
	waitmessage
	call Crystal_EventScript_AskRememberPassword
	compare VAR_RESULT, FALSE
	goto_if_eq RadioTower2F_Buena_ForgotPassword
	message RadioTower2FBuenaJoinTheShowText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 10, DIR_EAST
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 3
	goto_if_ne RadioTower2F_Buena_DontNeedToMove
	applymovement OBJ_EVENT_ID_PLAYER, RadioTower2FPlayerWalksToMicrophoneMovement
	waitmovement 0
	goto RadioTower2F_Buena_DontNeedToMove

RadioTower2F_Buena_MidRocketTakeover::
	message RadioTower2FBuenaPasswordIsHelpText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower2F_Buena_Introduction::
	message RadioTower2FBuenaShowIntroductionText
	waitmessage
	waitbuttonpress
	setflag FLAG_MET_BUENA
	giveitem ITEM_BLUE_CARD, 1
	goto RadioTower2F_Buena_TuneIn

RadioTower2F_Buena_PlayedAlready::
	message RadioTower2FBuenaAlreadyPlayedText
	waitmessage
	waitbuttonpress
	closemessage
	specialvar VAR_RESULT, Crystal_CheckBuenaCellNum
	compare VAR_RESULT, FALSE
	goto_if_ne RadioTower2F_Buena_Registered1
	goto_if_set FLAG_BUENA_OFFERED_HER_PHONE_NUMBER, RadioTower2F_Buena_OfferedNumberBefore
	goto RadioTower2F_Buena_Registered1

RadioTower2F_Buena_TooEarly::
	message RadioTower2FBuenaTuneInAfterSixText
	waitmessage
	waitbuttonpress
	closemessage
	specialvar VAR_RESULT, Crystal_CheckBuenaCellNum
	compare VAR_RESULT, FALSE
	goto_if_ne RadioTower2F_Buena_Registered4
	goto_if_set FLAG_BUENA_OFFERED_HER_PHONE_NUMBER, RadioTower2F_Buena_OfferedNumberBefore
	goto RadioTower2F_Buena_Registered4

RadioTower2F_Buena_TuneIn::
	message RadioTower2FBuenaTuneInToMyShowText
	waitmessage
	waitbuttonpress
	closemessage
	specialvar VAR_RESULT, Crystal_CheckBuenaCellNum
	compare VAR_RESULT, FALSE
	goto_if_ne RadioTower2F_Buena_Registered0
	goto_if_set FLAG_BUENA_OFFERED_HER_PHONE_NUMBER, RadioTower2F_Buena_OfferedNumberBefore
	goto RadioTower2F_Buena_Registered0

RadioTower2F_Buena_NoBlueCard::
	message RadioTower2FBuenaNoBlueCardText
	waitmessage
	waitbuttonpress
	closemessage
	specialvar VAR_RESULT, Crystal_CheckBuenaCellNum
	compare VAR_RESULT, FALSE
	goto_if_ne RadioTower2F_Buena_Registered2
	goto_if_set FLAG_BUENA_OFFERED_HER_PHONE_NUMBER_NO_BLUE_CARD, RadioTower2F_Buena_OfferedNumberBefore
	goto RadioTower2F_Buena_Registered2

RadioTower2F_Buena_BlueCardCapped0::
	message RadioTower2FBuenaCardIsFullText
	waitmessage
	waitbuttonpress
	closemessage
	specialvar VAR_RESULT, Crystal_CheckBuenaCellNum
	compare VAR_RESULT, FALSE
	goto_if_ne RadioTower2F_Buena_Registered3
	goto_if_set FLAG_BUENA_OFFERED_HER_PHONE_NUMBER_NO_BLUE_CARD, RadioTower2F_Buena_OfferedNumberBefore
	goto RadioTower2F_Buena_Registered3


RadioTower2F_Buena_ForgotPassword::
	message RadioTower2FBuenaComeBackAfterListeningText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 10, DIR_EAST
	fadeoutbgm 0
	delay 40
	fadedefaultbgm
	releaseall
	end


RadioTower2F_Buena_DontNeedToMove::
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	message RadioTower2FBuenaEveryoneSayPasswordText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 10, DIR_SOUTH
	call Crystal_EventScript_BuenasPassword
	closemessage
	compare VAR_RESULT, FALSE
	goto_if_eq RadioTower2F_Buena_WrongAnswer
	message RadioTower2FBuenaCorrectAnswerText
	waitmessage
	waitbuttonpress
	closemessage
	copyvar VAR_RESULT, VAR_BLUE_CARD_BALANCE
	addvar VAR_RESULT, 1
	copyvar VAR_BLUE_CARD_BALANCE, VAR_RESULT
	waitse
	playse SE_SHOP
	setflag FLAG_DAILY_PLAYED_BUENAS_PASSWORD
	delay 40
	turnobject 10, DIR_EAST
	message RadioTower2FBuenaThanksForComingText
	waitmessage
	waitbuttonpress
	closemessage
	fadeoutbgm 0
	delay 40
	fadedefaultbgm
	copyvar VAR_RESULT, VAR_BLUE_CARD_BALANCE
	compare VAR_RESULT, 30
	goto_if_eq RadioTower2F_Buena_BlueCardCapped1
	releaseall
	end

RadioTower2FPlayerWalksToMicrophoneMovement:
	walk_slow_down
	walk_slow_right
	step_end




RadioTower2F_Buena_Registered1::
	turnobject 10, DIR_EAST
	delay 20
	releaseall
	end

RadioTower2F_Buena_OfferedNumberBefore::
	message RadioTower2FBuenaOfferNumberAgainText
	waitmessage
	goto RadioTower2F_Buena_AskForNumber


RadioTower2F_Buena_Registered4::
	releaseall
	end


RadioTower2F_Buena_Registered0::
	turnobject 10, DIR_EAST
	releaseall
	end


RadioTower2F_Buena_Registered2::
	turnobject 10, DIR_EAST
	releaseall
	end


RadioTower2F_Buena_Registered3::
	turnobject 10, DIR_EAST
	releaseall
	end



RadioTower2F_Buena_WrongAnswer::
	setflag FLAG_DAILY_PLAYED_BUENAS_PASSWORD
	message RadioTower2FBuenaDidYouForgetText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 10, DIR_EAST
	delay 40
	message RadioTower2FBuenaThanksForComingText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 10, DIR_EAST
	fadeoutbgm 0
	delay 40
	fadedefaultbgm
	releaseall
	end



RadioTower2F_Buena_BlueCardCapped1::
	specialvar VAR_RESULT, Crystal_CheckBuenaCellNum
	compare VAR_RESULT, FALSE
	goto_if_ne RadioTower2F_Buena_HasNumber
	delay 40
	turnobject 10, DIR_SOUTH
	delay 30
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	delay 30
	goto_if_set FLAG_BUENA_OFFERED_HER_PHONE_NUMBER_NO_BLUE_CARD, RadioTower2F_Buena_OfferedNumberBefore
	applymovement 10, Crystal_Movement_EmoteShock
	waitmovement 0
	setflag FLAG_BUENA_OFFERED_HER_PHONE_NUMBER_NO_BLUE_CARD
	setflag FLAG_BUENA_OFFERED_HER_PHONE_NUMBER
	message RadioTower2FBuenaOfferPhoneNumberText
	waitmessage
	goto RadioTower2F_Buena_AskForNumber


RadioTower2F_Buena_AskForNumber::
	yesnobox 20, 8
	specialvar VAR_RESULT, Crystal_RegisterBuenaCellNum
	compare VAR_RESULT, 1
	goto_if_eq RadioTower2F_Buena_PhoneFull
	compare VAR_RESULT, 2
	goto_if_eq RadioTower2F_Buena_NumberDeclined
	message RadioTower2FRegisteredBuenasNumberText
	waitmessage
	playfanfare MUS_REGISTER_PHONE
	waitfanfare
	waitbuttonpress
	message RadioTower2FBuenaCallMeText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 10, DIR_EAST
	releaseall
	end


RadioTower2F_Buena_HasNumber::
	releaseall
	end


RadioTower2F_Buena_PhoneFull::
	message RadioTower2FBuenaYourPhoneIsFullText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 10, DIR_EAST
	goto RadioTower2F_Buena_HasNumber

RadioTower2F_Buena_NumberDeclined::
	message RadioTower2FBuenaSadRejectedText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 10, DIR_EAST
	releaseall
	end





RadioTower2F_RadioTowerBuenaPrizeReceptionist::
	lock
	faceplayer
	checkitem ITEM_BLUE_CARD, 1
	compare VAR_RESULT, FALSE
	goto_if_eq RadioTower2F_RadioTowerBuenaPrizeReceptionist_NoCard
	message RadioTower2FBuenaReceptionistPointsForPrizesText
	waitmessage
	waitbuttonpress
	call Crystal_EventScript_BuenaPrize
	closemessage
	releaseall
	end

RadioTower2F_RadioTowerBuenaPrizeReceptionist_NoCard::
	message RadioTower2FBuenaReceptionistNoCardText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



RadioTower2FBookshelf::
	lockall
	goto Crystal_Std_MagazineBookshelfScript
