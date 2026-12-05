RadioTower_2F_MapScripts::
	.byte 0


RadioTower2FSuperNerdScript::
	msgbox RadioTower2FSuperNerdScript_Text_0, MSGBOX_NPC
	return


RadioTower2FBlackBelt1Script::
	msgbox RadioTower2FBlackBelt1Script_Text_0, MSGBOX_NPC
	return


RadioTower2FBlackBelt2Script::
	msgbox RadioTower2FBlackBelt2Script_Text_0, MSGBOX_NPC
	return


RadioTower2FSalesSign::
	msgbox RadioTower2FSalesSign_Text_0, MSGBOX_SIGN
	return


RadioTower2FOaksPKMNTalkSign::
	msgbox RadioTower2FOaksPKMNTalkSign_Text_0, MSGBOX_SIGN
	return


RadioTower2FPokemonRadioSign::
	msgbox RadioTower2FPokemonRadioSign_Text_0, MSGBOX_SIGN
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

RadioTower2FTeacherText:
	.string "Lullabies on the\n"
	.string "radio may make\l"
	.string "POKéMON sleep.$"

RadioTower2FTeacherText_Rockets:
	.string "Why would they\n"
	.string "want to take over\l"
	.string "the RADIO TOWER?$"

RadioTower2F_TrainerGruntM4::
	trainerbattle_single TRAINER_GRUNT_M_4, RadioTower2F_GruntM4SeenText, RadioTower2F_GruntM4BeatenText
	goto RadioTower2F_TrainerGruntM4_Script

RadioTower2F_GruntM4SeenText:
	.string "Three years ago,\n"
	.string "TEAM ROCKET was\l"
	.string "forced to disband.\p"
	.string "But we're making a\n"
	.string "comeback here!$"

RadioTower2F_GruntM4BeatenText:
	.string "Gwah! Don't get\n"
	.string "cute!$"

RadioTower2F_TrainerGruntM4_Script::
	message RadioTower2F_GruntM4AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower2F_GruntM4AfterBattleText:
	.string "We won't let you\n"
	.string "ruin our plans\l"
	.string "for our comeback!$"

RadioTower2F_TrainerGruntM5::
	trainerbattle_single TRAINER_GRUNT_M_5, RadioTower2F_GruntM5SeenText, RadioTower2F_GruntM5BeatenText
	goto RadioTower2F_TrainerGruntM5_Script

RadioTower2F_GruntM5SeenText:
	.string "We're TEAM ROCKET,\n"
	.string "the exploiters of\l"
	.string "POKéMON!\p"
	.string "We love being\n"
	.string "evil! Scared?$"

RadioTower2F_GruntM5BeatenText:
	.string "You think you're a\n"
	.string "hero?$"

RadioTower2F_TrainerGruntM5_Script::
	message RadioTower2F_GruntM5AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower2F_GruntM5AfterBattleText:
	.string "We're not always\n"
	.string "evil. We just do\l"
	.string "whatever we like.$"

RadioTower2F_TrainerGruntM6::
	trainerbattle_single TRAINER_GRUNT_M_6, RadioTower2F_GruntM6SeenText, RadioTower2F_GruntM6BeatenText
	goto RadioTower2F_TrainerGruntM6_Script

RadioTower2F_GruntM6SeenText:
	.string "Hey, hey! Keep out\n"
	.string "of our way!$"

RadioTower2F_GruntM6BeatenText:
	.string "Arggh. I give up.$"

RadioTower2F_TrainerGruntM6_Script::
	message RadioTower2F_GruntM6AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower2F_GruntM6AfterBattleText:
	.string "Our EXECUTIVES are\n"
	.string "trying to take\l"
	.string "this place over.\p"
	.string "They have some big\n"
	.string "plan. I wonder\l"
	.string "what that is?$"

RadioTower2F_TrainerGruntF2::
	trainerbattle_single TRAINER_GRUNT_F_2, RadioTower2F_GruntF2SeenText, RadioTower2F_GruntF2BeatenText
	goto RadioTower2F_TrainerGruntF2_Script

RadioTower2F_GruntF2SeenText:
	.string "Hahaha!\p"
	.string "How boring.\n"
	.string "It was far too\p"
	.string "easy to take over\n"
	.string "this place!\p"
	.string "Come on, keep me\n"
	.string "amused!$"

RadioTower2F_GruntF2BeatenText:
	.string "Wh-who are you?$"

RadioTower2F_TrainerGruntF2_Script::
	message RadioTower2F_GruntF2AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower2F_GruntF2AfterBattleText:
	.string "You beat me, and\n"
	.string "I won't forget it!$"

