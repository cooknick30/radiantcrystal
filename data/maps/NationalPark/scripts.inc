NationalPark_MapScripts::
	.byte 0


NationalParkLassScript::
	msgbox NationalParkLassScript_Text_0, MSGBOX_NPC
	return


NationalParkPokefanFScript::
	msgbox NationalParkPokefanFScript_Text_0, MSGBOX_NPC
	return


NationalParkYoungster1Script::
	msgbox NationalParkYoungster1Script_Text_0, MSGBOX_NPC
	return


NationalParkYoungster2Script::
	msgbox NationalParkYoungster2Script_Text_0, MSGBOX_NPC
	return


NationalParkTeacher2Script::
	msgbox NationalParkTeacher2Script_Text_0, MSGBOX_NPC
	return


NationalParkParlyzHeal::
	finditem ITEM_PARALYZE_HEAL
	return


NationalParkTMDig::
	finditem ITEM_TM28_DIG
	return


NationalParkRelaxationSquareSign::
	msgbox NationalParkRelaxationSquareSign_Text_0, MSGBOX_SIGN
	return


NationalParkBattleNoticeSign::
	msgbox NationalParkBattleNoticeSign_Text_0, MSGBOX_SIGN
	return


NationalParkTrainerTipsSign::
	msgbox NationalParkTrainerTipsSign_Text_0, MSGBOX_SIGN
	return


NationalParkTeacher1Script::
	lock
	faceplayer
	goto_if_set FLAG_GOT_QUICK_CLAW, NationalParkTeacher1Script_GotQuickClaw
	message NationalParkTeacher1Text
	waitmessage
	waitbuttonpress
	giveitem ITEM_QUICK_CLAW, 1
	compare VAR_RESULT, FALSE
	goto_if_eq NationalParkTeacher1Script_NoRoom
	setflag FLAG_GOT_QUICK_CLAW
	goto NationalParkTeacher1Script_GotQuickClaw

NationalParkTeacher1Script_GotQuickClaw::
	message NationalParkTeacher1Text_GotQuickClaw
	waitmessage
	waitbuttonpress
	goto NationalParkTeacher1Script_NoRoom

NationalParkTeacher1Text:
	.string "Pay attention,\n"
	.string "please!\p"
	.string "…Oops, I have to\n"
	.string "quit thinking like\p"
	.string "a teacher all the\n"
	.string "time.\p"
	.string "You must be a\n"
	.string "POKéMON trainer.\p"
	.string "Since you're work-\n"
	.string "ing so hard, I\p"
	.string "want you to have\n"
	.string "this.$"

NationalParkTeacher1Script_NoRoom::
	closemessage
	releaseall
	end

NationalParkTeacher1Text_GotQuickClaw:
	.string "Let a POKéMON hold\n"
	.string "that QUICK CLAW.\p"
	.string "Sometimes it will\n"
	.string "strike first\l"
	.string "during battle.$"

NationalParkPersian::
	lock
	faceplayer
	message NationalParkPersianText
	waitmessage
	playmoncry SPECIES_PERSIAN, 0
	waitbuttonpress
	closemessage
	releaseall
	end

NationalParkPersianText:
	.string "PERSIAN: Fufushaa!$"

NationalPark_TrainerSchoolboyJack1::
	trainerbattle_single TRAINER_JACK, NationalPark_SchoolboyJack1SeenText, NationalPark_SchoolboyJack1BeatenText
	goto NationalPark_TrainerSchoolboyJack1_Script

NationalPark_SchoolboyJack1SeenText:
	.string "The world of\n"
	.string "POKéMON is deep.\p"
	.string "There are still\n"
	.string "lots of things we\l"
	.string "don't know.\p"
	.string "But I know more\n"
	.string "than you do!$"

NationalPark_SchoolboyJack1BeatenText:
	.string "Wha-wha-what?$"

NationalPark_TrainerSchoolboyJack1_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_SCHOOLBOY_JACK
	goto_if_set FLAG_ENGINE_JACK_READY_FOR_REMATCH, NationalPark_TrainerSchoolboyJack1_Rematch
	@ TODO: checkcellnum PHONE_SCHOOLBOY_JACK
	goto_if_set FLAG_ENGINE_JACK_READY_FOR_REMATCH, NationalPark_TrainerSchoolboyJack1_NumberAccepted
	goto_if_set FLAG_JACK_ASKED_FOR_PHONE_NUMBER, NationalPark_TrainerSchoolboyJack1_AskAgain
	message NationalPark_SchoolboyJackTradeMonText
	waitmessage
	waitbuttonpress
	setflag FLAG_JACK_ASKED_FOR_PHONE_NUMBER
	call NationalPark_TrainerSchoolboyJack1_AskNumber1_Call
	goto NationalPark_TrainerSchoolboyJack1_RequestNumber

