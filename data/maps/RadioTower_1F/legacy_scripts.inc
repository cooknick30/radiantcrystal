@ The engine's own scripts for this map before it was reconverted from
@ pokecrystal. Kept because engine code and shared scripts call them.

RadioTower_1F_LegacyMapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RadioTower_1F_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

RadioTower_1F_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION:
	setflag FLAG_LANDMARK_RADIO_TOWER
	return


RadioTower_1F_EventScript_Receptionist::
	lock
	faceplayer
	goto_if_set FLAG_ROCKETS_IN_RADIO_TOWER, RadioTower_1F_EventScript_Receptionist_2
	msgbox RadioTower_1F_EventScript_Receptionist_Text_1
RadioTower_1F_EventScript_Receptionist_1:
	release
	return

RadioTower_1F_EventScript_Receptionist_2:
	msgbox RadioTower_1F_EventScript_Receptionist_Text_0
	goto RadioTower_1F_EventScript_Receptionist_1


RadioTower_1F_EventScript_LuckyNumberMan::
	lock
	faceplayer
	dotimebasedevents
	msgbox RadioTower_1F_EventScript_LuckyNumberMan_Text_0
	special RetrieveLotteryNumber
	compare VAR_0x8007, 0
	goto_if_eq RadioTower_1F_EventScript_LuckyNumberMan_2
	goto_if_set FLAG_CRYSTAL_WEEKLY_LOTTERY_CLAIMED, RadioTower_1F_EventScript_LuckyNumberMan_2
RadioTower_1F_EventScript_LuckyNumberMan_1:
	copyvar VAR_0x8008, VAR_RESULT
	special BufferLottoTicketNumber
	msgbox RadioTower_1F_EventScript_LuckyNumberMan_Text_1
	closemessage
	applymovement 5, RadioTower_1F_Movement_LuckyNumberManToPC
	waitmovement 0
	msgbox RadioTower_1F_EventScript_LuckyNumberMan_Text_2
	closemessage
	message RadioTower_1F_EventScript_LuckyNumberMan_Text_3
	playfanfare MUS_RG_DEX_RATING
	waitfanfare
	special PickLotteryCornerTicket
	waitmessage
	closemessage
	applymovement 5, RadioTower_1F_Movement_LuckyNumberManToPlayer
	waitmovement 0
	compare VAR_0x8004, 0
	goto_if_eq RadioTower_1F_EventScript_LuckyNumberMan_7
	compare VAR_0x8006, 0
	goto_if_eq RadioTower_1F_EventScript_LuckyNumberMan_11
	msgbox RadioTower_1F_EventScript_LuckyNumberMan_Text_6
RadioTower_1F_EventScript_LuckyNumberMan_10:
	switch VAR_0x8004
	case 1, RadioTower_1F_EventScript_LuckyNumberMan_16
	case 2, RadioTower_1F_EventScript_LuckyNumberMan_17
	case 3, RadioTower_1F_EventScript_LuckyNumberMan_18
RadioTower_1F_EventScript_LuckyNumberMan_14:
	giveitem VAR_0x8005
	compare VAR_RESULT, 0
	goto_if_eq RadioTower_1F_EventScript_LuckyNumberMan_20
RadioTower_1F_EventScript_LuckyNumberMan_19:
	setflag FLAG_CRYSTAL_WEEKLY_LOTTERY_CLAIMED
	goto RadioTower_1F_EventScript_LuckyNumberMan_GameEnded
RadioTower_1F_EventScript_LuckyNumberMan_6:
	release
	return

RadioTower_1F_EventScript_LuckyNumberMan_2:
	goto RadioTower_1F_EventScript_LuckyNumberMan_GameEnded
	goto RadioTower_1F_EventScript_LuckyNumberMan_1

RadioTower_1F_EventScript_LuckyNumberMan_7:
	msgbox RadioTower_1F_EventScript_LuckyNumberMan_Text_4
	goto RadioTower_1F_EventScript_LuckyNumberMan_6

RadioTower_1F_EventScript_LuckyNumberMan_11:
	msgbox RadioTower_1F_EventScript_LuckyNumberMan_Text_5
	goto RadioTower_1F_EventScript_LuckyNumberMan_10

