Route38_MapScripts::
	.byte 0


Route38Sign::
	msgbox Route38Sign_Text_0, MSGBOX_SIGN
	return


Route38TrainerTips::
	msgbox Route38TrainerTips_Text_0, MSGBOX_SIGN
	return


Route38_TrainerSchoolboyChad1::
	trainerbattle_single TRAINER_SCHOOLBOY_CHAD_1, Route38_SchoolboyChad1SeenText, Route38_SchoolboyChad1BeatenText
	goto Route38_TrainerSchoolboyChad1_Script

Route38_SchoolboyChad1SeenText:
	.string "Let me try some-\n"
	.string "thing I learned\l"
	.string "today.$"

Route38_SchoolboyChad1BeatenText:
	.string "I didn't study\n"
	.string "enough, I guess.$"

Route38_TrainerSchoolboyChad1_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_SCHOOLBOY_CHAD
	goto_if_set FLAG_ENGINE_CHAD_READY_FOR_REMATCH, Route38_TrainerSchoolboyChad1_ChadRematch
	@ TODO: checkcellnum PHONE_SCHOOLBOY_CHAD
	goto_if_set FLAG_ENGINE_CHAD_READY_FOR_REMATCH, Route38_TrainerSchoolboyChad1_HaveChadsNumber
	goto_if_set FLAG_CHAD_ASKED_FOR_PHONE_NUMBER, Route38_TrainerSchoolboyChad1_SecondTimeAsking
	message Route38_SchoolboyChadSoManyTestsText
	waitmessage
	waitbuttonpress
	setflag FLAG_CHAD_ASKED_FOR_PHONE_NUMBER
	call Route38_TrainerSchoolboyChad1_AskPhoneNumber1_Call
	goto Route38_TrainerSchoolboyChad1_AskToRegisterNumber

Route38_TrainerSchoolboyChad1_ChadRematch::
	call Route38_TrainerSchoolboyChad1_Rematch_Call
	@ TODO: readmem wChadFightCount
	compare VAR_RESULT, 4
	goto_if_eq Route38_TrainerSchoolboyChad1_Fight4
	compare VAR_RESULT, 3
	goto_if_eq Route38_TrainerSchoolboyChad1_Fight3
	compare VAR_RESULT, 2
	goto_if_eq Route38_TrainerSchoolboyChad1_Fight2
	compare VAR_RESULT, 1
	goto_if_eq Route38_TrainerSchoolboyChad1_Fight1
	compare VAR_RESULT, 0
	goto_if_eq Route38_TrainerSchoolboyChad1_LoadFight0
	goto Route38_TrainerSchoolboyChad1_Fight4

Route38_TrainerSchoolboyChad1_HaveChadsNumber::
	goto Crystal_Std_NumberAcceptedMScript

Route38_TrainerSchoolboyChad1_SecondTimeAsking::
	call Route38_TrainerSchoolboyChad1_AskPhoneNumber2_Call
	goto Route38_TrainerSchoolboyChad1_AskToRegisterNumber

Route38_SchoolboyChadSoManyTestsText:
	.string "I have to take so\n"
	.string "many tests, I\p"
	.string "don't have much\n"
	.string "time for POKéMON.\p"
	.string "So when I do get\n"
	.string "to play, I really\l"
	.string "concentrate.$"

Route38_TrainerSchoolboyChad1_AskPhoneNumber1_Call::
	goto Crystal_Std_AskNumber1MScript_Call

Route38_TrainerName_CHAD1:
	.string "CHAD$"

Route38_TrainerSchoolboyChad1_AskToRegisterNumber::
	@ TODO: askforphonenumber PHONE_SCHOOLBOY_CHAD
	compare VAR_RESULT, 1
	goto_if_eq Route38_TrainerSchoolboyChad1_PhoneFull
	compare VAR_RESULT, 2
	goto_if_eq Route38_TrainerSchoolboyChad1_SaidNo
	bufferstring 0, Route38_TrainerName_CHAD1
	call Route38_TrainerSchoolboyChad1_RegisteredChad_Call
	goto Route38_TrainerSchoolboyChad1_HaveChadsNumber

Route38_TrainerSchoolboyChad1_Rematch_Call::
	goto Crystal_Std_RematchMScript_Call

Route38_TrainerSchoolboyChad1_Fight4::
	goto_if_set FLAG_RESTORED_POWER_TO_KANTO, Route38_TrainerSchoolboyChad1_LoadFight4
	goto Route38_TrainerSchoolboyChad1_Fight3

Route38_TrainerSchoolboyChad1_Fight3::
	goto_if_set FLAG_BEAT_ELITE_FOUR, Route38_TrainerSchoolboyChad1_LoadFight3
	goto Route38_TrainerSchoolboyChad1_Fight2