NationalPark_TrainerSchoolboyJack1_Rematch::
	call NationalPark_TrainerSchoolboyJack1_RematchStd_Call
	@ TODO: readmem wJackFightCount
	compare VAR_RESULT, 4
	goto_if_eq NationalPark_TrainerSchoolboyJack1_Fight4
	compare VAR_RESULT, 3
	goto_if_eq NationalPark_TrainerSchoolboyJack1_Fight3
	compare VAR_RESULT, 2
	goto_if_eq NationalPark_TrainerSchoolboyJack1_Fight2
	compare VAR_RESULT, 1
	goto_if_eq NationalPark_TrainerSchoolboyJack1_Fight1
	compare VAR_RESULT, 0
	goto_if_eq NationalPark_TrainerSchoolboyJack1_LoadFight0
	goto NationalPark_TrainerSchoolboyJack1_Fight4

NationalPark_TrainerSchoolboyJack1_NumberAccepted::
	goto Crystal_Std_NumberAcceptedMScript

NationalPark_TrainerSchoolboyJack1_AskAgain::
	call NationalPark_TrainerSchoolboyJack1_AskNumber2_Call
	goto NationalPark_TrainerSchoolboyJack1_RequestNumber

NationalPark_SchoolboyJackTradeMonText:
	.string "There is a lot\n"
	.string "to learn.\p"
	.string "For example…\p"
	.string "There are 50 kinds\n"
	.string "of TMs.\p"
	.string "Traded POKéMON\n"
	.string "level up faster.$"

NationalPark_TrainerSchoolboyJack1_AskNumber1_Call::
	goto Crystal_Std_AskNumber1MScript_Call

NationalPark_TrainerName_JACK1:
	.string "JACK$"

NationalPark_TrainerSchoolboyJack1_RequestNumber::
	@ TODO: askforphonenumber PHONE_SCHOOLBOY_JACK
	compare VAR_RESULT, 1
	goto_if_eq NationalPark_TrainerSchoolboyJack1_PhoneFull
	compare VAR_RESULT, 2
	goto_if_eq NationalPark_TrainerSchoolboyJack1_NumberDeclined
	bufferstring 0, NationalPark_TrainerName_JACK1
	call NationalPark_TrainerSchoolboyJack1_RegisteredNumber_Call
	goto NationalPark_TrainerSchoolboyJack1_NumberAccepted

NationalPark_TrainerSchoolboyJack1_RematchStd_Call::
	goto Crystal_Std_RematchMScript_Call

NationalPark_TrainerSchoolboyJack1_Fight4::
	goto_if_set FLAG_RESTORED_POWER_TO_KANTO, NationalPark_TrainerSchoolboyJack1_LoadFight4
	goto NationalPark_TrainerSchoolboyJack1_Fight3

NationalPark_TrainerSchoolboyJack1_Fight3::
	goto_if_set FLAG_BEAT_ELITE_FOUR, NationalPark_TrainerSchoolboyJack1_LoadFight3
	goto NationalPark_TrainerSchoolboyJack1_Fight2

NationalPark_TrainerSchoolboyJack1_Fight2::
	goto_if_set FLAG_CLEARED_RADIO_TOWER, NationalPark_TrainerSchoolboyJack1_LoadFight2
	goto NationalPark_TrainerSchoolboyJack1_Fight1

NationalPark_TrainerSchoolboyJack1_Fight1::
	goto_if_set FLAG_ENGINE_FLYPOINT_OLIVINE, NationalPark_TrainerSchoolboyJack1_LoadFight1
	goto NationalPark_TrainerSchoolboyJack1_LoadFight0

NationalPark_TrainerSchoolboyJack1_LoadFight0::
	trainerbattle_no_intro TRAINER_JACK, Crystal_Text_Empty
	@ TODO: loadmem wJackFightCount, 1
	clearflag FLAG_ENGINE_JACK_READY_FOR_REMATCH
	releaseall
	end

NationalPark_TrainerSchoolboyJack1_AskNumber2_Call::
	goto Crystal_Std_AskNumber2MScript_Call

NationalPark_TrainerSchoolboyJack1_PhoneFull::
	goto Crystal_Std_PhoneFullMScript

NationalPark_TrainerSchoolboyJack1_NumberDeclined::
	goto Crystal_Std_NumberDeclinedMScript

NationalPark_TrainerSchoolboyJack1_RegisteredNumber_Call::
	goto Crystal_Std_RegisteredNumberMScript_Call

NationalPark_TrainerSchoolboyJack1_LoadFight4::
	trainerbattle_no_intro TRAINER_SCHOOLBOY_JACK_5, Crystal_Text_Empty
	clearflag FLAG_ENGINE_JACK_READY_FOR_REMATCH
	releaseall
	end