RadioTower2F_RadioTowerJigglypuff::
	lock
	message RadioTower2F_RadioTowerJigglypuffText
	waitmessage
	playmoncry SPECIES_JIGGLYPUFF, 0
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower2F_RadioTowerJigglypuffText:
	.string "JIGGLYPUFF:\n"
	.string "Jiggly…$"

RadioTower2F_Buena::
	lock
	faceplayer
	goto_if_set FLAG_ENGINE_ROCKETS_IN_RADIO_TOWER, RadioTower2F_Buena_MidRocketTakeover
	goto_if_unset FLAG_MET_BUENA, RadioTower2F_Buena_Introduction
	goto_if_set FLAG_ENGINE_BUENAS_PASSWORD_2, RadioTower2F_Buena_PlayedAlready
	@ TODO: readvar VAR_HOUR
	compare VAR_RESULT, 18
	goto_if_lt RadioTower2F_Buena_TooEarly
	goto_if_unset FLAG_ENGINE_BUENAS_PASSWORD, RadioTower2F_Buena_TuneIn
	checkitem ITEM_BLUE_CARD, 1
	compare VAR_RESULT, FALSE
	goto_if_eq RadioTower2F_Buena_NoBlueCard
	@ TODO: readvar VAR_BLUECARDBALANCE
	compare VAR_RESULT, 30
	goto_if_eq RadioTower2F_Buena_BlueCardCapped0
	playbgm MUS_BUENAS_THEME, FALSE
	message RadioTower2FBuenaDoYouKnowPasswordText
	waitmessage
	@ TODO: special AskRememberPassword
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
	@ TODO: checkcellnum PHONE_BUENA
	goto_if_set FLAG_ENGINE_BUENAS_PASSWORD_2, RadioTower2F_Buena_Registered1
	goto_if_set FLAG_BUENA_OFFERED_HER_PHONE_NUMBER, RadioTower2F_Buena_OfferedNumberBefore
	goto RadioTower2F_Buena_Registered1

RadioTower2F_Buena_TooEarly::
	message RadioTower2FBuenaTuneInAfterSixText
	waitmessage
	waitbuttonpress
	closemessage
	@ TODO: checkcellnum PHONE_BUENA
	compare VAR_RESULT, FALSE
	goto_if_ne RadioTower2F_Buena_Registered4
	goto_if_set FLAG_BUENA_OFFERED_HER_PHONE_NUMBER, RadioTower2F_Buena_OfferedNumberBefore
	goto RadioTower2F_Buena_Registered4

RadioTower2F_Buena_TuneIn::
	message RadioTower2FBuenaTuneInToMyShowText
	waitmessage
	waitbuttonpress
	closemessage
	@ TODO: checkcellnum PHONE_BUENA
	goto_if_set FLAG_ENGINE_BUENAS_PASSWORD, RadioTower2F_Buena_Registered0
	goto_if_set FLAG_BUENA_OFFERED_HER_PHONE_NUMBER, RadioTower2F_Buena_OfferedNumberBefore
	goto RadioTower2F_Buena_Registered0

RadioTower2F_Buena_NoBlueCard::
	message RadioTower2FBuenaNoBlueCardText
	waitmessage
	waitbuttonpress
	closemessage
	@ TODO: checkcellnum PHONE_BUENA
	compare VAR_RESULT, FALSE
	goto_if_ne RadioTower2F_Buena_Registered2
	goto_if_set FLAG_BUENA_OFFERED_HER_PHONE_NUMBER_NO_BLUE_CARD, RadioTower2F_Buena_OfferedNumberBefore
	goto RadioTower2F_Buena_Registered2

RadioTower2F_Buena_BlueCardCapped0::
	message RadioTower2FBuenaCardIsFullText
	waitmessage
	waitbuttonpress
	closemessage
	@ TODO: checkcellnum PHONE_BUENA
	compare VAR_RESULT, FALSE
	goto_if_ne RadioTower2F_Buena_Registered3
	goto_if_set FLAG_BUENA_OFFERED_HER_PHONE_NUMBER_NO_BLUE_CARD, RadioTower2F_Buena_OfferedNumberBefore
	goto RadioTower2F_Buena_Registered3

RadioTower2FBuenaDoYouKnowPasswordText:
	.string "BUENA: Hi!\n"
	.string "Did you tune in to\l"
	.string "my radio show?\p"
	.string "Do you remember\n"
	.string "today's password?$"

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

RadioTower2FBuenaJoinTheShowText:
	.string "BUENA: Oh, wow!\n"
	.string "Thank you!\p"
	.string "What was your name\n"
	.string "again?\p"
	.string "…{PLAYER}, OK!\p"
	.string "Come on, {PLAYER}.\n"
	.string "Join the show.$"

