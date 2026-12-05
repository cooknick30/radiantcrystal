Route36_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route36ArthurCallback_Callback
	.byte 0


Route36TrainerTips2::
	msgbox Route36TrainerTips2_Text_0, MSGBOX_SIGN
	return


RuinsOfAlphNorthSign::
	msgbox RuinsOfAlphNorthSign_Text_0, MSGBOX_SIGN
	return


Route36Sign::
	msgbox Route36Sign_Text_0, MSGBOX_SIGN
	return


Route36TrainerTips1::
	msgbox Route36TrainerTips1_Text_0, MSGBOX_SIGN
	return


Route36ArthurCallback_Callback::
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 4
	goto_if_eq Route36ArthurCallback_ArthurAppears_Callback
	setflag FLAG_ROUTE_36_ARTHUR_OF_THURSDAY
	end

Route36ArthurCallback_ArthurAppears_Callback::
	clearflag FLAG_ROUTE_36_ARTHUR_OF_THURSDAY
	end

Route36_TrainerPsychicMark::
	trainerbattle_single TRAINER_MARK, Route36_PsychicMarkSeenText, Route36_PsychicMarkBeatenText
	goto Route36_TrainerPsychicMark_Script

Route36_PsychicMarkSeenText:
	.string "I'm going to read\n"
	.string "your thoughts!$"

Route36_PsychicMarkBeatenText:
	.string "I misread you!$"

Route36_TrainerPsychicMark_Script::
	message Route36_PsychicMarkAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36_PsychicMarkAfterBattleText:
	.string "I'd be strong if\n"
	.string "only I could tell\p"
	.string "what my opponent\n"
	.string "was thinking.$"

Route36_TrainerSchoolboyAlan1::
	trainerbattle_single TRAINER_ALAN, Route36_SchoolboyAlan1SeenText, Route36_SchoolboyAlan1BeatenText
	goto Route36_TrainerSchoolboyAlan1_Script

Route36_SchoolboyAlan1SeenText:
	.string "Thanks to my stud-\n"
	.string "ies, I'm ready for\l"
	.string "any POKéMON!$"

Route36_SchoolboyAlan1BeatenText:
	.string "Oops! Computation\n"
	.string "error?$"

Route36_TrainerSchoolboyAlan1_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_SCHOOLBOY_ALAN
	goto_if_set FLAG_ENGINE_ALAN_READY_FOR_REMATCH, Route36_TrainerSchoolboyAlan1_ChooseRematch
	goto_if_set FLAG_ENGINE_ALAN_HAS_FIRE_STONE, Route36_TrainerSchoolboyAlan1_GiveFireStone
	@ TODO: checkcellnum PHONE_SCHOOLBOY_ALAN
	goto_if_set FLAG_ENGINE_ALAN_HAS_FIRE_STONE, Route36_TrainerSchoolboyAlan1_NumberAccepted
	goto_if_set FLAG_ALAN_ASKED_FOR_PHONE_NUMBER, Route36_TrainerSchoolboyAlan1_AskAgainForPhoneNumber
	message Route36_SchoolboyAlanBooksText
	waitmessage
	waitbuttonpress
	setflag FLAG_ALAN_ASKED_FOR_PHONE_NUMBER
	call Route36_TrainerSchoolboyAlan1_AskNumber1_Call
	goto Route36_TrainerSchoolboyAlan1_ContinueAskForPhoneNumber

Route36_TrainerSchoolboyAlan1_ChooseRematch::
	call Route36_TrainerSchoolboyAlan1_Rematch_Call
	@ TODO: readmem wAlanFightCount
	compare VAR_RESULT, 4
	goto_if_eq Route36_TrainerSchoolboyAlan1_Fight4
	compare VAR_RESULT, 3
	goto_if_eq Route36_TrainerSchoolboyAlan1_Fight3
	compare VAR_RESULT, 2
	goto_if_eq Route36_TrainerSchoolboyAlan1_Fight2
	compare VAR_RESULT, 1
	goto_if_eq Route36_TrainerSchoolboyAlan1_Fight1
	compare VAR_RESULT, 0
	goto_if_eq Route36_TrainerSchoolboyAlan1_LoadFight0
	goto Route36_TrainerSchoolboyAlan1_Fight4

