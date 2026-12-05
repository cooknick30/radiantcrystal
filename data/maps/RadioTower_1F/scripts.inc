RadioTower_1F_MapScripts::
	.byte 0


RadioTower1FLassScript::
	msgbox RadioTower1FLassScript_Text_0, MSGBOX_NPC
	return


RadioTower1FYoungsterScript::
	msgbox RadioTower1FYoungsterScript_Text_0, MSGBOX_NPC
	return


RadioTower1FDirectory::
	msgbox RadioTower1FDirectory_Text_0, MSGBOX_SIGN
	return


RadioTower1FLuckyChannelSign::
	msgbox RadioTower1FLuckyChannelSign_Text_0, MSGBOX_SIGN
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

RadioTower1FReceptionistWelcomeText:
	.string "Welcome!$"

RadioTower1FReceptionistNoToursText:
	.string "Hello. I'm sorry,\n"
	.string "but we're not\l"
	.string "offering any tours\l"
	.string "today.$"

RadioTower1F_TrainerGruntM3::
	trainerbattle_single TRAINER_GRUNT_M_3, RadioTower1F_GruntM3SeenText, RadioTower1F_GruntM3BeatenText
	goto RadioTower1F_TrainerGruntM3_Script

RadioTower1F_GruntM3SeenText:
	.string "We've finally\n"
	.string "taken over the\l"
	.string "RADIO TOWER!\p"
	.string "Now everyone will\n"
	.string "get to experience\p"
	.string "the true terror of\n"
	.string "TEAM ROCKET!\p"
	.string "We'll show you\n"
	.string "how scary we are!$"

RadioTower1F_GruntM3BeatenText:
	.string "Too strong! We\n"
	.string "must watch you…$"

RadioTower1F_TrainerGruntM3_Script::
	message RadioTower1F_GruntM3AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower1F_GruntM3AfterBattleText:
	.string "You're too strong.\p"
	.string "Our plan could be\n"
	.string "ruined. I must\l"
	.string "warn the others…$"

RadioTower1FLuckyNumberManScript::
	lock
	faceplayer
	message RadioTower1FLuckyNumberManAskToPlayText
	waitmessage
	waitbuttonpress
	@ TODO: special CheckLuckyNumberShowFlag
	compare VAR_RESULT, FALSE
	goto_if_eq RadioTower1FLuckyNumberManScript_skip
	@ TODO: special ResetLuckyNumberShowFlag
	goto RadioTower1FLuckyNumberManScript_skip

RadioTower1FLuckyNumberManAskToPlayText:
	.string "Hi, are you here\n"
	.string "for the LUCKY NUM-\l"
	.string "BER SHOW?\p"
	.string "Want me to check\n"
	.string "the ID numbers of\l"
	.string "your POKéMON?\p"
	.string "If you get lucky,\n"
	.string "you win a prize.$"

RadioTower1FLuckyNumberManScript_skip::
	@ TODO: special PrintTodaysLuckyNumber
	goto_if_set FLAG_ENGINE_LUCKY_NUMBER_SHOW, RadioTower1FLuckyNumberManScript_GameOver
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
	@ TODO: special CheckForLuckyNumberWinners
	closemessage
	applymovement 5, RadioTower1FLuckyNumberManReturnToPlayerMovement
	waitmovement 0
	goto_if_set FLAG_ENGINE_LUCKY_NUMBER_SHOW, RadioTower1FLuckyNumberManScript_FirstPlace
	goto_if_unset FLAG_ENGINE_LUCKY_NUMBER_SHOW, RadioTower1FLuckyNumberManScript_SecondPlace
	goto_if_unset FLAG_ENGINE_LUCKY_NUMBER_SHOW, RadioTower1FLuckyNumberManScript_ThirdPlace
	goto RadioTower1FLuckyNumberManScript_NoPrize

RadioTower1FLuckyNumberManScript_GameOver::
	message RadioTower1FLuckyNumberManComeAgainText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower1FLuckyNumberManThisWeeksIdIsText:
	.string "This week's ID\n"
	.string "number is {STR_VAR_1}.$"

RadioTower1FLuckyNumberManGoToPCMovement:
	walk_right
	face_up
	step_end

RadioTower1FLuckyNumberManCheckIfMatchText:
	.string "Let's see if you\n"
	.string "have a match.$"

RadioTower1FLuckyNumberManDotDotDotText:
	.string "……\n"
	.string "……$"

RadioTower1FLuckyNumberManReturnToPlayerMovement:
	walk_left
	face_up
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
	setflag FLAG_ENGINE_LUCKY_NUMBER_SHOW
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
	setflag FLAG_ENGINE_LUCKY_NUMBER_SHOW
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
	setflag FLAG_ENGINE_LUCKY_NUMBER_SHOW
	goto RadioTower1FLuckyNumberManScript_GameOver

RadioTower1FLuckyNumberManScript_NoPrize::
	message RadioTower1FLuckyNumberManNoneOfYourIDNumbersMatchText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower1FLuckyNumberManComeAgainText:
	.string "Please come back\n"
	.string "next week for the\l"
	.string "next LUCKY NUMBER.$"