RadioTower_1F_EventScript_LuckyNumberMan_16:
	msgbox RadioTower_1F_EventScript_LuckyNumberMan_Text_7
	goto RadioTower_1F_EventScript_LuckyNumberMan_14

RadioTower_1F_EventScript_LuckyNumberMan_17:
	msgbox RadioTower_1F_EventScript_LuckyNumberMan_Text_8
	goto RadioTower_1F_EventScript_LuckyNumberMan_14

RadioTower_1F_EventScript_LuckyNumberMan_18:
	msgbox RadioTower_1F_EventScript_LuckyNumberMan_Text_9
	goto RadioTower_1F_EventScript_LuckyNumberMan_14

RadioTower_1F_EventScript_LuckyNumberMan_20:
	goto RadioTower_1F_EventScript_LuckyNumberMan_NoRoomForPrize
	goto RadioTower_1F_EventScript_LuckyNumberMan_19


RadioTower_1F_Movement_LuckyNumberManToPC:
	walk_right
	face_up
	step_end

RadioTower_1F_Movement_LuckyNumberManToPlayer:
	walk_left
	face_up
	step_end

RadioTower_1F_EventScript_LuckyNumberMan_NoRoomForPrize::
	msgbox RadioTower_1F_EventScript_LuckyNumberMan_NoRoomForPrize_Text_0
	release
	return


RadioTower_1F_EventScript_LuckyNumberMan_GameEnded::
	msgbox RadioTower_1F_EventScript_LuckyNumberMan_GameEnded_Text_0
	release
	return


RadioTower_1F_EventScript_RadioCardWoman::
	lock
	faceplayer
	goto_if_set FLAG_SYS_HAS_RADIO_CARD, RadioTower_1F_EventScript_RadioCardWoman_2
RadioTower_1F_EventScript_RadioCardWoman_1:
	msgbox RadioTower_1F_EventScript_RadioCardWoman_Text_0, MSGBOX_YESNO
	compare VAR_RESULT, YES
	goto_if_eq RadioTower_1F_EventScript_RadioCardWoman_5
	msgbox RadioTower_1F_EventScript_RadioCardWoman_Text_10
RadioTower_1F_EventScript_RadioCardWoman_4:
	release
	return

RadioTower_1F_EventScript_RadioCardWoman_2:
	goto RadioTower_1F_EventScript_RadioCardWoman_EndQuiz
	goto RadioTower_1F_EventScript_RadioCardWoman_1

RadioTower_1F_EventScript_RadioCardWoman_5:
	msgbox RadioTower_1F_EventScript_RadioCardWoman_Text_1, MSGBOX_YESNO
	compare VAR_RESULT, YES
	goto_if_eq RadioTower_1F_EventScript_RadioCardWoman_9
RadioTower_1F_EventScript_RadioCardWoman_8:
	msgbox RadioTower_1F_EventScript_RadioCardWoman_Text_9
	goto RadioTower_1F_EventScript_RadioCardWoman_4

RadioTower_1F_EventScript_RadioCardWoman_9:
	playse SE_DING_DONG
	waitse
	msgbox RadioTower_1F_EventScript_RadioCardWoman_Text_2, MSGBOX_YESNO
	compare VAR_RESULT, YES
	goto_if_eq RadioTower_1F_EventScript_RadioCardWoman_11
	goto RadioTower_1F_EventScript_RadioCardWoman_8

RadioTower_1F_EventScript_RadioCardWoman_11:
	playse SE_DING_DONG
	waitse
	msgbox RadioTower_1F_EventScript_RadioCardWoman_Text_3, MSGBOX_YESNO
	compare VAR_RESULT, NO
	goto_if_eq RadioTower_1F_EventScript_RadioCardWoman_13
	goto RadioTower_1F_EventScript_RadioCardWoman_8

RadioTower_1F_EventScript_RadioCardWoman_13:
	playse SE_DING_DONG
	waitse
	msgbox RadioTower_1F_EventScript_RadioCardWoman_Text_4, MSGBOX_YESNO
	compare VAR_RESULT, YES
	goto_if_eq RadioTower_1F_EventScript_RadioCardWoman_15
	goto RadioTower_1F_EventScript_RadioCardWoman_8

