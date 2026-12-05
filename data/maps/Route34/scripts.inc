Route34_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route34_EngineTransition
	.byte 0


Route34Nugget::
	finditem ITEM_NUGGET
	return


Route34Sign::
	msgbox Route34Sign_Text_0, MSGBOX_SIGN
	return


Route34TrainerTips::
	msgbox Route34TrainerTips_Text_0, MSGBOX_SIGN
	return


DayCareSign::
	msgbox DayCareSign_Text_0, MSGBOX_SIGN
	return


Route34EggCheckCallback_Callback::
	goto_if_set FLAG_ENGINE_DAY_CARE_MAN_HAS_EGG, Route34EggCheckCallback_PutDayCareManOutside_Callback
	clearflag FLAG_DAY_CARE_MAN_IN_DAY_CARE
	setflag FLAG_DAY_CARE_MAN_ON_ROUTE_34
	goto Route34EggCheckCallback_CheckMon1_Callback

Route34EggCheckCallback_PutDayCareManOutside_Callback::
	setflag FLAG_DAY_CARE_MAN_IN_DAY_CARE
	clearflag FLAG_DAY_CARE_MAN_ON_ROUTE_34
	goto Route34EggCheckCallback_CheckMon1_Callback

Route34EggCheckCallback_CheckMon1_Callback::
	goto_if_unset FLAG_ENGINE_DAY_CARE_MAN_HAS_MON, Route34EggCheckCallback_HideMon1_Callback
	clearflag FLAG_DAY_CARE_MON_1
	goto Route34EggCheckCallback_CheckMon2_Callback

Route34EggCheckCallback_HideMon1_Callback::
	setflag FLAG_DAY_CARE_MON_1
	goto Route34EggCheckCallback_CheckMon2_Callback

Route34EggCheckCallback_CheckMon2_Callback::
	goto_if_unset FLAG_ENGINE_DAY_CARE_LADY_HAS_MON, Route34EggCheckCallback_HideMon2_Callback
	clearflag FLAG_DAY_CARE_MON_2
	end

Route34EggCheckCallback_HideMon2_Callback::
	setflag FLAG_DAY_CARE_MON_2
	end

Route34_EngineTransition::
	call Route34_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION
	goto Route34EggCheckCallback_Callback

Route34_TrainerCamperTodd1::
	trainerbattle_single TRAINER_TODD, Route34_CamperTodd1SeenText, Route34_CamperTodd1BeatenText
	goto Route34_TrainerCamperTodd1_Script

Route34_CamperTodd1SeenText:
	.string "I'm confident in\n"
	.string "my ability to\l"
	.string "raise POKéMON.\p"
	.string "Want to see?$"

Route34_CamperTodd1BeatenText:
	.string "Did I screw up my\n"
	.string "training?$"

Route34_TrainerCamperTodd1_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_CAMPER_TODD
	goto_if_set FLAG_ENGINE_TODD_READY_FOR_REMATCH, Route34_TrainerCamperTodd1_Rematch
	goto_if_set FLAG_ENGINE_GOLDENROD_DEPT_STORE_SALE_IS_ON, Route34_TrainerCamperTodd1_SaleIsOn
	@ TODO: checkcellnum PHONE_CAMPER_TODD
	goto_if_set FLAG_ENGINE_GOLDENROD_DEPT_STORE_SALE_IS_ON, Route34_TrainerCamperTodd1_NumberAccepted
	goto_if_set FLAG_TODD_ASKED_FOR_PHONE_NUMBER, Route34_TrainerCamperTodd1_AskAgain
	message Route34_CamperTodd1AfterText
	waitmessage
	waitbuttonpress
	setflag FLAG_TODD_ASKED_FOR_PHONE_NUMBER
	call Route34_TrainerCamperTodd1_AskNumber_Call
	goto Route34_TrainerCamperTodd1_FinishAsk