Route36_TrainerSchoolboyAlan1_GiveFireStone::
	call Route36_TrainerSchoolboyAlan1_Gift_Call
	giveitem ITEM_FIRE_STONE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route36_TrainerSchoolboyAlan1_BagFull
	clearflag FLAG_ENGINE_ALAN_HAS_FIRE_STONE
	setflag FLAG_ALAN_GAVE_FIRE_STONE
	goto Route36_TrainerSchoolboyAlan1_NumberAccepted

Route36_TrainerSchoolboyAlan1_NumberAccepted::
	goto Crystal_Std_NumberAcceptedMScript

Route36_TrainerSchoolboyAlan1_AskAgainForPhoneNumber::
	call Route36_TrainerSchoolboyAlan1_AskNumber2_Call
	goto Route36_TrainerSchoolboyAlan1_ContinueAskForPhoneNumber

Route36_SchoolboyAlanBooksText:
	.string "Darn. I study five\n"
	.string "hours a day too.\p"
	.string "There's more to\n"
	.string "learning than just\l"
	.string "reading books.$"

Route36_TrainerSchoolboyAlan1_AskNumber1_Call::
	goto Crystal_Std_AskNumber1MScript_Call

Route36_TrainerName_ALAN1:
	.string "ALAN$"

Route36_TrainerSchoolboyAlan1_ContinueAskForPhoneNumber::
	@ TODO: askforphonenumber PHONE_SCHOOLBOY_ALAN
	compare VAR_RESULT, 1
	goto_if_eq Route36_TrainerSchoolboyAlan1_PhoneFull
	compare VAR_RESULT, 2
	goto_if_eq Route36_TrainerSchoolboyAlan1_NumberDeclined
	bufferstring 0, Route36_TrainerName_ALAN1
	call Route36_TrainerSchoolboyAlan1_RegisteredNumber_Call
	goto Route36_TrainerSchoolboyAlan1_NumberAccepted

Route36_TrainerSchoolboyAlan1_Rematch_Call::
	goto Crystal_Std_RematchMScript_Call

Route36_TrainerSchoolboyAlan1_Fight4::
	goto_if_set FLAG_RESTORED_POWER_TO_KANTO, Route36_TrainerSchoolboyAlan1_LoadFight4
	goto Route36_TrainerSchoolboyAlan1_Fight3

Route36_TrainerSchoolboyAlan1_Fight3::
	goto_if_set FLAG_BEAT_ELITE_FOUR, Route36_TrainerSchoolboyAlan1_LoadFight3
	goto Route36_TrainerSchoolboyAlan1_Fight2

Route36_TrainerSchoolboyAlan1_Fight2::
	goto_if_set FLAG_ENGINE_FLYPOINT_BLACKTHORN, Route36_TrainerSchoolboyAlan1_LoadFight2
	goto Route36_TrainerSchoolboyAlan1_Fight1

Route36_TrainerSchoolboyAlan1_Fight1::
	goto_if_set FLAG_ENGINE_FLYPOINT_OLIVINE, Route36_TrainerSchoolboyAlan1_LoadFight1
	goto Route36_TrainerSchoolboyAlan1_LoadFight0

Route36_TrainerSchoolboyAlan1_LoadFight0::
	trainerbattle_no_intro TRAINER_ALAN, Crystal_Text_Empty
	@ TODO: loadmem wAlanFightCount, 1
	clearflag FLAG_ENGINE_ALAN_READY_FOR_REMATCH
	releaseall
	end

Route36_TrainerSchoolboyAlan1_Gift_Call::
	goto Crystal_Std_GiftMScript_Call

Route36_TrainerSchoolboyAlan1_BagFull::
	goto Route36_TrainerSchoolboyAlan1_PackFull

Route36_TrainerSchoolboyAlan1_AskNumber2_Call::
	goto Crystal_Std_AskNumber2MScript_Call

Route36_TrainerSchoolboyAlan1_PhoneFull::
	goto Crystal_Std_PhoneFullMScript

Route36_TrainerSchoolboyAlan1_NumberDeclined::
	goto Crystal_Std_NumberDeclinedMScript