RadioTower_1F_EventScript_RadioCardWoman_15:
	playse SE_DING_DONG
	waitse
	msgbox RadioTower_1F_EventScript_RadioCardWoman_Text_5, MSGBOX_YESNO
	compare VAR_RESULT, NO
	goto_if_eq RadioTower_1F_EventScript_RadioCardWoman_17
	goto RadioTower_1F_EventScript_RadioCardWoman_8

RadioTower_1F_EventScript_RadioCardWoman_17:
	playse SE_DING_DONG
	waitse
	msgbox RadioTower_1F_EventScript_RadioCardWoman_Text_6
	textcolor MSG_COLOR_BLACK
	playfanfare MUS_OBTAIN_ITEM
	setflag FLAG_SYS_HAS_RADIO_CARD
	message RadioTower_1F_EventScript_RadioCardWoman_Text_7
	waitfanfare
	msgbox RadioTower_1F_EventScript_RadioCardWoman_Text_8
	textcolor MSG_COLOR_PREV
	goto RadioTower_1F_EventScript_RadioCardWoman_EndQuiz
	goto RadioTower_1F_EventScript_RadioCardWoman_8


RadioTower_1F_EventScript_RadioCardWoman_EndQuiz::
	msgbox RadioTower_1F_EventScript_RadioCardWoman_EndQuiz_Text_0
	release
	return


RadioTower_1F_EventScript_MaryLoverBoy::
	msgbox RadioTower_1F_EventScript_MaryLoverBoy_Text_0, MSGBOX_NPC
	return


RadioTower_1F_EventScript_BenLoverGirl::
	msgbox RadioTower_1F_EventScript_BenLoverGirl_Text_0, MSGBOX_NPC
	return


RadioTower_1F_EventScript_DirectorySign::
	msgbox RadioTower_1F_EventScript_DirectorySign_Text_0, MSGBOX_SIGN
	return


RadioTower_1F_EventScript_LuckyChannelSign::
	msgbox RadioTower_1F_EventScript_LuckyChannelSign_Text_0, MSGBOX_SIGN
	return


RadioTower_1F_EventScript_Receptionist_Text_0:
	.string "Hello. I'm sorry, but we're not\n"
	.string "offering any tours today.$"

RadioTower_1F_EventScript_Receptionist_Text_1:
	.string "Welcome!$"

RadioTower_1F_EventScript_LuckyNumberMan_Text_0:
	.string "Hi, are you here for the LUCKY\n"
	.string "NUMBER SHOW?\p"
	.string "Want me to check the ID numbers\n"
	.string "of your POKéMON?\p"
	.string "If you get lucky, you win a prize.$"

RadioTower_1F_EventScript_LuckyNumberMan_Text_1:
	.string "This week's ID number is {STR_VAR_1}.$"

RadioTower_1F_EventScript_LuckyNumberMan_Text_2:
	.string "Let's see if you have a match.$"

RadioTower_1F_EventScript_LuckyNumberMan_Text_3:
	.string "…{PAUSE 0x0F}{PAUSE 0x0F}{PAUSE 0x0F}{PAUSE 0x0F}…$"

RadioTower_1F_EventScript_LuckyNumberMan_Text_4:
	.string "Nope, none of your ID numbers match.$"

RadioTower_1F_EventScript_LuckyNumberMan_Text_5:
	.string "The ID number of your party's\n"
	.string "{STR_VAR_1} matches the LUCKY NUMBER!$"

RadioTower_1F_EventScript_LuckyNumberMan_Text_6:
	.string "The ID number of your PC BOX's\n"
	.string "{STR_VAR_1} matches the LUCKY NUMBER!$"

RadioTower_1F_EventScript_LuckyNumberMan_Text_7:
	.string "Wow! You have a perfect match of\n"
	.string "all five numbers!\p"
	.string "We have a grand prize winner!\p"
	.string "You have won a MASTER BALL!$"

RadioTower_1F_EventScript_LuckyNumberMan_Text_8:
	.string "Hey! You've matched the last three\n"
	.string "numbers!\p"
	.string "You've won second prize,\n"
	.string "an EXP. SHARE!$"