Route34_TrainerCamperTodd1_Rematch::
	call Route34_TrainerCamperTodd1_RematchStd_Call
	@ TODO: readmem wToddFightCount
	compare VAR_RESULT, 4
	goto_if_eq Route34_TrainerCamperTodd1_Fight4
	compare VAR_RESULT, 3
	goto_if_eq Route34_TrainerCamperTodd1_Fight3
	compare VAR_RESULT, 2
	goto_if_eq Route34_TrainerCamperTodd1_Fight2
	compare VAR_RESULT, 1
	goto_if_eq Route34_TrainerCamperTodd1_Fight1
	compare VAR_RESULT, 0
	goto_if_eq Route34_TrainerCamperTodd1_LoadFight0
	goto Route34_TrainerCamperTodd1_Fight4

Route34_TrainerCamperTodd1_SaleIsOn::
	message Route34_CamperToddSaleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route34_TrainerCamperTodd1_NumberAccepted::
	goto Crystal_Std_NumberAcceptedMScript

Route34_TrainerCamperTodd1_AskAgain::
	call Route34_TrainerCamperTodd1_AskNumber2_Call
	goto Route34_TrainerCamperTodd1_FinishAsk

Route34_CamperTodd1AfterText:
	.string "Maybe I should\n"
	.string "take one to a DAY-\p"
	.string "CARE. Or maybe use\n"
	.string "some items…$"

Route34_TrainerCamperTodd1_AskNumber_Call::
	goto Crystal_Std_AskNumber1MScript_Call

Route34_TrainerName_TODD1:
	.string "TODD$"

Route34_TrainerCamperTodd1_FinishAsk::
	@ TODO: askforphonenumber PHONE_CAMPER_TODD
	compare VAR_RESULT, 1
	goto_if_eq Route34_TrainerCamperTodd1_PhoneFull
	compare VAR_RESULT, 2
	goto_if_eq Route34_TrainerCamperTodd1_NumberDeclined
	bufferstring 0, Route34_TrainerName_TODD1
	call Route34_TrainerCamperTodd1_RegisteredNumber_Call
	goto Route34_TrainerCamperTodd1_NumberAccepted

Route34_TrainerCamperTodd1_RematchStd_Call::
	goto Crystal_Std_RematchMScript_Call

Route34_TrainerCamperTodd1_Fight4::
	goto_if_set FLAG_RESTORED_POWER_TO_KANTO, Route34_TrainerCamperTodd1_LoadFight4
	goto Route34_TrainerCamperTodd1_Fight3

Route34_TrainerCamperTodd1_Fight3::
	goto_if_set FLAG_BEAT_ELITE_FOUR, Route34_TrainerCamperTodd1_LoadFight3
	goto Route34_TrainerCamperTodd1_Fight2

Route34_TrainerCamperTodd1_Fight2::
	goto_if_set FLAG_ENGINE_FLYPOINT_BLACKTHORN, Route34_TrainerCamperTodd1_LoadFight2
	goto Route34_TrainerCamperTodd1_Fight1

Route34_TrainerCamperTodd1_Fight1::
	goto_if_set FLAG_ENGINE_FLYPOINT_CIANWOOD, Route34_TrainerCamperTodd1_LoadFight1
	goto Route34_TrainerCamperTodd1_LoadFight0

Route34_TrainerCamperTodd1_LoadFight0::
	trainerbattle_no_intro TRAINER_TODD, Crystal_Text_Empty
	@ TODO: loadmem wToddFightCount, 1
	clearflag FLAG_ENGINE_TODD_READY_FOR_REMATCH
	releaseall
	end

Route34_CamperToddSaleText:
	.string "Shopping under the\n"
	.string "sky!\p"
	.string "It feels so nice\n"
	.string "up on a rooftop.$"

Route34_TrainerCamperTodd1_AskNumber2_Call::
	goto Crystal_Std_AskNumber2MScript_Call