Route36_TrainerSchoolboyAlan1_RegisteredNumber_Call::
	goto Crystal_Std_RegisteredNumberMScript_Call

Route36_TrainerSchoolboyAlan1_LoadFight4::
	trainerbattle_no_intro TRAINER_SCHOOLBOY_ALAN_5, Crystal_Text_Empty
	clearflag FLAG_ENGINE_ALAN_READY_FOR_REMATCH
	releaseall
	end

Route36_TrainerSchoolboyAlan1_LoadFight3::
	trainerbattle_no_intro TRAINER_SCHOOLBOY_ALAN_4, Crystal_Text_Empty
	@ TODO: loadmem wAlanFightCount, 4
	clearflag FLAG_ENGINE_ALAN_READY_FOR_REMATCH
	releaseall
	end

Route36_TrainerSchoolboyAlan1_LoadFight2::
	trainerbattle_no_intro TRAINER_SCHOOLBOY_ALAN_3, Crystal_Text_Empty
	@ TODO: loadmem wAlanFightCount, 3
	clearflag FLAG_ENGINE_ALAN_READY_FOR_REMATCH
	releaseall
	end

Route36_TrainerSchoolboyAlan1_LoadFight1::
	trainerbattle_no_intro TRAINER_SCHOOLBOY_ALAN_2, Crystal_Text_Empty
	@ TODO: loadmem wAlanFightCount, 2
	clearflag FLAG_ENGINE_ALAN_READY_FOR_REMATCH
	releaseall
	end

Route36_TrainerSchoolboyAlan1_PackFull::
	goto Crystal_Std_PackFullMScript

Route36_SudowoodoScript::
	lock
	checkitem ITEM_SQUIRTBOTTLE, 1
	compare VAR_RESULT, FALSE
	goto_if_ne Route36_SudowoodoScript_Fight
	waitse
	playse SE_SELECT
	applymovement 3, Route36_SudowoodoShakeMovement
	waitmovement 0
	releaseall
	end

Route36_SudowoodoScript_Fight::
	message Route36_UseSquirtbottleText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq Route36_DidntUseSquirtbottleScript
	closemessage
	goto Route36_WateredWeirdTreeScript

Route36_SudowoodoShakeMovement:
	@ TODO: tree_shake
	step_end

Route36_UseSquirtbottleText:
	.string "It's a weird tree.\n"
	.string "Use SQUIRTBOTTLE?$"

Route36_DidntUseSquirtbottleScript::
	closemessage
	releaseall
	end

Route36_WateredWeirdTreeScript::
	message Route36_UsedSquirtbottleText
	waitmessage
	waitbuttonpress
	closemessage
	waitse
	playse SE_SELECT
	applymovement 3, Route36_SudowoodoShakeMovement
	waitmovement 0
	message Route36_SudowoodoAttackedText
	waitmessage
	waitbuttonpress
	closemessage
	setwildbattle SPECIES_SUDOWOODO, 20, ITEM_NONE
	dowildbattle
	setflag FLAG_FOUGHT_SUDOWOODO
	compare VAR_RESULT, 2
	goto_if_eq Route36_DidntCatchSudowoodo
	removeobject 3
	@ variablesprite SPRITE_WEIRD_TREE, SPRITE_TWIN: variable sprites keep their first look for now
	releaseall
	end

Route36_UsedSquirtbottleText:
	.string "{PLAYER} used the\n"
	.string "SQUIRTBOTTLE.$"

Route36_SudowoodoAttackedText:
	.string "The weird tree\n"
	.string "doesn't like the\l"
	.string "SQUIRTBOTTLE!\p"
	.string "The weird tree\n"
	.string "attacked!$"

Route36_DidntCatchSudowoodo::
	applymovement 3, Route36_WeirdTreeMovement_Flee
	waitmovement 0
	removeobject 3
	@ variablesprite SPRITE_WEIRD_TREE, SPRITE_TWIN: variable sprites keep their first look for now
	releaseall
	end

Route36_WeirdTreeMovement_Flee:
	jump_2_up
	jump_2_up
	step_end