RadioTower_1F_EventScript_LuckyNumberMan_Text_9:
	.string "Ooh, you've matched the last two\n"
	.string "numbers.\p"
	.string "You've won third prize, a PP UP.$"

RadioTower_1F_EventScript_LuckyNumberMan_NoRoomForPrize_Text_0:
	.string "You've got no room for your prize.\n"
	.string "Make room and come back right away!$"

RadioTower_1F_EventScript_LuckyNumberMan_GameEnded_Text_0:
	.string "Please come back next week for\n"
	.string "the next LUCKY NUMBER.$"

RadioTower_1F_EventScript_RadioCardWoman_Text_0:
	.string "We have a special quiz campaign\n"
	.string "going on right now.\p"
	.string "Answer five questions correctly\n"
	.string "to win a RADIO CARD.\p"
	.string "Slide it into your POKéGEAR to play\n"
	.string "the radio anytime, anywhere.\p"
	.string "Would you like to take the quiz?$"

RadioTower_1F_EventScript_RadioCardWoman_Text_1:
	.string "Question 1:\p"
	.string "Is there a POKéMON that appears\n"
	.string "only in the morning?$"

RadioTower_1F_EventScript_RadioCardWoman_Text_2:
	.string "Correct!\n"
	.string "Question 2:\p"
	.string "Is this statement correct?\n"
	.string "“You can't buy a BERRY at a MART.”$"

RadioTower_1F_EventScript_RadioCardWoman_Text_3:
	.string "Bull's-eye!\n"
	.string "Question 3:\p"
	.string "Does HM01 contain the move FLASH?$"

RadioTower_1F_EventScript_RadioCardWoman_Text_4:
	.string "So far so good!\n"
	.string "Question 4:\p"
	.string "Is FALKNER the VIOLET GYM LEADER\n"
	.string "who uses BIRD POKéMON?$"

RadioTower_1F_EventScript_RadioCardWoman_Text_5:
	.string "Wow! Right again!\n"
	.string "Here's the final question:\p"
	.string "Do GOLDENROD GAME CORNER's slots\n"
	.string "have CHARMANDER on their reels?$"

RadioTower_1F_EventScript_RadioCardWoman_Text_6:
	.string "Bingo! You got it!\n"
	.string "Congratulations!\p"
	.string "Here's your prize, a RADIO CARD!$"

RadioTower_1F_EventScript_RadioCardWoman_Text_7:
	.string "{PLAYER} received the RADIO CARD\n"
	.string "from the receptionist.$"

RadioTower_1F_EventScript_RadioCardWoman_Text_8:
	.string "{PLAYER}'s POKéGEAR can now double\n"
	.string "as a radio!$"

RadioTower_1F_EventScript_RadioCardWoman_Text_9:
	.string "Oh, dear.\n"
	.string "Sorry, but you got it wrong.\l"
	.string "Please try again!$"

RadioTower_1F_EventScript_RadioCardWoman_Text_10:
	.string "Oh.\n"
	.string "I see.\p"
	.string "Please come back and see me if\n"
	.string "you change your mind.$"

RadioTower_1F_EventScript_RadioCardWoman_EndQuiz_Text_0:
	.string "Please tune in to our radio shows.$"

RadioTower_1F_EventScript_MaryLoverBoy_Text_0:
	.string "I love MARY, from POKéMON TALK.\p"
	.string "I only know what she sounds like,\n"
	.string "though.$"

RadioTower_1F_EventScript_BenLoverGirl_Text_0:
	.string "BEN is a fabulous DJ.\n"
	.string "His sweet voice makes me melt!$"

RadioTower_1F_EventScript_DirectorySign_Text_0:
	.string "1F RECEPTION\n"
	.string "2F SALES\l"
	.string "3F PERSONNEL\l"
	.string "4F PRODUCTION\l"
	.string "5F DIRECTOR'S OFFICE$"

RadioTower_1F_EventScript_LuckyChannelSign_Text_0:
	.string "LUCKY CHANNEL!\n"
	.string "Win with POKéMON ID numbers!\p"
	.string "Trade your POKéMON to collect\n"
	.string "different ID numbers!$"