Route34_TrainerCamperTodd1_PhoneFull::
	goto Crystal_Std_PhoneFullMScript

Route34_TrainerCamperTodd1_NumberDeclined::
	goto Crystal_Std_NumberDeclinedMScript

Route34_TrainerCamperTodd1_RegisteredNumber_Call::
	goto Crystal_Std_RegisteredNumberMScript_Call

Route34_TrainerCamperTodd1_LoadFight4::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_TODD_4, Crystal_Text_Empty
	clearflag FLAG_ENGINE_TODD_READY_FOR_REMATCH
	releaseall
	end

Route34_TrainerCamperTodd1_LoadFight3::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_TODD_3, Crystal_Text_Empty
	@ TODO: loadmem wToddFightCount, 4
	clearflag FLAG_ENGINE_TODD_READY_FOR_REMATCH
	releaseall
	end

Route34_TrainerCamperTodd1_LoadFight2::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_TODD_2, Crystal_Text_Empty
	@ TODO: loadmem wToddFightCount, 3
	clearflag FLAG_ENGINE_TODD_READY_FOR_REMATCH
	releaseall
	end

Route34_TrainerCamperTodd1_LoadFight1::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_TODD_1, Crystal_Text_Empty
	@ TODO: loadmem wToddFightCount, 2
	clearflag FLAG_ENGINE_TODD_READY_FOR_REMATCH
	releaseall
	end

Route34_TrainerYoungsterSamuel::
	trainerbattle_single TRAINER_SAMUEL, Route34_YoungsterSamuelSeenText, Route34_YoungsterSamuelBeatenText
	goto Route34_TrainerYoungsterSamuel_Script

Route34_YoungsterSamuelSeenText:
	.string "This is where I do\n"
	.string "my training!$"

Route34_YoungsterSamuelBeatenText:
	.string "Beaten by a\n"
	.string "passing stranger!$"

Route34_TrainerYoungsterSamuel_Script::
	message Route34_YoungsterSamuelAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route34_YoungsterSamuelAfterText:
	.string "I'm going to train\n"
	.string "even harder.\p"
	.string "After all, I'm\n"
	.string "trying to become\l"
	.string "a GYM LEADER.$"

Route34_TrainerYoungsterIan::
	trainerbattle_single TRAINER_IAN, Route34_YoungsterIanSeenText, Route34_YoungsterIanBeatenText
	goto Route34_TrainerYoungsterIan_Script

Route34_YoungsterIanSeenText:
	.string "I'm the best in my\n"
	.string "class at POKéMON.$"

Route34_YoungsterIanBeatenText:
	.string "No! There are bet-\n"
	.string "ter trainers…$"

Route34_TrainerYoungsterIan_Script::
	message Route34_YoungsterIanAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route34_YoungsterIanAfterText:
	.string "I'm trying hard so\n"
	.string "I can be the star\l"
	.string "in my class.$"

Route34_TrainerPicnickerGina1::
	trainerbattle_single TRAINER_GINA, Route34_PicnickerGina1SeenText, Route34_PicnickerGina1BeatenText
	goto Route34_TrainerPicnickerGina1_Script

Route34_PicnickerGina1SeenText:
	.string "Are you a trainer?\p"
	.string "Let's have a\n"
	.string "practice battle.$"

Route34_PicnickerGina1BeatenText:
	.string "Oh, no! I just\n"
	.string "can't win…$"