NationalPark_TrainerSchoolboyJack1_LoadFight3::
	trainerbattle_no_intro TRAINER_SCHOOLBOY_JACK_4, Crystal_Text_Empty
	@ TODO: loadmem wJackFightCount, 4
	clearflag FLAG_ENGINE_JACK_READY_FOR_REMATCH
	releaseall
	end

NationalPark_TrainerSchoolboyJack1_LoadFight2::
	trainerbattle_no_intro TRAINER_SCHOOLBOY_JACK_3, Crystal_Text_Empty
	@ TODO: loadmem wJackFightCount, 3
	clearflag FLAG_ENGINE_JACK_READY_FOR_REMATCH
	releaseall
	end

NationalPark_TrainerSchoolboyJack1_LoadFight1::
	trainerbattle_no_intro TRAINER_SCHOOLBOY_JACK_2, Crystal_Text_Empty
	@ TODO: loadmem wJackFightCount, 2
	clearflag FLAG_ENGINE_JACK_READY_FOR_REMATCH
	releaseall
	end

NationalPark_TrainerPokefanfBeverly1::
	trainerbattle_single TRAINER_BEVERLY, NationalPark_PokefanfBeverly1SeenText, NationalPark_PokefanfBeverly1BeatenText
	goto NationalPark_TrainerPokefanfBeverly1_Script

NationalPark_PokefanfBeverly1SeenText:
	.string "My POKéMON are\n"
	.string "simply darling.\p"
	.string "Let me tell you\n"
	.string "how proud my\l"
	.string "darlings make me.$"

NationalPark_PokefanfBeverly1BeatenText:
	.string "I can beat you in\n"
	.string "pride, but…$"

NationalPark_TrainerPokefanfBeverly1_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_POKEFAN_BEVERLY
	goto_if_set FLAG_ENGINE_BEVERLY_HAS_NUGGET, NationalPark_TrainerPokefanfBeverly1_GiveNugget
	@ TODO: checkcellnum PHONE_POKEFAN_BEVERLY
	goto_if_set FLAG_ENGINE_BEVERLY_HAS_NUGGET, NationalPark_TrainerPokefanfBeverly1_NumberAccepted
	@ TODO: checkpoke MARILL
	goto_if_unset FLAG_ENGINE_BEVERLY_HAS_NUGGET, NationalPark_TrainerPokefanfBeverly1_NoMarill
	goto_if_set FLAG_BEVERLY_ASKED_FOR_PHONE_NUMBER, NationalPark_TrainerPokefanfBeverly1_AskAgain
	message NationalPark_PokefanBeverlyCuteMonText
	waitmessage
	waitbuttonpress
	setflag FLAG_BEVERLY_ASKED_FOR_PHONE_NUMBER
	call NationalPark_TrainerPokefanfBeverly1_AskNumber1_Call
	goto NationalPark_TrainerPokefanfBeverly1_RequestNumber

NationalPark_TrainerPokefanfBeverly1_GiveNugget::
	call NationalPark_TrainerPokefanfBeverly1_Gift_Call
	giveitem ITEM_NUGGET, 1
	compare VAR_RESULT, FALSE
	goto_if_eq NationalPark_TrainerPokefanfBeverly1_NoRoom
	clearflag FLAG_ENGINE_BEVERLY_HAS_NUGGET
	goto NationalPark_TrainerPokefanfBeverly1_NumberAccepted

NationalPark_TrainerPokefanfBeverly1_NumberAccepted::
	goto Crystal_Std_NumberAcceptedFScript

NationalPark_TrainerPokefanfBeverly1_NoMarill::
	message NationalPark_PokefanFBeverlyMarillFriendText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

NationalPark_TrainerPokefanfBeverly1_AskAgain::
	call NationalPark_TrainerPokefanfBeverly1_AskNumber2_Call
	goto NationalPark_TrainerPokefanfBeverly1_RequestNumber

NationalPark_PokefanBeverlyCuteMonText:
	.string "I must say, your\n"
	.string "POKéMON are quite\l"
	.string "cute, too.$"

NationalPark_TrainerPokefanfBeverly1_AskNumber1_Call::
	goto Crystal_Std_AskNumber1FScript_Call

NationalPark_TrainerName_BEVERLY1:
	.string "BEVERLY$"

NationalPark_TrainerPokefanfBeverly1_RequestNumber::
	@ TODO: askforphonenumber PHONE_POKEFAN_BEVERLY
	compare VAR_RESULT, 1
	goto_if_eq NationalPark_TrainerPokefanfBeverly1_PhoneFull
	compare VAR_RESULT, 2
	goto_if_eq NationalPark_TrainerPokefanfBeverly1_NumberDeclined
	bufferstring 0, NationalPark_TrainerName_BEVERLY1
	call NationalPark_TrainerPokefanfBeverly1_RegisteredNumber_Call
	goto NationalPark_TrainerPokefanfBeverly1_NumberAccepted