Route38_TrainerSchoolboyChad1_Fight2::
	goto_if_set FLAG_CLEARED_RADIO_TOWER, Route38_TrainerSchoolboyChad1_LoadFight2
	goto Route38_TrainerSchoolboyChad1_Fight1

Route38_TrainerSchoolboyChad1_Fight1::
	goto_if_set FLAG_ENGINE_FLYPOINT_MAHOGANY, Route38_TrainerSchoolboyChad1_LoadFight1
	goto Route38_TrainerSchoolboyChad1_LoadFight0

Route38_TrainerSchoolboyChad1_LoadFight0::
	trainerbattle_no_intro TRAINER_SCHOOLBOY_CHAD_1, Crystal_Text_Empty
	@ TODO: loadmem wChadFightCount, 1
	clearflag FLAG_ENGINE_CHAD_READY_FOR_REMATCH
	releaseall
	end

Route38_TrainerSchoolboyChad1_AskPhoneNumber2_Call::
	goto Crystal_Std_AskNumber2MScript_Call

Route38_TrainerSchoolboyChad1_PhoneFull::
	goto Crystal_Std_PhoneFullMScript

Route38_TrainerSchoolboyChad1_SaidNo::
	goto Crystal_Std_NumberDeclinedMScript

Route38_TrainerSchoolboyChad1_RegisteredChad_Call::
	goto Crystal_Std_RegisteredNumberMScript_Call

Route38_TrainerSchoolboyChad1_LoadFight4::
	trainerbattle_no_intro TRAINER_SCHOOLBOY_CHAD_5, Crystal_Text_Empty
	clearflag FLAG_ENGINE_CHAD_READY_FOR_REMATCH
	releaseall
	end

Route38_TrainerSchoolboyChad1_LoadFight3::
	trainerbattle_no_intro TRAINER_SCHOOLBOY_CHAD_4, Crystal_Text_Empty
	@ TODO: loadmem wChadFightCount, 4
	clearflag FLAG_ENGINE_CHAD_READY_FOR_REMATCH
	releaseall
	end

Route38_TrainerSchoolboyChad1_LoadFight2::
	trainerbattle_no_intro TRAINER_SCHOOLBOY_CHAD_3, Crystal_Text_Empty
	@ TODO: loadmem wChadFightCount, 3
	clearflag FLAG_ENGINE_CHAD_READY_FOR_REMATCH
	releaseall
	end

Route38_TrainerSchoolboyChad1_LoadFight1::
	trainerbattle_no_intro TRAINER_SCHOOLBOY_CHAD_2, Crystal_Text_Empty
	@ TODO: loadmem wChadFightCount, 2
	clearflag FLAG_ENGINE_CHAD_READY_FOR_REMATCH
	releaseall
	end

Route38_TrainerLassDana1::
	trainerbattle_single TRAINER_LASS_DANA_1, Route38_LassDana1SeenText, Route38_LassDana1BeatenText
	goto Route38_TrainerLassDana1_Script

Route38_LassDana1SeenText:
	.string "You seem to be\n"
	.string "good at POKéMON.\p"
	.string "If you are, how\n"
	.string "about giving me\l"
	.string "some advice?$"

Route38_LassDana1BeatenText:
	.string "I see. So you can\n"
	.string "battle that way.$"

Route38_TrainerLassDana1_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_LASS_DANA
	goto_if_set FLAG_ENGINE_DANA_READY_FOR_REMATCH, Route38_TrainerLassDana1_DanaRematch
	goto_if_set FLAG_ENGINE_DANA_HAS_THUNDERSTONE, Route38_TrainerLassDana1_TryGiveThunderstone
	@ TODO: checkcellnum PHONE_LASS_DANA
	goto_if_set FLAG_ENGINE_DANA_HAS_THUNDERSTONE, Route38_TrainerLassDana1_NumberAccepted
	goto_if_set FLAG_DANA_ASKED_FOR_PHONE_NUMBER, Route38_TrainerLassDana1_SecondTimeAsking
	message Route38_LassDanaMoomooMilkText
	waitmessage
	waitbuttonpress
	setflag FLAG_DANA_ASKED_FOR_PHONE_NUMBER
	call Route38_TrainerLassDana1_AskNumber1F_Call
	goto Route38_TrainerLassDana1_AskForPhoneNumber

Route38_TrainerLassDana1_DanaRematch::
	call Route38_TrainerLassDana1_Rematch_Call
	@ TODO: readmem wDanaFightCount
	compare VAR_RESULT, 4
	goto_if_eq Route38_TrainerLassDana1_Fight4
	compare VAR_RESULT, 3
	goto_if_eq Route38_TrainerLassDana1_Fight3
	compare VAR_RESULT, 2
	goto_if_eq Route38_TrainerLassDana1_Fight2
	compare VAR_RESULT, 1
	goto_if_eq Route38_TrainerLassDana1_Fight1
	compare VAR_RESULT, 0
	goto_if_eq Route38_TrainerLassDana1_LoadFight0
	goto Route38_TrainerLassDana1_Fight4