RadioTower2F_Buena_DontNeedToMove::
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	message RadioTower2FBuenaEveryoneSayPasswordText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 10, DIR_SOUTH
	@ TODO: special BuenasPassword
	closemessage
	compare VAR_RESULT, FALSE
	goto_if_eq RadioTower2F_Buena_WrongAnswer
	message RadioTower2FBuenaCorrectAnswerText
	waitmessage
	waitbuttonpress
	closemessage
	@ TODO: readvar VAR_BLUECARDBALANCE
	addvar VAR_RESULT, 1
	@ TODO: writevar VAR_BLUECARDBALANCE
	waitse
	playse SE_SHOP
	setflag FLAG_ENGINE_BUENAS_PASSWORD_2
	delay 40
	turnobject 10, DIR_EAST
	message RadioTower2FBuenaThanksForComingText
	waitmessage
	waitbuttonpress
	closemessage
	fadeoutbgm 0
	delay 40
	fadedefaultbgm
	@ TODO: readvar VAR_BLUECARDBALANCE
	compare VAR_RESULT, 30
	goto_if_eq RadioTower2F_Buena_BlueCardCapped1
	releaseall
	end

RadioTower2FPlayerWalksToMicrophoneMovement:
	walk_slow_down
	walk_slow_right
	step_end

RadioTower2FBuenaPasswordIsHelpText:
	.string "BUENA: Huh?\n"
	.string "Today's password?\p"
	.string "HELP, of course!$"

RadioTower2FBuenaShowIntroductionText:
	.string "BUENA: Hi! I'm\n"
	.string "BUENA!\p"
	.string "Do you know about\n"
	.string "a radio program\l"
	.string "called PASSWORD?\p"
	.string "If you can tell me\n"
	.string "the password from\p"
	.string "the program, you\n"
	.string "will earn points.\p"
	.string "Save up those\n"
	.string "points and trade\p"
	.string "them to that sweet\n"
	.string "young lady over\p"
	.string "there for some\n"
	.string "choice prizes!\p"
	.string "Here you go!\p"
	.string "It's your very own\n"
	.string "point card!$"

RadioTower2FBuenaAlreadyPlayedText:
	.string "BUENA: Sorry…\p"
	.string "You get just one\n"
	.string "chance each day.\p"
	.string "Come back tomorrow\n"
	.string "for another try!$"

RadioTower2F_Buena_Registered1::
	turnobject 10, DIR_EAST
	delay 20
	releaseall
	end

RadioTower2F_Buena_OfferedNumberBefore::
	message RadioTower2FBuenaOfferNumberAgainText
	waitmessage
	goto RadioTower2F_Buena_AskForNumber

RadioTower2FBuenaTuneInAfterSixText:
	.string "BUENA: Tune in to\n"
	.string "PASSWORD every\p"
	.string "night from six to\n"
	.string "midnight!\p"
	.string "Tune in, then drop\n"
	.string "in for a visit!$"

RadioTower2F_Buena_Registered4::
	releaseall
	end

RadioTower2FBuenaTuneInToMyShowText:
	.string "BUENA: Tune in to\n"
	.string "my PASSWORD SHOW!$"

RadioTower2F_Buena_Registered0::
	turnobject 10, DIR_EAST
	releaseall
	end

RadioTower2FBuenaNoBlueCardText:
	.string "BUENA: Oh? You\n"
	.string "forgot to bring\l"
	.string "your BLUE CARD?\p"
	.string "I can't give you\n"
	.string "points if you\l"
	.string "don't have it.$"

RadioTower2F_Buena_Registered2::
	turnobject 10, DIR_EAST
	releaseall
	end

RadioTower2FBuenaCardIsFullText:
	.string "BUENA: Your BLUE\n"
	.string "CARD's full.\p"
	.string "Trade it in for a\n"
	.string "fabulous prize!$"

RadioTower2F_Buena_Registered3::
	turnobject 10, DIR_EAST
	releaseall
	end

RadioTower2FBuenaComeBackAfterListeningText:
	.string "BUENA: Come back\n"
	.string "after you listen\p"
	.string "to my show, OK?\n"
	.string "Catch ya later!$"

RadioTower2FBuenaEveryoneSayPasswordText:
	.string "BUENA: Everyone\n"
	.string "ready?\p"
	.string "I want to hear you\n"
	.string "shout out today's\p"
	.string "password for\n"
	.string "{PLAYER}!$"

RadioTower2F_Buena_WrongAnswer::
	setflag FLAG_ENGINE_BUENAS_PASSWORD_2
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

RadioTower2FBuenaCorrectAnswerText:
	.string "BUENA: YIPPEE!\n"
	.string "That's right!\p"
	.string "You did tune in!\n"
	.string "I'm so happy!\p"
	.string "You earned one\n"
	.string "point! Congrats!$"

