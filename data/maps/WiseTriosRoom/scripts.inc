WiseTriosRoom_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, WiseTriosRoomWiseTrioCallback_Callback
	.byte 0


WiseTriosRoomSage1Script::
	msgbox WiseTriosRoomSage1Script_Text_0, MSGBOX_NPC
	return


WiseTriosRoomSage2Script::
	msgbox WiseTriosRoomSage2Script_Text_0, MSGBOX_NPC
	return


WiseTriosRoomSage3Script::
	msgbox WiseTriosRoomSage3Script_Text_0, MSGBOX_NPC
	return


WiseTriosRoomWiseTrioCallback_Callback::
	goto_if_set FLAG_FOUGHT_SUICUNE, WiseTriosRoomWiseTrioCallback_NoWiseTrio_Callback
	goto_if_set FLAG_KOJI_ALLOWS_YOU_PASSAGE_TO_TIN_TOWER, WiseTriosRoomWiseTrioCallback_WiseTrio2_Callback
	@ TODO: checkitem CLEAR_BELL
	setvar VAR_RESULT, FALSE
	compare VAR_RESULT, FALSE
	goto_if_ne WiseTriosRoomWiseTrioCallback_WiseTrio2_Callback
	clearflag FLAG_WISE_TRIOS_ROOM_WISE_TRIO_1
	setflag FLAG_WISE_TRIOS_ROOM_WISE_TRIO_2
	end

WiseTriosRoomWiseTrioCallback_NoWiseTrio_Callback::
	setflag FLAG_WISE_TRIOS_ROOM_WISE_TRIO_1
	setflag FLAG_WISE_TRIOS_ROOM_WISE_TRIO_2
	end

WiseTriosRoomWiseTrioCallback_WiseTrio2_Callback::
	setflag FLAG_WISE_TRIOS_ROOM_WISE_TRIO_1
	clearflag FLAG_WISE_TRIOS_ROOM_WISE_TRIO_2
	end

WiseTriosRoom_TrainerSageGaku::
	trainerbattle_single TRAINER_SAGE_GAKU, WiseTriosRoom_SageGakuSeenText, WiseTriosRoom_SageGakuBeatenText
	goto WiseTriosRoom_TrainerSageGaku_Script

WiseTriosRoom_SageGakuSeenText:
	.string "Legend has it that\n"
	.string "upon the emergence\p"
	.string "of a trainer who\n"
	.string "has the ability to\p"
	.string "touch the souls of\n"
	.string "POKéMON, a POKéMON\p"
	.string "will come forth to\n"
	.string "put that trainer\p"
	.string "to test at the TIN\n"
	.string "TOWER.\p"
	.string "The legend has\n"
	.string "come true!\p"
	.string "The legendary\n"
	.string "POKéMON SUICUNE\l"
	.string "has arrived!\p"
	.string "We, the WISE TRIO,\n"
	.string "shall test your\p"
	.string "worthiness to go\n"
	.string "inside!$"

WiseTriosRoom_SageGakuBeatenText:
	.string "Stronger than we\n"
	.string "thought? Perhaps…$"

WiseTriosRoom_TrainerSageGaku_Script::
	message WiseTriosRoom_SageGakuAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

WiseTriosRoom_SageGakuAfterBattleText:
	.string "Ah, so it is you\n"
	.string "who claim to have\p"
	.string "seen SUICUNE,\n"
	.string "ENTEI and RAIKOU\l"
	.string "while they slept?\p"
	.string "Unbelievable!\p"
	.string "Legend has it that\n"
	.string "they can't be seen\l"
	.string "while they sleep…$"

WiseTriosRoom_TrainerSageMasa::
	trainerbattle_single TRAINER_SAGE_MASA, WiseTriosRoom_SageMasaSeenText, WiseTriosRoom_SageMasaBeatenText
	goto WiseTriosRoom_TrainerSageMasa_Script

WiseTriosRoom_SageMasaSeenText:
	.string "Can you be trusted\n"
	.string "with the truth?\p"
	.string "I must ascertain\n"
	.string "your worthiness.$"

WiseTriosRoom_SageMasaBeatenText:
	.string "…I will tell you\n"
	.string "the truth…$"

WiseTriosRoom_TrainerSageMasa_Script::
	message WiseTriosRoom_SageMasaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

WiseTriosRoom_SageMasaAfterBattleText:
	.string "In the past, there\n"
	.string "were two nine-tier\l"
	.string "towers here.\p"
	.string "The BRASS TOWER,\n"
	.string "which was said to\p"
	.string "awaken POKéMON,\n"
	.string "and the TIN TOWER,\p"
	.string "where POKéMON were\n"
	.string "said to rest.\p"
	.string "The view from the\n"
	.string "tops of the TOWERS\p"
	.string "must have been\n"
	.string "magnificent.\p"
	.string "At the time, an\n"
	.string "immense, silver-\p"
	.string "colored POKéMON\n"
	.string "was said to make\p"
	.string "its roost atop the\n"
	.string "BRASS TOWER.\p"
	.string "However…\p"
	.string "About 150 years\n"
	.string "ago, a lightning\p"
	.string "bolt struck one of\n"
	.string "the TOWERS.\p"
	.string "It was engulfed in\n"
	.string "flames that raged\l"
	.string "for three days.\p"
	.string "A sudden downpour\n"
	.string "finally put out\l"
	.string "the blaze.\p"
	.string "And that is how\n"
	.string "the BURNED TOWER\l"
	.string "came to be.$"