Route38_TrainerLassDana1_TryGiveThunderstone::
	call Route38_TrainerLassDana1_Gift_Call
	giveitem ITEM_THUNDER_STONE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route38_TrainerLassDana1_NoRoomForThunderstone
	clearflag FLAG_ENGINE_DANA_HAS_THUNDERSTONE
	setflag FLAG_DANA_GAVE_THUNDERSTONE
	goto Route38_TrainerLassDana1_NumberAccepted

Route38_TrainerLassDana1_NumberAccepted::
	goto Crystal_Std_NumberAcceptedFScript

Route38_TrainerLassDana1_SecondTimeAsking::
	call Route38_TrainerLassDana1_AskNumber2F_Call
	goto Route38_TrainerLassDana1_AskForPhoneNumber

Route38_LassDanaMoomooMilkText:
	.string "I know something\n"
	.string "good!\p"
	.string "MOOMOO FARM's milk\n"
	.string "is famous for its\l"
	.string "flavor.$"

Route38_TrainerLassDana1_AskNumber1F_Call::
	goto Crystal_Std_AskNumber1FScript_Call

Route38_TrainerName_DANA1:
	.string "DANA$"

Route38_TrainerLassDana1_AskForPhoneNumber::
	@ TODO: askforphonenumber PHONE_LASS_DANA
	compare VAR_RESULT, 1
	goto_if_eq Route38_TrainerLassDana1_PhoneFull
	compare VAR_RESULT, 2
	goto_if_eq Route38_TrainerLassDana1_DeclinedPhoneNumber
	bufferstring 0, Route38_TrainerName_DANA1
	call Route38_TrainerLassDana1_RegisteredPhoneNumber_Call
	goto Route38_TrainerLassDana1_NumberAccepted

Route38_TrainerLassDana1_Rematch_Call::
	goto Crystal_Std_RematchFScript_Call

Route38_TrainerLassDana1_Fight4::
	goto_if_set FLAG_RESTORED_POWER_TO_KANTO, Route38_TrainerLassDana1_LoadFight4
	goto Route38_TrainerLassDana1_Fight3

Route38_TrainerLassDana1_Fight3::
	goto_if_set FLAG_BEAT_ELITE_FOUR, Route38_TrainerLassDana1_LoadFight3
	goto Route38_TrainerLassDana1_Fight2

Route38_TrainerLassDana1_Fight2::
	goto_if_set FLAG_CLEARED_RADIO_TOWER, Route38_TrainerLassDana1_LoadFight2
	goto Route38_TrainerLassDana1_Fight1

Route38_TrainerLassDana1_Fight1::
	goto_if_set FLAG_ENGINE_FLYPOINT_CIANWOOD, Route38_TrainerLassDana1_LoadFight1
	goto Route38_TrainerLassDana1_LoadFight0

Route38_TrainerLassDana1_LoadFight0::
	trainerbattle_no_intro TRAINER_LASS_DANA_1, Crystal_Text_Empty
	@ TODO: loadmem wDanaFightCount, 1
	clearflag FLAG_ENGINE_DANA_READY_FOR_REMATCH
	releaseall
	end

Route38_TrainerLassDana1_Gift_Call::
	goto Crystal_Std_GiftFScript_Call

Route38_TrainerLassDana1_NoRoomForThunderstone::
	goto Route38_TrainerLassDana1_PackFull

Route38_TrainerLassDana1_AskNumber2F_Call::
	goto Crystal_Std_AskNumber2FScript_Call

Route38_TrainerLassDana1_PhoneFull::
	goto Crystal_Std_PhoneFullFScript

Route38_TrainerLassDana1_DeclinedPhoneNumber::
	goto Crystal_Std_NumberDeclinedFScript

Route38_TrainerLassDana1_RegisteredPhoneNumber_Call::
	goto Crystal_Std_RegisteredNumberFScript_Call

Route38_TrainerLassDana1_LoadFight4::
	trainerbattle_no_intro TRAINER_LASS_DANA_5, Crystal_Text_Empty
	clearflag FLAG_ENGINE_DANA_READY_FOR_REMATCH
	releaseall
	end

Route38_TrainerLassDana1_LoadFight3::
	trainerbattle_no_intro TRAINER_LASS_DANA_4, Crystal_Text_Empty
	@ TODO: loadmem wDanaFightCount, 4
	clearflag FLAG_ENGINE_DANA_READY_FOR_REMATCH
	releaseall
	end