RadioTower2FBuenaThanksForComingText:
	.string "BUENA: Yup! Our\n"
	.string "contestant was\p"
	.string "{PLAYER}.\n"
	.string "Thanks for coming!\p"
	.string "I hope all you\n"
	.string "listeners will\p"
	.string "come too!\n"
	.string "I'll be waiting!$"

RadioTower2F_Buena_BlueCardCapped1::
	@ TODO: checkcellnum PHONE_BUENA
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

RadioTower2FBuenaOfferNumberAgainText:
	.string "BUENA: {PLAYER},\n"
	.string "do you want to\p"
	.string "register my phone\n"
	.string "number?$"

RadioTower2F_Buena_AskForNumber::
	@ TODO: askforphonenumber PHONE_BUENA
	goto_if_set FLAG_BUENA_OFFERED_HER_PHONE_NUMBER, RadioTower2F_Buena_PhoneFull
	goto_if_unset FLAG_BUENA_OFFERED_HER_PHONE_NUMBER, RadioTower2F_Buena_NumberDeclined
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
	@ TODO: addcellnum PHONE_BUENA
	releaseall
	end

RadioTower2FBuenaDidYouForgetText:
	.string "BUENA: Aww…\n"
	.string "That's not it…\p"
	.string "Did you forget the\n"
	.string "password?$"

RadioTower2F_Buena_HasNumber::
	releaseall
	end

RadioTower2FBuenaOfferPhoneNumberText:
	.string "BUENA: Oh! Your\n"
	.string "BLUE CARD reached\p"
	.string "30 points today!\n"
	.string "That's so wild!\p"
	.string "Hmm… There isn't a\n"
	.string "prize for hitting\l"
	.string "30 points, but…\p"
	.string "You came by so\n"
	.string "often, {PLAYER}.\p"
	.string "I'll make you a\n"
	.string "special deal!\p"
	.string "How would you like\n"
	.string "my phone number?$"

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

RadioTower2FRegisteredBuenasNumberText:
	.string "{PLAYER} registered\n"
	.string "BUENA's number.$"

RadioTower2FBuenaCallMeText:
	.string "BUENA: I look\n"
	.string "forward to hearing\l"
	.string "from you!$"

RadioTower2FBuenaYourPhoneIsFullText:
	.string "BUENA: {PLAYER},\n"
	.string "your phone list\p"
	.string "has no room left\n"
	.string "for me…$"

RadioTower2FBuenaSadRejectedText:
	.string "BUENA: Aww… It's a\n"
	.string "special prize…$"

RadioTower2F_RadioTowerBuenaPrizeReceptionist::
	lock
	faceplayer
	checkitem ITEM_BLUE_CARD, 1
	compare VAR_RESULT, FALSE
	goto_if_eq RadioTower2F_RadioTowerBuenaPrizeReceptionist_NoCard
	message RadioTower2FBuenaReceptionistPointsForPrizesText
	waitmessage
	waitbuttonpress
	@ TODO: special BuenaPrize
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

RadioTower2FBuenaReceptionistPointsForPrizesText:
	.string "You can cash in\n"
	.string "your saved points\p"
	.string "for a lovely prize\n"
	.string "of your choice!$"

RadioTower2FBuenaReceptionistNoCardText:
	.string "You can't trade in\n"
	.string "points without\l"
	.string "your BLUE CARD.\p"
	.string "Don't forget your\n"
	.string "BLUE CARD!$"

RadioTower2FBookshelf::
	lockall
	goto Crystal_Std_MagazineBookshelfScript

RadioTower2FSuperNerdScript_Text_0:
	.string "You can listen to\n"
	.string "the radio any-\l"
	.string "where. Tune in!$"

RadioTower2FBlackBelt1Script_Text_0:
	.string "Sorry. Authorized\n"
	.string "personnel only\l"
	.string "beyond this point.\p"
	.string "It wasn't that way\n"
	.string "before.\p"
	.string "There's something\n"
	.string "wrong with the\l"
	.string "DIRECTOR…$"

RadioTower2FBlackBelt2Script_Text_0:
	.string "Feel free to look\n"
	.string "around anywhere.\p"
	.string "The DIRECTOR is\n"
	.string "nice again, just\l"
	.string "as he was before.$"

RadioTower2FSalesSign_Text_0:
	.string "2F SALES$"

RadioTower2FOaksPKMNTalkSign_Text_0:
	.string "PROF.OAK'S POKéMON\n"
	.string "TALK\p"
	.string "The Hottest Show\n"
	.string "on the Air!$"

RadioTower2FPokemonRadioSign_Text_0:
	.string "Anywhere, Anytime\n"
	.string "POKéMON Radio$"
