RadioTower_1F_MapScripts::
	.byte 0


RadioTower1FLassScript::
	msgbox RadioTower1F_Text_RadioTower1FLassText, MSGBOX_NPC
	return


RadioTower1FYoungsterScript::
	msgbox RadioTower1F_Text_RadioTower1FYoungsterText, MSGBOX_NPC
	return


RadioTower1FDirectory::
	msgbox RadioTower1F_Text_RadioTower1FDirectoryText, MSGBOX_SIGN
	return


RadioTower1FLuckyChannelSign::
	msgbox RadioTower1F_Text_RadioTower1FLuckyChannelSignText, MSGBOX_SIGN
	return


RadioTower1FReceptionistScript::
	lock
	faceplayer
	goto_if_set FLAG_ENGINE_ROCKETS_IN_RADIO_TOWER, RadioTower1FReceptionistScript_Rockets
	message RadioTower1FReceptionistWelcomeText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower1FReceptionistScript_Rockets::
	message RadioTower1FReceptionistNoToursText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



RadioTower1F_TrainerGruntM3::
	trainerbattle_single TRAINER_GRUNT_M_3, RadioTower1F_GruntM3SeenText, RadioTower1F_GruntM3BeatenText
	goto RadioTower1F_TrainerGruntM3_Script



RadioTower1F_TrainerGruntM3_Script::
	message RadioTower1F_GruntM3AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


RadioTower1FLuckyNumberManScript::
	lock
	faceplayer
	message RadioTower1FLuckyNumberManAskToPlayText
	waitmessage
	waitbuttonpress
	setvar VAR_RESULT, FALSE
	compare VAR_RESULT, FALSE
	goto_if_eq RadioTower1FLuckyNumberManScript_skip
	goto RadioTower1FLuckyNumberManScript_skip


RadioTower1FLuckyNumberManScript_skip::
	special RetrieveLotteryNumber
	special BufferLottoTicketNumber
	goto_if_set FLAG_CRYSTAL_WEEKLY_LOTTERY_CLAIMED, RadioTower1FLuckyNumberManScript_GameOver
	message RadioTower1FLuckyNumberManThisWeeksIdIsText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 5, RadioTower1FLuckyNumberManGoToPCMovement
	waitmovement 0
	message RadioTower1FLuckyNumberManCheckIfMatchText
	waitmessage
	waitbuttonpress
	waitse
	message RadioTower1FLuckyNumberManDotDotDotText
	waitmessage
	playse SE_SELECT
	waitse
	waitbuttonpress
	call Crystal_EventScript_CheckForLuckyNumberWinners
	closemessage
	applymovement 5, RadioTower1FLuckyNumberManReturnToPlayerMovement
	waitmovement 0
	compare VAR_RESULT, 1
	goto_if_eq RadioTower1FLuckyNumberManScript_FirstPlace
	compare VAR_RESULT, 2
	goto_if_eq RadioTower1FLuckyNumberManScript_SecondPlace
	compare VAR_RESULT, 3
	goto_if_eq RadioTower1FLuckyNumberManScript_ThirdPlace
	goto RadioTower1FLuckyNumberManScript_NoPrize

RadioTower1FLuckyNumberManScript_GameOver::
	message RadioTower1FLuckyNumberManComeAgainText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


RadioTower1FLuckyNumberManGoToPCMovement:
	walk_right
	face_up
	step_end



RadioTower1FLuckyNumberManReturnToPlayerMovement:
	walk_left
	face_down
	step_end

RadioTower1FLuckyNumberManScript_FirstPlace::
	message RadioTower1FLuckyNumberManPerfectMatchText
	waitmessage
	playse SE_SELECT
	waitse
	waitbuttonpress
	additem ITEM_MASTER_BALL, 1
	compare VAR_RESULT, FALSE
	goto_if_eq RadioTower1FLuckyNumberManScript_BagFull
	setvar VAR_0x8000, ITEM_MASTER_BALL
	call Crystal_EventScript_ItemNotify
	setflag FLAG_CRYSTAL_WEEKLY_LOTTERY_CLAIMED
	goto RadioTower1FLuckyNumberManScript_GameOver