WiseTriosRoom_TrainerSageKoji::
	trainerbattle_single TRAINER_SAGE_KOJI, WiseTriosRoom_SageKojiSeenText, WiseTriosRoom_SageKojiBeatenText
	goto WiseTriosRoom_TrainerSageKoji_Script

WiseTriosRoom_SageKojiSeenText:
	.string "Let me see your\n"
	.string "power!$"

WiseTriosRoom_SageKojiBeatenText:
	.string "Too strong!\n"
	.string "Why?$"

WiseTriosRoom_TrainerSageKoji_Script::
	goto_if_set FLAG_KOJI_ALLOWS_YOU_PASSAGE_TO_TIN_TOWER, WiseTriosRoom_TrainerSageKoji_KojiAllowsPassage
	delay 20
	applymovement 6, Crystal_Movement_EmoteShock
	waitmovement 0
	message WiseTriosRoom_SageKojiAfterBattleQuestionText
	waitmessage
	waitbuttonpress
	message WiseTriosRoom_SageKojiAfterBattleSpeechText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 6, WiseTriosRoomSageAllowsPassageMovement
	waitmovement 0
	turnobject 6, DIR_NORTH
	setflag FLAG_KOJI_ALLOWS_YOU_PASSAGE_TO_TIN_TOWER
	setvar VAR_SCENE_WISE_TRIOS_ROOM, SCENE_WISETRIOSROOM_NOOP
	releaseall
	end

WiseTriosRoom_TrainerSageKoji_KojiAllowsPassage::
	message WiseTriosRoom_SageKojiAfterBattleFinalText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

WiseTriosRoom_SageKojiAfterBattleQuestionText:
	.string "You… Are you the\n"
	.string "trainer who is\p"
	.string "awaited by the\n"
	.string "legendary POKéMON?$"

WiseTriosRoom_SageKojiAfterBattleSpeechText:
	.string "I see…\p"
	.string "We, the WISE TRIO,\n"
	.string "have been given \p"
	.string "the responsibility\n"
	.string "of protecting the\p"
	.string "legendary POKéMON.\n"
	.string "We are to allow\p"
	.string "passage only to\n"
	.string "those people who\p"
	.string "possess the power\n"
	.string "and soul of truth.\p"
	.string "Please, do go on\n"
	.string "and enter the TIN\l"
	.string "TOWER ahead.\p"
	.string "SUICUNE will put\n"
	.string "you to the test.$"

WiseTriosRoomSageAllowsPassageMovement:
	walk_right
	walk_down
	step_end

WiseTriosRoom_SageKojiAfterBattleFinalText:
	.string "Please, do go on.\p"
	.string "SUICUNE will put\n"
	.string "you to the test.$"

WiseTriosRoom_CannotEnterTinTowerScript::
	lockall
	turnobject 3, DIR_NORTH
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	applymovement 3, Crystal_Movement_EmoteShock
	waitmovement 0
	@ TODO: follow PLAYER, WISETRIOSROOM_SAGE3 (no follow in this engine yet)
	applymovement OBJ_EVENT_ID_PLAYER, WiseTriosRoomSageBlocksPlayerMovement
	waitmovement 0
	@ TODO: stopfollow (no follow in this engine yet)
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	message WiseTriosRoomSage3BlocksExitText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 3, WiseTriosRoomSageReturnsMovement
	waitmovement 0
	turnobject 3, DIR_WEST
	releaseall
	end

WiseTriosRoomSageBlocksPlayerMovement:
	walk_left
	walk_left
	step_end

WiseTriosRoomSage3BlocksExitText:
	.string "TIN TOWER may be\n"
	.string "entered by those\p"
	.string "bearing ECRUTEAK's\n"
	.string "GYM BADGE.\p"
	.string "However, now that\n"
	.string "SUICUNE, RAIKOU\p"
	.string "and ENTEI have\n"
	.string "arisen, I ask you\p"
	.string "to refrain from\n"
	.string "entering!$"

WiseTriosRoomSageReturnsMovement:
	walk_right
	walk_down
	step_end

WiseTriosRoomSage1Script_Text_0:
	.string "Astounding…\p"
	.string "SUICUNE, ENTEI and\n"
	.string "RAIKOU have arisen\l"
	.string "from their sleep…\p"
	.string "Is the legend\n"
	.string "coming true?$"

WiseTriosRoomSage2Script_Text_0:
	.string "We train at the\n"
	.string "BURNED TOWER, but\p"
	.string "we've never heard\n"
	.string "of a hole opening\p"
	.string "up there before.\n"
	.string "It must have been\p"
	.string "deliberately made\n"
	.string "by someone.$"

WiseTriosRoomSage3Script_Text_0:
	.string "We, the WISE TRIO,\n"
	.string "are the protectors\p"
	.string "of the legendary\n"
	.string "POKéMON.$"