NationalPark_TrainerPokefanfBeverly1_Gift_Call::
	goto Crystal_Std_GiftFScript_Call

NationalPark_TrainerPokefanfBeverly1_NoRoom::
	goto NationalPark_TrainerPokefanfBeverly1_PackFull

NationalPark_PokefanFBeverlyMarillFriendText:
	.string "My friend keeps a\n"
	.string "MARILL!\p"
	.string "I find them very\n"
	.string "endearing.\p"
	.string "Oh, I wish for a\n"
	.string "MARILL of my own…$"

NationalPark_TrainerPokefanfBeverly1_AskNumber2_Call::
	goto Crystal_Std_AskNumber2FScript_Call

NationalPark_TrainerPokefanfBeverly1_PhoneFull::
	goto Crystal_Std_PhoneFullFScript

NationalPark_TrainerPokefanfBeverly1_NumberDeclined::
	goto Crystal_Std_NumberDeclinedFScript

NationalPark_TrainerPokefanfBeverly1_RegisteredNumber_Call::
	goto Crystal_Std_RegisteredNumberFScript_Call

NationalPark_TrainerPokefanfBeverly1_PackFull::
	goto Crystal_Std_PackFullFScript

NationalPark_TrainerPokefanmWilliam::
	trainerbattle_single TRAINER_WILLIAM, NationalPark_PokefanmWilliamSeenText, NationalPark_PokefanmWilliamBeatenText
	goto NationalPark_TrainerPokefanmWilliam_Script

NationalPark_PokefanmWilliamSeenText:
	.string "We adore our POKé-\n"
	.string "MON, even if they\l"
	.string "dislike us.\p"
	.string "That's what being\n"
	.string "a FAN is about.$"

NationalPark_PokefanmWilliamBeatenText:
	.string "M-my POKéMON!$"

NationalPark_TrainerPokefanmWilliam_Script::
	message NationalPark_PokefanmWilliamAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

NationalPark_PokefanmWilliamAfterBattleText:
	.string "I lost the battle,\n"
	.string "but my POKéMON win\p"
	.string "the prize for\n"
	.string "being most lovely.$"

NationalPark_TrainerLassKrise::
	trainerbattle_single TRAINER_KRISE, NationalPark_LassKriseSeenText, NationalPark_LassKriseBeatenText
	goto NationalPark_TrainerLassKrise_Script

NationalPark_LassKriseSeenText:
	.string "Hello? Why are you\n"
	.string "staring at me?\p"
	.string "Oh, a battle?$"

NationalPark_LassKriseBeatenText:
	.string "…Hmmm…$"

NationalPark_TrainerLassKrise_Script::
	message NationalPark_LassKriseAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

NationalPark_LassKriseAfterBattleText:
	.string "I thought you were\n"
	.string "staring at me\l"
	.string "because I'm cute!$"

NationalParkGameboyKidScript::
	lock
	faceplayer
	message NationalParkGameboyKidText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 13, DIR_SOUTH
	releaseall
	end

NationalParkGameboyKidText:
	.string "I'm printing out\n"
	.string "my POKéDEX.\p"
	.string "You can also print\n"
	.string "out stuff like\p"
	.string "MAIL and your PC\n"
	.string "BOXES.$"

NationalParkLassScript_Text_0:
	.string "Look! Check out my\n"
	.string "bag!\p"
	.string "I printed out my\n"
	.string "favorites from my\p"
	.string "POKéDEX and stuck\n"
	.string "them on my bag.$"

NationalParkPokefanFScript_Text_0:
	.string "This is MAIL I got\n"
	.string "from my daughter.\l"
	.string "It cheers me up.$"

NationalParkYoungster1Script_Text_0:
	.string "I'm playing with\n"
	.string "stickers I printed\l"
	.string "from my POKéDEX.$"

NationalParkYoungster2Script_Text_0:
	.string "I get the other\n"
	.string "guy's POKéDEX\l"
	.string "sticker if I win.$"

NationalParkTeacher2Script_Text_0:
	.string "I take walks in\n"
	.string "the PARK, but I\p"
	.string "never go into the\n"
	.string "grass.\p"
	.string "Trainers always\n"
	.string "want to battle…$"

NationalParkRelaxationSquareSign_Text_0:
	.string "RELAXATION SQUARE\n"
	.string "NATIONAL PARK$"

NationalParkBattleNoticeSign_Text_0:
	.string "What is this\n"
	.string "notice?\p"
	.string "Please battle only\n"
	.string "in the grass.\p"
	.string "NATIONAL PARK\n"
	.string "WARDEN'S OFFICE$"

NationalParkTrainerTipsSign_Text_0:
	.string "TRAINER TIPS\p"
	.string "Print out MAIL by\n"
	.string "opening it then\l"
	.string "pressing START.$"