Route36LassScript::
	lock
	faceplayer
	goto_if_set FLAG_FOUGHT_SUDOWOODO, Route36LassScript_ClearedSudowoodo
	message Route36LassText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36LassScript_ClearedSudowoodo::
	message Route36LassText_ClearedSudowoodo
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36LassText:
	.string "An odd tree is\n"
	.string "blocking the way\l"
	.string "to GOLDENROD CITY.\p"
	.string "It's preventing\n"
	.string "me from shopping.\p"
	.string "Something should\n"
	.string "be done about it.$"

Route36LassText_ClearedSudowoodo:
	.string "That odd tree dis-\n"
	.string "appeared without a\l"
	.string "trace.\p"
	.string "Oh! That tree was\n"
	.string "really a POKéMON?$"

Route36RockSmashGuyScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_TM08_ROCK_SMASH, Route36RockSmashGuyScript_AlreadyGotRockSmash
	goto_if_set FLAG_FOUGHT_SUDOWOODO, Route36RockSmashGuyScript_ClearedSudowoodo
	message Route36_RockSmashGuyText1
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36RockSmashGuyScript_AlreadyGotRockSmash::
	message Route36_RockSmashGuyText3
	waitmessage
	waitbuttonpress
	goto Route36RockSmashGuyScript_NoRoomForTM

Route36RockSmashGuyScript_ClearedSudowoodo::
	message Route36_RockSmashGuyText2
	waitmessage
	waitbuttonpress
	giveitem ITEM_TM08_ROCK_SMASH, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route36RockSmashGuyScript_NoRoomForTM
	setflag FLAG_GOT_TM08_ROCK_SMASH
	goto Route36RockSmashGuyScript_AlreadyGotRockSmash

Route36_RockSmashGuyText1:
	.string "Wa-hey!\p"
	.string "I was going to\n"
	.string "snap that tree\p"
	.string "with my straight-\n"
	.string "arm punch.\p"
	.string "But I couldn't!\n"
	.string "I'm a failure!$"

Route36_RockSmashGuyText3:
	.string "That happens to be\n"
	.string "ROCK SMASH.\p"
	.string "You can shatter\n"
	.string "rocks with just a\p"
	.string "single well-aimed\n"
	.string "smack.\p"
	.string "If any rocks are\n"
	.string "in your way, just\l"
	.string "smash 'em up!$"

Route36RockSmashGuyScript_NoRoomForTM::
	closemessage
	releaseall
	end

Route36_RockSmashGuyText2:
	.string "Did you clear that\n"
	.string "wretched tree?\p"
	.string "I'm impressed!\n"
	.string "I want you to\l"
	.string "have this.$"

Route36_ArthurScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_HARD_STONE_FROM_ARTHUR, Route36_ArthurScript_AlreadyGotStone
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 4
	goto_if_ne Route36_ArthurNotThursdayScript
	goto_if_set FLAG_MET_ARTHUR_OF_THURSDAY, Route36_ArthurScript_MetArthur
	message Route36_MeetArthurText
	waitmessage
	waitbuttonpress
	setflag FLAG_MET_ARTHUR_OF_THURSDAY
	goto Route36_ArthurScript_MetArthur

Route36_ArthurScript_AlreadyGotStone::
	message Route36_ArthurThursdayText
	waitmessage
	waitbuttonpress
	goto Route36_ArthurScript_BagFull

Route36_ArthurNotThursdayScript::
	message Route36_ArthurNotThursdayText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36_ArthurScript_MetArthur::
	message Route36_ArthurGivesGiftText
	waitmessage
	waitbuttonpress
	giveitem ITEM_HARD_STONE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route36_ArthurScript_BagFull
	setflag FLAG_GOT_HARD_STONE_FROM_ARTHUR
	message Route36_ArthurGaveGiftText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36_MeetArthurText:
	.string "ARTHUR: Who are\n"
	.string "you?\p"
	.string "I'm ARTHUR of\n"
	.string "Thursday.$"

Route36_ArthurThursdayText:
	.string "ARTHUR: I'm ARTHUR\n"
	.string "of Thursday. I'm\p"
	.string "the second son out\n"
	.string "of seven children.$"

Route36_ArthurScript_BagFull::
	closemessage
	releaseall
	end

Route36_ArthurNotThursdayText:
	.string "ARTHUR: Today's\n"
	.string "not Thursday. How\l"
	.string "disappointing.$"