Route38_TrainerLassDana1_LoadFight2::
	trainerbattle_no_intro TRAINER_LASS_DANA_3, Crystal_Text_Empty
	@ TODO: loadmem wDanaFightCount, 3
	clearflag FLAG_ENGINE_DANA_READY_FOR_REMATCH
	releaseall
	end

Route38_TrainerLassDana1_LoadFight1::
	trainerbattle_no_intro TRAINER_LASS_DANA_2, Crystal_Text_Empty
	@ TODO: loadmem wDanaFightCount, 2
	clearflag FLAG_ENGINE_DANA_READY_FOR_REMATCH
	releaseall
	end

Route38_TrainerLassDana1_PackFull::
	goto Crystal_Std_PackFullFScript

Route38_TrainerBirdKeeperToby::
	trainerbattle_single TRAINER_BIRD_KEEPER_TOBY, Route38_BirdKeeperTobySeenText, Route38_BirdKeeperTobyBeatenText
	goto Route38_TrainerBirdKeeperToby_Script

Route38_BirdKeeperTobySeenText:
	.string "Fly high into the\n"
	.string "sky, my beloved\l"
	.string "bird POKéMON!$"

Route38_BirdKeeperTobyBeatenText:
	.string "I feel like just\n"
	.string "flying away now.$"

Route38_TrainerBirdKeeperToby_Script::
	message Route38_BirdKeeperTobyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route38_BirdKeeperTobyAfterBattleText:
	.string "I plan to train in\n"
	.string "CIANWOOD CITY to\p"
	.string "teach my POKéMON\n"
	.string "how to FLY.$"

Route38_TrainerBeautyValerie::
	trainerbattle_single TRAINER_BEAUTY_VALERIE, Route38_BeautyValerieSeenText, Route38_BeautyValerieBeatenText
	goto Route38_TrainerBeautyValerie_Script

Route38_BeautyValerieSeenText:
	.string "Hi! Aren't you a\n"
	.string "cute trainer!\p"
	.string "May I see your\n"
	.string "POKéMON?$"

Route38_BeautyValerieBeatenText:
	.string "I'm glad I got to\n"
	.string "see your POKéMON!$"

Route38_TrainerBeautyValerie_Script::
	message Route38_BeautyValerieAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route38_BeautyValerieAfterBattleText:
	.string "When I see POKé-\n"
	.string "MON, it seems to\l"
	.string "soothe my nerves.$"

Route38_TrainerSailorHarry::
	trainerbattle_single TRAINER_SAILOR_HARRY, Route38_SailorHarrySeenText, Route38_SailorHarryBeatenText
	goto Route38_TrainerSailorHarry_Script

Route38_SailorHarrySeenText:
	.string "I've been over-\n"
	.string "seas, so I know\p"
	.string "about all sorts of\n"
	.string "POKéMON!$"

Route38_SailorHarryBeatenText:
	.string "Your skill is\n"
	.string "world class!$"

Route38_TrainerSailorHarry_Script::
	message Route38_SailorHarryAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route38_SailorHarryAfterBattleText:
	.string "All kinds of peo-\n"
	.string "ple around the\p"
	.string "world live happily\n"
	.string "with POKéMON.$"

Route38_TrainerBeautyOlivia::
	trainerbattle_single TRAINER_BEAUTY_OLIVIA, Route38_BeautyOliviaSeenText, Route38_BeautyOliviaBeatenText
	goto Route38_TrainerBeautyOlivia_Script

Route38_BeautyOliviaSeenText:
	.string "Don't you think my\n"
	.string "POKéMON and I are\l"
	.string "beautiful?$"

Route38_BeautyOliviaBeatenText:
	.string "We drink MOOMOO\n"
	.string "MILK every day.$"

Route38_TrainerBeautyOlivia_Script::
	message Route38_BeautyOliviaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route38_BeautyOliviaAfterBattleText:
	.string "MOOMOO MILK is\n"
	.string "good for beauty\p"
	.string "and health, but\n"
	.string "inconveniently,\p"
	.string "they only sell a\n"
	.string "bottle at a time.$"

Route38Sign_Text_0:
	.string "ROUTE 38\p"
	.string "OLIVINE CITY -\n"
	.string "ECRUTEAK CITY$"

Route38TrainerTips_Text_0:
	.string "TRAINER TIPS\p"
	.string "If a POKéMON is\n"
	.string "trying to evolve,\l"
	.string "you can stop it.\p"
	.string "Press the B But-\n"
	.string "ton during evolu-\l"
	.string "tion.\p"
	.string "That startles the\n"
	.string "POKéMON and stops\l"
	.string "its evolution.$"