Route34_TrainerPicnickerGina1_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_PICNICKER_GINA
	goto_if_set FLAG_ENGINE_GINA_READY_FOR_REMATCH, Route34_TrainerPicnickerGina1_Rematch
	goto_if_set FLAG_ENGINE_GINA_HAS_LEAF_STONE, Route34_TrainerPicnickerGina1_LeafStone
	@ TODO: checkcellnum PHONE_PICNICKER_GINA
	goto_if_set FLAG_ENGINE_GINA_HAS_LEAF_STONE, Route34_TrainerPicnickerGina1_NumberAccepted
	goto_if_set FLAG_GINA_ASKED_FOR_PHONE_NUMBER, Route34_TrainerPicnickerGina1_AskAgain
	message Route34_PicnickerGina1AfterText
	waitmessage
	waitbuttonpress
	setflag FLAG_GINA_ASKED_FOR_PHONE_NUMBER
	call Route34_TrainerPicnickerGina1_AskNumber1_Call
	goto Route34_TrainerPicnickerGina1_FinishAsk

Route34_TrainerPicnickerGina1_Rematch::
	call Route34_TrainerPicnickerGina1_RematchStd_Call
	@ TODO: readmem wGinaFightCount
	compare VAR_RESULT, 4
	goto_if_eq Route34_TrainerPicnickerGina1_Fight4
	compare VAR_RESULT, 3
	goto_if_eq Route34_TrainerPicnickerGina1_Fight3
	compare VAR_RESULT, 2
	goto_if_eq Route34_TrainerPicnickerGina1_Fight2
	compare VAR_RESULT, 1
	goto_if_eq Route34_TrainerPicnickerGina1_Fight1
	compare VAR_RESULT, 0
	goto_if_eq Route34_TrainerPicnickerGina1_LoadFight0
	goto Route34_TrainerPicnickerGina1_Fight4

Route34_TrainerPicnickerGina1_LeafStone::
	call Route34_TrainerPicnickerGina1_Gift_Call
	giveitem ITEM_LEAF_STONE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route34_TrainerPicnickerGina1_BagFull
	clearflag FLAG_ENGINE_GINA_HAS_LEAF_STONE
	setflag FLAG_GINA_GAVE_LEAF_STONE
	goto Route34_TrainerPicnickerGina1_NumberAccepted

Route34_TrainerPicnickerGina1_NumberAccepted::
	goto Crystal_Std_NumberAcceptedFScript

Route34_TrainerPicnickerGina1_AskAgain::
	call Route34_TrainerPicnickerGina1_AskNumber2_Call
	goto Route34_TrainerPicnickerGina1_FinishAsk

Route34_PicnickerGina1AfterText:
	.string "You're too strong\n"
	.string "to be a practice\l"
	.string "partner.$"

Route34_TrainerPicnickerGina1_AskNumber1_Call::
	goto Crystal_Std_AskNumber1FScript_Call

Route34_TrainerName_GINA1:
	.string "GINA$"

Route34_TrainerPicnickerGina1_FinishAsk::
	@ TODO: askforphonenumber PHONE_PICNICKER_GINA
	compare VAR_RESULT, 1
	goto_if_eq Route34_TrainerPicnickerGina1_PhoneFull
	compare VAR_RESULT, 2
	goto_if_eq Route34_TrainerPicnickerGina1_NumberDeclined
	bufferstring 0, Route34_TrainerName_GINA1
	call Route34_TrainerPicnickerGina1_RegisteredNumber_Call
	goto Route34_TrainerPicnickerGina1_NumberAccepted

Route34_TrainerPicnickerGina1_RematchStd_Call::
	goto Crystal_Std_RematchFScript_Call

Route34_TrainerPicnickerGina1_Fight4::
	goto_if_set FLAG_RESTORED_POWER_TO_KANTO, Route34_TrainerPicnickerGina1_LoadFight4
	goto Route34_TrainerPicnickerGina1_Fight3

Route34_TrainerPicnickerGina1_Fight3::
	goto_if_set FLAG_BEAT_ELITE_FOUR, Route34_TrainerPicnickerGina1_LoadFight3
	goto Route34_TrainerPicnickerGina1_Fight2

Route34_TrainerPicnickerGina1_Fight2::
	goto_if_set FLAG_CLEARED_RADIO_TOWER, Route34_TrainerPicnickerGina1_LoadFight2
	goto Route34_TrainerPicnickerGina1_Fight1