Route36_ArthurGivesGiftText:
	.string "Here. You can have\n"
	.string "this.$"

Route36_ArthurGaveGiftText:
	.string "ARTHUR: A POKéMON\n"
	.string "that uses rock-\p"
	.string "type moves should\n"
	.string "hold on to that.\p"
	.string "It pumps up rock-\n"
	.string "type attacks.$"

Route36FloriaScript::
	lock
	faceplayer
	goto_if_set FLAG_TALKED_TO_FLORIA_AT_FLOWER_SHOP, Route36FloriaScript_SecondTimeTalking
	setflag FLAG_MET_FLORIA
	message Route36_FloriaText1
	waitmessage
	waitbuttonpress
	closemessage
	clearflag FLAG_FLORIA_AT_FLOWER_SHOP
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 1
	goto_if_eq Route36FloriaScript_Up
	applymovement 8, Route36_FloriaMovement1
	waitmovement 0
	removeobject 8
	releaseall
	end

Route36FloriaScript_SecondTimeTalking::
	message Route36_FloriaText2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36_FloriaText1:
	.string "I'm the FLOWER\n"
	.string "SHOP's FLORIA!\p"
	.string "Listen, listen!\p"
	.string "When I sprinkled\n"
	.string "water on that\p"
	.string "wiggly tree, it\n"
	.string "jumped right up!\p"
	.string "It just has to be\n"
	.string "a POKéMON.\p"
	.string "I bet it would be\n"
	.string "shocked out of its\p"
	.string "disguise if you\n"
	.string "soaked it!\p"
	.string "I know! I'll tell\n"
	.string "my sis and borrow\l"
	.string "her water bottle!$"

Route36FloriaScript_Up::
	applymovement 8, Route36_FloriaMovement2
	waitmovement 0
	removeobject 8
	releaseall
	end

Route36_FloriaMovement1:
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

Route36_FloriaText2:
	.string "When I told my sis\n"
	.string "about the jiggly\p"
	.string "tree, she said\n"
	.string "it's dangerous.\p"
	.string "If I beat WHITNEY,\n"
	.string "I wonder if she'll\p"
	.string "lend me her water\n"
	.string "bottle…$"

Route36_FloriaMovement2:
	walk_left
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

Route36_ObjectEvent::
	lock
	faceplayer
	message Route36_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36_ObjectEventText:
	.string "Object event$"

Route36SuicuneScript::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	delay 30
	playse SE_WARP_OUT
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	applymovement 9, Route36SuicuneMovement
	waitmovement 0
	removeobject 9
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	delay 20
	setvar VAR_SCENE_ROUTE_36, SCENE_ROUTE36_NOOP
	clearflag FLAG_SAW_SUICUNE_AT_CIANWOOD_CITY
	setvar VAR_SCENE_CIANWOOD_CITY, SCENE_CIANWOODCITY_SUICUNE_AND_EUSINE
	releaseall
	end

Route36SuicuneMovement:
	@ set_sliding: no walking animation in Crystal; Emerald walks normally
	jump_2_down
	jump_2_down
	jump_2_down
	jump_2_right
	jump_2_right
	jump_2_right
	@ remove_sliding: no walking animation in Crystal; Emerald walks normally
	step_end

Route36TrainerTips2_Text_0:
	.string "TRAINER TIPS\p"
	.string "Use DIG to return\n"
	.string "to the entrance of\l"
	.string "any place.\p"
	.string "It is convenient\n"
	.string "for exploring\p"
	.string "caves and other\n"
	.string "landmarks.$"

RuinsOfAlphNorthSign_Text_0:
	.string "RUINS OF ALPH\n"
	.string "NORTH ENTRANCE$"

Route36Sign_Text_0:
	.string "ROUTE 36$"

Route36TrainerTips1_Text_0:
	.string "TRAINER TIPS\p"
	.string "POKéMON stats\n"
	.string "vary--even within\l"
	.string "the same species.\p"
	.string "Their stats may be\n"
	.string "similar at first.\p"
	.string "However, differ-\n"
	.string "ences will become\p"
	.string "pronounced as the\n"
	.string "POKéMON grow.$"