RadioTower1FLuckyNumberManScript_SecondPlace::
	message RadioTower1FLuckyNumberManOkayMatchText
	waitmessage
	playse SE_SELECT
	waitse
	waitbuttonpress
	additem ITEM_EXP_SHARE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq RadioTower1FLuckyNumberManScript_BagFull
	setvar VAR_0x8000, ITEM_EXP_SHARE
	call Crystal_EventScript_ItemNotify
	setflag FLAG_CRYSTAL_WEEKLY_LOTTERY_CLAIMED
	goto RadioTower1FLuckyNumberManScript_GameOver

RadioTower1FLuckyNumberManScript_ThirdPlace::
	message RadioTower1FLuckyNumberManWeakMatchText
	waitmessage
	playse SE_SELECT
	waitse
	waitbuttonpress
	additem ITEM_PP_UP, 1
	compare VAR_RESULT, FALSE
	goto_if_eq RadioTower1FLuckyNumberManScript_BagFull
	setvar VAR_0x8000, ITEM_PP_UP
	call Crystal_EventScript_ItemNotify
	setflag FLAG_CRYSTAL_WEEKLY_LOTTERY_CLAIMED
	goto RadioTower1FLuckyNumberManScript_GameOver

RadioTower1FLuckyNumberManScript_NoPrize::
	message RadioTower1FLuckyNumberManNoneOfYourIDNumbersMatchText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



RadioTower1FLuckyNumberManScript_BagFull::
	message RadioTower1FLuckyNumberManNoRoomForYourPrizeText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end





RadioTower1FRadioCardWomanScript::
	lock
	faceplayer
	goto_if_set FLAG_SYS_HAS_RADIO_CARD, RadioTower1FRadioCardWomanScript_GotCard
	message RadioTower1FRadioCardWomanOfferQuizText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq RadioTower1FRadioCardWomanScript_NoQuiz
	message RadioTower1FRadioCardWomanQuestion1Text
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq RadioTower1FRadioCardWomanScript_WrongAnswer
	playse SE_DING_DONG
	waitse
	message RadioTower1FRadioCardWomanQuestion2Text
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq RadioTower1FRadioCardWomanScript_WrongAnswer
	playse SE_DING_DONG
	waitse
	message RadioTower1FRadioCardWomanQuestion3Text
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_ne RadioTower1FRadioCardWomanScript_WrongAnswer
	playse SE_DING_DONG
	waitse
	message RadioTower1FRadioCardWomanQuestion4Text
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq RadioTower1FRadioCardWomanScript_WrongAnswer
	playse SE_DING_DONG
	waitse
	message RadioTower1FRadioCardWomanQuestion5Text
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_ne RadioTower1FRadioCardWomanScript_WrongAnswer
	playse SE_DING_DONG
	waitse
	message RadioTower1FRadioCardWomanYouWinText
	waitmessage
	waitbuttonpress
	bufferstring 1, RadioTower1FRadioCardWomanScript_RadioCardText
	call RadioTower1FRadioCardWomanScript_ReceiveItem_Call
	message RadioTower1FPokegearIsARadioText
	waitmessage
	waitbuttonpress
	setflag FLAG_SYS_HAS_RADIO_CARD
	goto RadioTower1FRadioCardWomanScript_GotCard

RadioTower1FRadioCardWomanScript_GotCard::
	message RadioTower1FRadioCardWomanTuneInText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


RadioTower1FRadioCardWomanScript_NoQuiz::
	message RadioTower1FRadioCardWomanNotTakingQuizText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


RadioTower1FRadioCardWomanScript_WrongAnswer::
	playse SE_FAILURE
	message RadioTower1FRadioCardWomanWrongAnswerText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end







RadioTower1FRadioCardWomanScript_ReceiveItem_Call::
	goto Crystal_Std_ReceiveItemScript_Call