Route34_TrainerPicnickerGina1_Fight1::
	goto_if_set FLAG_ENGINE_FLYPOINT_MAHOGANY, Route34_TrainerPicnickerGina1_LoadFight1
	goto Route34_TrainerPicnickerGina1_LoadFight0

Route34_TrainerPicnickerGina1_LoadFight0::
	trainerbattle_no_intro TRAINER_GINA, Crystal_Text_Empty
	@ TODO: loadmem wGinaFightCount, 1
	clearflag FLAG_ENGINE_GINA_READY_FOR_REMATCH
	releaseall
	end

Route34_TrainerPicnickerGina1_Gift_Call::
	goto Crystal_Std_GiftFScript_Call

Route34_TrainerPicnickerGina1_BagFull::
	goto Route34_TrainerPicnickerGina1_PackFull

Route34_TrainerPicnickerGina1_AskNumber2_Call::
	goto Crystal_Std_AskNumber2FScript_Call

Route34_TrainerPicnickerGina1_PhoneFull::
	goto Crystal_Std_PhoneFullFScript

Route34_TrainerPicnickerGina1_NumberDeclined::
	goto Crystal_Std_NumberDeclinedFScript

Route34_TrainerPicnickerGina1_RegisteredNumber_Call::
	goto Crystal_Std_RegisteredNumberFScript_Call

Route34_TrainerPicnickerGina1_LoadFight4::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_GINA_4, Crystal_Text_Empty
	clearflag FLAG_ENGINE_GINA_READY_FOR_REMATCH
	releaseall
	end

Route34_TrainerPicnickerGina1_LoadFight3::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_GINA_3, Crystal_Text_Empty
	@ TODO: loadmem wGinaFightCount, 4
	clearflag FLAG_ENGINE_GINA_READY_FOR_REMATCH
	releaseall
	end

Route34_TrainerPicnickerGina1_LoadFight2::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_GINA_2, Crystal_Text_Empty
	@ TODO: loadmem wGinaFightCount, 3
	clearflag FLAG_ENGINE_GINA_READY_FOR_REMATCH
	releaseall
	end

Route34_TrainerPicnickerGina1_LoadFight1::
	trainerbattle_no_intro TRAINER_CRYSTAL_PHONE_GINA_1, Crystal_Text_Empty
	@ TODO: loadmem wGinaFightCount, 2
	clearflag FLAG_ENGINE_GINA_READY_FOR_REMATCH
	releaseall
	end

Route34_TrainerPicnickerGina1_PackFull::
	goto Crystal_Std_PackFullFScript

Route34_OfficerKeithScript::
	lock
	faceplayer
	specialvar VAR_RESULT, Crystal_GetTimeOfDay
	compare VAR_RESULT, TIME_NIGHT
	goto_if_ne Route34_OfficerKeithScript_NoFight
	goto_if_set FLAG_BEAT_OFFICER_KEITH, Route34_OfficerKeithScript_AfterScript
	playbgm MUS_ENCOUNTER_OFFICER, FALSE
	message Route34_OfficerKeithSeenText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_KEITH, Route34_OfficerKeithWinText
	setflag FLAG_BEAT_OFFICER_KEITH
	closemessage
	releaseall
	end

Route34_OfficerKeithScript_NoFight::
	message Route34_OfficerKeithDaytimeText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route34_OfficerKeithScript_AfterScript::
	message Route34_OfficerKeithAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route34_OfficerKeithSeenText:
	.string "Who goes there?\n"
	.string "What are you up\l"
	.string "to?$"

Route34_OfficerKeithWinText:
	.string "You're a tough\n"
	.string "little kid.$"

Route34_OfficerKeithDaytimeText:
	.string "I'm on patrol for\n"
	.string "suspicious indi-\l"
	.string "viduals.$"