RadioTower1FLuckyNumberManPerfectMatchText:
	.string "Wow! You have a\n"
	.string "perfect match of\l"
	.string "all five numbers!\p"
	.string "We have a grand\n"
	.string "prize winner!\p"
	.string "You have won a\n"
	.string "MASTER BALL!$"

RadioTower1FLuckyNumberManScript_BagFull::
	message RadioTower1FLuckyNumberManNoRoomForYourPrizeText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower1FLuckyNumberManOkayMatchText:
	.string "Hey! You've\n"
	.string "matched the last\l"
	.string "three numbers!\p"
	.string "You've won second\n"
	.string "prize, an EXP.\l"
	.string "SHARE!$"

RadioTower1FLuckyNumberManWeakMatchText:
	.string "Ooh, you've\n"
	.string "matched the last\l"
	.string "two numbers.\p"
	.string "You've won third\n"
	.string "prize, a PP UP.$"

RadioTower1FLuckyNumberManNoneOfYourIDNumbersMatchText:
	.string "Nope, none of your\n"
	.string "ID numbers match.$"

RadioTower1FLuckyNumberManNoRoomForYourPrizeText:
	.string "You've got no room\n"
	.string "for your prize.\p"
	.string "Make room and come\n"
	.string "back right away.$"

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

RadioTower1FRadioCardWomanOfferQuizText:
	.string "We have a special\n"
	.string "quiz campaign on\l"
	.string "right now.\p"
	.string "Answer five ques-\n"
	.string "tions correctly to\l"
	.string "win a RADIO CARD.\p"
	.string "Slide it into your\n"
	.string "POKéGEAR to play\p"
	.string "the radio anytime,\n"
	.string "anywhere.\p"
	.string "Would you like to\n"
	.string "take the quiz?$"

RadioTower1FRadioCardWomanScript_NoQuiz::
	message RadioTower1FRadioCardWomanNotTakingQuizText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower1FRadioCardWomanQuestion1Text:
	.string "Question 1:\p"
	.string "Is there a POKéMON\n"
	.string "that appears only\l"
	.string "in the morning?$"

RadioTower1FRadioCardWomanScript_WrongAnswer::
	playse SE_FAILURE
	message RadioTower1FRadioCardWomanWrongAnswerText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower1FRadioCardWomanQuestion2Text:
	.string "Correct!\n"
	.string "Question 2:\p"
	.string "Is this statement\n"
	.string "correct?\p"
	.string "You can't buy a\n"
	.string "BERRY at a MART.$"

RadioTower1FRadioCardWomanQuestion3Text:
	.string "Bull's-eye!\n"
	.string "Question 3:\p"
	.string "Does HM01 contain\n"
	.string "the move FLASH?$"

RadioTower1FRadioCardWomanQuestion4Text:
	.string "So far so good!\n"
	.string "Question 4:\p"
	.string "Is FALKNER the\n"
	.string "VIOLET GYM LEADER\p"
	.string "who uses bird\n"
	.string "POKéMON?$"

RadioTower1FRadioCardWomanQuestion5Text:
	.string "Wow! Right again!\n"
	.string "Here's the final\l"
	.string "question:\p"
	.string "Do GOLDENROD GAME\n"
	.string "CORNER's slots\p"
	.string "have CHARMANDER\n"
	.string "on their reels?$"

RadioTower1FRadioCardWomanYouWinText:
	.string "Bingo! You got it!\n"
	.string "Congratulations!\p"
	.string "Here's your prize,\n"
	.string "a RADIO CARD!$"

RadioTower1FRadioCardWomanScript_RadioCardText:
	.string "RADIO CARD$"

RadioTower1FRadioCardWomanScript_ReceiveItem_Call::
	goto Crystal_Std_ReceiveItemScript_Call

RadioTower1FPokegearIsARadioText:
	.string "{PLAYER}'s POKéGEAR\n"
	.string "can now double as\l"
	.string "a radio!$"

RadioTower1FRadioCardWomanTuneInText:
	.string "Please tune in to\n"
	.string "our radio shows.$"

RadioTower1FRadioCardWomanNotTakingQuizText:
	.string "Oh. I see. Please\n"
	.string "see me if you\l"
	.string "change your mind.$"

RadioTower1FRadioCardWomanWrongAnswerText:
	.string "Oh, dear.\n"
	.string "Sorry, but you\p"
	.string "got it wrong.\n"
	.string "Please try again!$"

RadioTower1FLassScript_Text_0:
	.string "BEN is a fabulous\n"
	.string "DJ.\p"
	.string "His sweet voice\n"
	.string "makes me melt!$"

RadioTower1FYoungsterScript_Text_0:
	.string "I love MARY, from\n"
	.string "POKéMON TALK.\p"
	.string "I only know what\n"
	.string "she sounds like,\l"
	.string "though.$"

RadioTower1FDirectory_Text_0:
	.string "1F RECEPTION\n"
	.string "2F SALES\p"
	.string "3F PERSONNEL\n"
	.string "4F PRODUCTION\p"
	.string "5F DIRECTOR'S\n"
	.string "   OFFICE$"

RadioTower1FLuckyChannelSign_Text_0:
	.string "LUCKY CHANNEL!\p"
	.string "Win with POKéMON\n"
	.string "ID numbers!\p"
	.string "Trade your POKéMON\n"
	.string "to collect differ-\l"
	.string "ent ID numbers!$"