Route34_OfficerKeithAfterText:
	.string "Yep, I see nothing\n"
	.string "wrong today. You\p"
	.string "be good and stay\n"
	.string "out of trouble.$"

Route34_TrainerPokefanmBrandon::
	trainerbattle_single TRAINER_BRANDON, Route34_PokefanmBrandonSeenText, Route34_PokefanmBrandonBeatenText
	goto Route34_TrainerPokefanmBrandon_Script

Route34_PokefanmBrandonSeenText:
	.string "I just got my\n"
	.string "POKéMON back from\l"
	.string "DAY-CARE.\p"
	.string "Let's see how much\n"
	.string "stronger it got!$"

Route34_PokefanmBrandonBeatenText:
	.string "Why does it end\n"
	.string "this way?$"

Route34_TrainerPokefanmBrandon_Script::
	message Route34_PokefanmBrandonAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route34_PokefanmBrandonAfterText:
	.string "My POKéMON knew\n"
	.string "moves I didn't\l"
	.string "know it had.\p"
	.string "That confounded me\n"
	.string "to no end!$"

Route34_DayCareManScript_Outside::
	lock
	faceplayer
	@ TODO: special DayCareManOutside
	waitbuttonpress
	closemessage
	compare VAR_RESULT, 1
	goto_if_eq Route34_DayCareManScript_Outside_end_fail
	clearflag FLAG_ENGINE_DAY_CARE_MAN_HAS_EGG
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 3
	goto_if_eq Route34_DayCareManScript_Outside_walk_around_player
	applymovement 7, Route34MovementData_DayCareManWalksBackInside
	waitmovement 0
	playse SE_DOOR
	removeobject 7
	goto Route34_DayCareManScript_Outside_end_fail

Route34_DayCareManScript_Outside_end_fail::
	releaseall
	end

Route34_DayCareManScript_Outside_walk_around_player::
	applymovement 7, Route34MovementData_DayCareManWalksBackInside_WalkAroundPlayer
	waitmovement 0
	playse SE_DOOR
	removeobject 7
	releaseall
	end

Route34MovementData_DayCareManWalksBackInside:
	walk_slow_left
	walk_slow_left
	walk_slow_up
	step_end

Route34MovementData_DayCareManWalksBackInside_WalkAroundPlayer:
	walk_slow_down
	walk_slow_left
	walk_slow_left
	walk_slow_up
	walk_slow_up
	step_end

Route34_DayCareMon1Script::
	lock
	@ TODO: special DayCareMon1
	closemessage
	releaseall
	end

Route34_DayCareMon2Script::
	lock
	@ TODO: special DayCareMon2
	closemessage
	releaseall
	end

Route34_TrainerCooltrainerfIrene::
	trainerbattle_single TRAINER_IRENE, Route34_CooltrainerfIreneSeenText, Route34_CooltrainerfIreneBeatenText
	goto Route34_TrainerCooltrainerfIrene_Script

Route34_CooltrainerfIreneSeenText:
	.string "IRENE: Kyaaah!\n"
	.string "Someone found us!$"

Route34_CooltrainerfIreneBeatenText:
	.string "IRENE: Ohhh!\n"
	.string "Too strong!$"

Route34_TrainerCooltrainerfIrene_Script::
	goto_if_set FLAG_GOT_SOFT_SAND_FROM_KATE, Route34_TrainerCooltrainerfIrene_GotSoftSand
	message Route34_CooltrainerfIreneAfterText1
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route34_TrainerCooltrainerfIrene_GotSoftSand::
	message Route34_CooltrainerfIreneAfterText2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route34_CooltrainerfIreneAfterText1:
	.string "IRENE: My sister\n"
	.string "KATE will get you\l"
	.string "for this!$"

Route34_CooltrainerfIreneAfterText2:
	.string "IRENE: Isn't this\n"
	.string "beach great?\p"
	.string "It's our secret\n"
	.string "little getaway!$"

Route34_TrainerCooltrainerfJenn::
	trainerbattle_single TRAINER_JENN, Route34_CooltrainerfJennSeenText, Route34_CooltrainerfJennBeatenText
	goto Route34_TrainerCooltrainerfJenn_Script

Route34_CooltrainerfJennSeenText:
	.string "JENN: You can't\n"
	.string "beat IRENE and go\l"
	.string "unpunished!$"

Route34_CooltrainerfJennBeatenText:
	.string "JENN: So sorry,\n"
	.string "IRENE! Sis!$"

Route34_TrainerCooltrainerfJenn_Script::
	goto_if_set FLAG_GOT_SOFT_SAND_FROM_KATE, Route34_TrainerCooltrainerfJenn_GotSoftSand
	message Route34_CooltrainerfJennAfterText1
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route34_TrainerCooltrainerfJenn_GotSoftSand::
	message Route34_CooltrainerfJennAfterText2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route34_CooltrainerfJennAfterText1:
	.string "JENN: Don't get\n"
	.string "cocky! My sister\l"
	.string "KATE is tough!$"

Route34_CooltrainerfJennAfterText2:
	.string "JENN: Sunlight\n"
	.string "makes your body\l"
	.string "stronger.$"

Route34_TrainerCooltrainerfKate::
	trainerbattle_single TRAINER_KATE, Route34_CooltrainerfKateSeenText, Route34_CooltrainerfKateBeatenText
	goto Route34_TrainerCooltrainerfKate_Script

Route34_CooltrainerfKateSeenText:
	.string "KATE: You sure\n"
	.string "were mean to my\l"
	.string "little sisters!$"

Route34_CooltrainerfKateBeatenText:
	.string "KATE: No! I can't\n"
	.string "believe I lost.$"

Route34_TrainerCooltrainerfKate_Script::
	goto_if_set FLAG_GOT_SOFT_SAND_FROM_KATE, Route34_TrainerCooltrainerfKate_GotSoftSand
	message Route34_CooltrainerfKateOfferSoftSandText
	waitmessage
	waitbuttonpress
	giveitem ITEM_SOFT_SAND, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route34_TrainerCooltrainerfKate_BagFull
	setflag FLAG_GOT_SOFT_SAND_FROM_KATE
	goto Route34_TrainerCooltrainerfKate_GotSoftSand

Route34_TrainerCooltrainerfKate_GotSoftSand::
	message Route34_CooltrainerfKateAfterText
	waitmessage
	waitbuttonpress
	goto Route34_TrainerCooltrainerfKate_BagFull

Route34_CooltrainerfKateOfferSoftSandText:
	.string "KATE: You're too\n"
	.string "strong. I didn't\l"
	.string "stand a chance.\p"
	.string "Here. You deserve\n"
	.string "this.$"

Route34_TrainerCooltrainerfKate_BagFull::
	closemessage
	releaseall
	end

Route34_CooltrainerfKateAfterText:
	.string "KATE: I'm sorry we\n"
	.string "jumped you.\p"
	.string "We never expected\n"
	.string "anyone to find us\p"
	.string "here. You sure\n"
	.string "startled us.$"

Route34Sign_Text_0:
	.string "ROUTE 34\p"
	.string "GOLDENROD CITY -\n"
	.string "AZALEA TOWN\p"
	.string "ILEX FOREST\n"
	.string "SOMEWHERE BETWEEN$"

Route34TrainerTips_Text_0:
	.string "TRAINER TIPS\p"
	.string "BERRY trees grow\n"
	.string "new BERRIES\l"
	.string "every day.\p"
	.string "Make a note of\n"
	.string "which trees bear\l"
	.string "which BERRIES.$"

DayCareSign_Text_0:
	.string "DAY-CARE\p"
	.string "LET US RAISE YOUR\n"
	.string "POKéMON FOR YOU!$"
