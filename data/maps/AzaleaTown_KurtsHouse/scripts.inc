AzaleaTown_KurtsHouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, KurtsHouseKurtCallback_Callback
	.byte 0


KurtsHouseOakPhoto::
	msgbox KurtsHouseOakPhoto_Text_0, MSGBOX_SIGN
	return


KurtsHouseCelebiStatue::
	msgbox KurtsHouseCelebiStatue_Text_0, MSGBOX_SIGN
	return


KurtsHouseKurtCallback_Callback::
	goto_if_unset FLAG_CLEARED_SLOWPOKE_WELL, KurtsHouseKurtCallback_Done_Callback
	goto_if_set FLAG_FOREST_IS_RESTLESS, KurtsHouseKurtCallback_Done_Callback
	goto_if_set FLAG_ENGINE_KURT_MAKING_BALLS, KurtsHouseKurtCallback_MakingBalls_Callback
	setflag FLAG_KURTS_HOUSE_KURT_2
	clearflag FLAG_KURTS_HOUSE_KURT_1
	setflag FLAG_KURTS_HOUSE_GRANDDAUGHTER_2
	clearflag FLAG_KURTS_HOUSE_GRANDDAUGHTER_1
	end

KurtsHouseKurtCallback_Done_Callback::
	end

KurtsHouseKurtCallback_MakingBalls_Callback::
	setflag FLAG_KURTS_HOUSE_KURT_1
	clearflag FLAG_KURTS_HOUSE_KURT_2
	setflag FLAG_KURTS_HOUSE_GRANDDAUGHTER_1
	clearflag FLAG_KURTS_HOUSE_GRANDDAUGHTER_2
	goto KurtsHouseKurtCallback_Done_Callback

KurtsHouse_Kurt1::
	lock
	faceplayer
	goto_if_set FLAG_KURT_GAVE_YOU_LURE_BALL, KurtsHouse_Kurt1_GotLureBall
	goto_if_set FLAG_CLEARED_SLOWPOKE_WELL, KurtsHouse_Kurt1_ClearedSlowpokeWell
	message KurtsHouseKurtMakingBallsMustWaitText
	waitmessage
	waitbuttonpress
	closemessage
	fadeoutbgm 0
	setflag FLAG_AZALEA_TOWN_SLOWPOKETAIL_ROCKET
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 1
	goto_if_eq KurtsHouse_Kurt1_RunAround
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	playse SE_M_FLY
	applymovement 1, KurtsHouseKurtExitHouseMovement
	waitmovement 0
	playse SE_EXIT
	removeobject 1
	waitse
	fadedefaultbgm
	releaseall
	end

KurtsHouse_Kurt1_GotLureBall::
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, KurtsHouse_Kurt1_WaitForApricorns
	goto_if_set FLAG_GAVE_KURT_RED_APRICORN, KurtsHouse_Kurt1_GiveLevelBall
	goto_if_set FLAG_GAVE_KURT_BLU_APRICORN, KurtsHouse_Kurt1_GiveLureBall
	goto_if_set FLAG_GAVE_KURT_YLW_APRICORN, KurtsHouse_Kurt1_GiveMoonBall
	goto_if_set FLAG_GAVE_KURT_GRN_APRICORN, KurtsHouse_Kurt1_GiveFriendBall
	goto_if_set FLAG_GAVE_KURT_WHT_APRICORN, KurtsHouse_Kurt1_GiveFastBall
	goto_if_set FLAG_GAVE_KURT_BLK_APRICORN, KurtsHouse_Kurt1_GiveHeavyBall
	goto_if_set FLAG_GAVE_KURT_PNK_APRICORN, KurtsHouse_Kurt1_GiveLoveBall
	goto_if_set FLAG_CAN_GIVE_GS_BALL_TO_KURT, KurtsHouse_Kurt1_CanGiveGSBallToKurt
	goto KurtsHouse_Kurt1_NoGSBall

KurtsHouse_Kurt1_ClearedSlowpokeWell::
	message KurtsHouseKurtHonoredToMakeBallsText
	waitmessage
	waitbuttonpress
	giveitem ITEM_LURE_BALL, 1
	compare VAR_RESULT, FALSE
	goto_if_eq KurtsHouse_Kurt1_NoRoomForBall
	setflag FLAG_KURT_GAVE_YOU_LURE_BALL
	goto KurtsHouse_Kurt1_GotLureBall

KurtsHouseKurtMakingBallsMustWaitText:
	.string "Hm? Who are you?\p"
	.string "{PLAYER}, eh? You\n"
	.string "want me to make\l"
	.string "some BALLS?\p"
	.string "Sorry, but that'll\n"
	.string "have to wait.\p"
	.string "Do you know TEAM\n"
	.string "ROCKET? Ah, don't\p"
	.string "worry. I'll tell\n"
	.string "you anyhow.\p"
	.string "TEAM ROCKET's an\n"
	.string "evil gang that\p"
	.string "uses POKéMON for\n"
	.string "their dirty work.\p"
	.string "They're supposed\n"
	.string "to have disbanded\l"
	.string "three years ago.\p"
	.string "Anyway, they're at\n"
	.string "the WELL, cutting\p"
	.string "off SLOWPOKETAILS\n"
	.string "for sale!\p"
	.string "So I'm going to\n"
	.string "go give them a\l"
	.string "lesson in pain!\p"
	.string "Hang on, SLOWPOKE!\n"
	.string "Old KURT is on his\l"
	.string "way!$"

KurtsHouse_Kurt1_RunAround::
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	playse SE_M_FLY
	applymovement 1, KurtsHouseKurtGoAroundPlayerThenExitHouseMovement
	waitmovement 0
	playse SE_EXIT
	removeobject 1
	waitse
	fadedefaultbgm
	releaseall
	end

KurtsHouseKurtExitHouseMovement:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

KurtsHouse_Kurt1_WaitForApricorns::
	message KurtsHouseKurtItWillTakeADayText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

KurtsHouse_Kurt1_GiveLevelBall::
	goto_if_set FLAG_ENGINE_KURT_MAKING_BALLS, KurtsHouse_KurtMakingBallsScript
	message KurtsHouseKurtJustFinishedYourBallText
	waitmessage
	waitbuttonpress
	@ TODO: verbosegiveitemvar LEVEL_BALL, VAR_KURT_APRICORNS
	goto_if_unset FLAG_ENGINE_KURT_MAKING_BALLS, KurtsHouse_Kurt1_NoRoomForBall
	clearflag FLAG_GAVE_KURT_RED_APRICORN
	goto KurtsHouse_Kurt1__ThatTurnedOutGreat

KurtsHouse_Kurt1_GiveLureBall::
	goto_if_set FLAG_ENGINE_KURT_MAKING_BALLS, KurtsHouse_KurtMakingBallsScript
	message KurtsHouseKurtJustFinishedYourBallText
	waitmessage
	waitbuttonpress
	@ TODO: verbosegiveitemvar LURE_BALL, VAR_KURT_APRICORNS
	goto_if_unset FLAG_ENGINE_KURT_MAKING_BALLS, KurtsHouse_Kurt1_NoRoomForBall
	clearflag FLAG_GAVE_KURT_BLU_APRICORN
	goto KurtsHouse_Kurt1__ThatTurnedOutGreat

KurtsHouse_Kurt1_GiveMoonBall::
	goto_if_set FLAG_ENGINE_KURT_MAKING_BALLS, KurtsHouse_KurtMakingBallsScript
	message KurtsHouseKurtJustFinishedYourBallText
	waitmessage
	waitbuttonpress
	@ TODO: verbosegiveitemvar MOON_BALL, VAR_KURT_APRICORNS
	goto_if_unset FLAG_ENGINE_KURT_MAKING_BALLS, KurtsHouse_Kurt1_NoRoomForBall
	clearflag FLAG_GAVE_KURT_YLW_APRICORN
	goto KurtsHouse_Kurt1__ThatTurnedOutGreat

KurtsHouse_Kurt1_GiveFriendBall::
	goto_if_set FLAG_ENGINE_KURT_MAKING_BALLS, KurtsHouse_KurtMakingBallsScript
	message KurtsHouseKurtJustFinishedYourBallText
	waitmessage
	waitbuttonpress
	@ TODO: verbosegiveitemvar FRIEND_BALL, VAR_KURT_APRICORNS
	goto_if_unset FLAG_ENGINE_KURT_MAKING_BALLS, KurtsHouse_Kurt1_NoRoomForBall
	clearflag FLAG_GAVE_KURT_GRN_APRICORN
	goto KurtsHouse_Kurt1__ThatTurnedOutGreat

KurtsHouse_Kurt1_GiveFastBall::
	goto_if_set FLAG_ENGINE_KURT_MAKING_BALLS, KurtsHouse_KurtMakingBallsScript
	message KurtsHouseKurtJustFinishedYourBallText
	waitmessage
	waitbuttonpress
	@ TODO: verbosegiveitemvar FAST_BALL, VAR_KURT_APRICORNS
	goto_if_unset FLAG_ENGINE_KURT_MAKING_BALLS, KurtsHouse_Kurt1_NoRoomForBall
	clearflag FLAG_GAVE_KURT_WHT_APRICORN
	goto KurtsHouse_Kurt1__ThatTurnedOutGreat

KurtsHouse_Kurt1_GiveHeavyBall::
	goto_if_set FLAG_ENGINE_KURT_MAKING_BALLS, KurtsHouse_KurtMakingBallsScript
	message KurtsHouseKurtJustFinishedYourBallText
	waitmessage
	waitbuttonpress
	@ TODO: verbosegiveitemvar HEAVY_BALL, VAR_KURT_APRICORNS
	goto_if_unset FLAG_ENGINE_KURT_MAKING_BALLS, KurtsHouse_Kurt1_NoRoomForBall
	clearflag FLAG_GAVE_KURT_BLK_APRICORN
	goto KurtsHouse_Kurt1__ThatTurnedOutGreat

KurtsHouse_Kurt1_GiveLoveBall::
	goto_if_set FLAG_ENGINE_KURT_MAKING_BALLS, KurtsHouse_KurtMakingBallsScript
	message KurtsHouseKurtJustFinishedYourBallText
	waitmessage
	waitbuttonpress
	@ TODO: verbosegiveitemvar LOVE_BALL, VAR_KURT_APRICORNS
	goto_if_unset FLAG_ENGINE_KURT_MAKING_BALLS, KurtsHouse_Kurt1_NoRoomForBall
	clearflag FLAG_GAVE_KURT_PNK_APRICORN
	goto KurtsHouse_Kurt1__ThatTurnedOutGreat

KurtsHouse_Kurt1_CanGiveGSBallToKurt::
	goto_if_set FLAG_GAVE_GS_BALL_TO_KURT, KurtsHouse_Kurt1_GaveGSBallToKurt
	@ TODO: checkitem GS_BALL
	setvar VAR_RESULT, FALSE
	compare VAR_RESULT, FALSE
	goto_if_eq KurtsHouse_Kurt1_NoGSBall
	message KurtsHouseKurtWhatIsThatText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_GAVE_GS_BALL_TO_KURT
	@ TODO: takeitem GS_BALL
	setvar VAR_RESULT, FALSE
	setflag FLAG_ENGINE_KURT_MAKING_BALLS
	releaseall
	end

KurtsHouse_Kurt1_NoGSBall::
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2, KurtsHouse_Kurt1_CheckApricorns
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_3, KurtsHouse_Kurt1_CheckApricorns
	message KurtsHouseKurtBallsFromApricornsText
	waitmessage
	waitbuttonpress
	goto KurtsHouse_Kurt1_CheckApricorns

KurtsHouseKurtHonoredToMakeBallsText:
	.string "KURT: Hi, {PLAYER}!\p"
	.string "You handled your-\n"
	.string "self like a real\l"
	.string "hero at the WELL.\p"
	.string "I like your style!\p"
	.string "I would be honored\n"
	.string "to make BALLS for\p"
	.string "a trainer like\n"
	.string "you.\p"
	.string "This is all I have\n"
	.string "now, but take it.$"

KurtsHouse_Kurt1_NoRoomForBall::
	closemessage
	releaseall
	end

KurtsHouseKurtGoAroundPlayerThenExitHouseMovement:
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

KurtsHouseKurtItWillTakeADayText:
	.string "KURT: It'll take a\n"
	.string "day to make you a\p"
	.string "BALL. Come back\n"
	.string "for it later.$"

KurtsHouse_KurtMakingBallsScript::
	goto_if_unset FLAG_BUGGING_KURT_TOO_MUCH, KurtsHouse_Script_FirstTimeBuggingKurt
	message KurtsHouseKurtDontBotherMeText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 4, DIR_NORTH
	releaseall
	end

KurtsHouseKurtJustFinishedYourBallText:
	.string "KURT: Ah, {PLAYER}!\n"
	.string "I just finished\l"
	.string "your BALL. Here!$"

KurtsHouse_Kurt1__ThatTurnedOutGreat::
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2
	goto KurtsHouse_Kurt1_ThatTurnedOutGreat

KurtsHouse_Kurt1_GaveGSBallToKurt::
	goto_if_unset FLAG_ENGINE_KURT_MAKING_BALLS, KurtsHouse_Kurt1_NotMakingBalls
	message KurtsHouseKurtImCheckingItNowText
	waitmessage
	waitbuttonpress
	message KurtsHouseKurtAhHaISeeText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

KurtsHouseKurtWhatIsThatText:
	.string "Wh-what is that?\p"
	.string "I've never seen\n"
	.string "one before.\p"
	.string "It looks a lot\n"
	.string "like a POKé BALL,\p"
	.string "but it appears to\n"
	.string "be something else.\p"
	.string "Let me check it\n"
	.string "for you.$"

KurtsHouse_Kurt1_CheckApricorns::
	checkitem ITEM_RED_APRICORN, 1
	compare VAR_RESULT, FALSE
	goto_if_ne KurtsHouse_Kurt1_AskApricorn
	checkitem ITEM_BLU_APRICORN, 1
	compare VAR_RESULT, FALSE
	goto_if_ne KurtsHouse_Kurt1_AskApricorn
	checkitem ITEM_YLW_APRICORN, 1
	compare VAR_RESULT, FALSE
	goto_if_ne KurtsHouse_Kurt1_AskApricorn
	checkitem ITEM_GRN_APRICORN, 1
	compare VAR_RESULT, FALSE
	goto_if_ne KurtsHouse_Kurt1_AskApricorn
	checkitem ITEM_WHT_APRICORN, 1
	compare VAR_RESULT, FALSE
	goto_if_ne KurtsHouse_Kurt1_AskApricorn
	checkitem ITEM_BLK_APRICORN, 1
	compare VAR_RESULT, FALSE
	goto_if_ne KurtsHouse_Kurt1_AskApricorn
	checkitem ITEM_PNK_APRICORN, 1
	compare VAR_RESULT, FALSE
	goto_if_ne KurtsHouse_Kurt1_AskApricorn
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2, KurtsHouse_Kurt1_ThatTurnedOutGreat
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_3, KurtsHouse_Kurt1_IMakeBallsFromApricorns
	closemessage
	releaseall
	end

KurtsHouseKurtBallsFromApricornsText:
	.string "KURT: I make BALLS\n"
	.string "from APRICORNS.\p"
	.string "Collect them from\n"
	.string "trees and bring\l"
	.string "'em to me.\p"
	.string "I'll make BALLS\n"
	.string "out of them.$"

KurtsHouse_Script_FirstTimeBuggingKurt::
	message KurtsHouseKurtGranddaughterHelpingWorkFasterText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 4, DIR_NORTH
	setflag FLAG_BUGGING_KURT_TOO_MUCH
	releaseall
	end

KurtsHouseKurtDontBotherMeText:
	.string "KURT: I'm working!\n"
	.string "Don't bother me!$"

KurtsHouse_Kurt1_ThatTurnedOutGreat::
	message KurtsHouseKurtTurnedOutGreatText
	waitmessage
	waitbuttonpress
	goto KurtsHouse_Kurt1_NoRoomForBall

KurtsHouse_Kurt1_NotMakingBalls::
	message KurtsHouseKurtThisBallStartedToShakeText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_FOREST_IS_RESTLESS
	clearflag FLAG_CAN_GIVE_GS_BALL_TO_KURT
	clearflag FLAG_GAVE_GS_BALL_TO_KURT
	fadeoutbgm 0
	delay 40
	applymovement 1, Crystal_Movement_EmoteShock
	waitmovement 0
	delay 60
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 1
	goto_if_eq KurtsHouse_Kurt1_GSBallRunAround
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	playse SE_M_FLY
	applymovement 1, KurtsHouseKurtExitHouseMovement
	waitmovement 0
	goto KurtsHouse_Kurt1_KurtHasLeftTheBuilding

KurtsHouseKurtImCheckingItNowText:
	.string "I'm checking it\n"
	.string "now.$"

KurtsHouseKurtAhHaISeeText:
	.string "Ah-ha! I see!\n"
	.string "So…$"

KurtsHouse_Kurt1_AskApricorn::
	message KurtsHouseKurtAskYouHaveAnApricornText
	waitmessage
	waitbuttonpress
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_3
	@ TODO: special SelectApricornForKurt
	compare VAR_RESULT, 0
	goto_if_eq KurtsHouse_Kurt1_Cancel
	compare VAR_RESULT, 89
	goto_if_eq KurtsHouse_Kurt1_Blu
	compare VAR_RESULT, 92
	goto_if_eq KurtsHouse_Kurt1_Ylw
	compare VAR_RESULT, 93
	goto_if_eq KurtsHouse_Kurt1_Grn
	compare VAR_RESULT, 97
	goto_if_eq KurtsHouse_Kurt1_Wht
	compare VAR_RESULT, 99
	goto_if_eq KurtsHouse_Kurt1_Blk
	compare VAR_RESULT, 101
	goto_if_eq KurtsHouse_Kurt1_Pnk
	setflag FLAG_GAVE_KURT_RED_APRICORN
	goto KurtsHouse_Kurt1_GaveKurtApricorns

KurtsHouse_Kurt1_IMakeBallsFromApricorns::
	message KurtsHouseKurtBallsFromApricornsText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

KurtsHouseKurtGranddaughterHelpingWorkFasterText:
	.string "KURT: Now that my\n"
	.string "granddaughter is\p"
	.string "helping me, I can\n"
	.string "work much faster.$"

KurtsHouseKurtTurnedOutGreatText:
	.string "KURT: That turned\n"
	.string "out great.\p"
	.string "Try catching\n"
	.string "POKéMON with it.$"

KurtsHouseKurtThisBallStartedToShakeText:
	.string "{PLAYER}!\p"
	.string "This BALL started\n"
	.string "to shake while I\l"
	.string "was checking it.\p"
	.string "There must be\n"
	.string "something to this!$"

KurtsHouse_Kurt1_GSBallRunAround::
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	playse SE_M_FLY
	applymovement 1, KurtsHouseKurtGoAroundPlayerThenExitHouseMovement
	waitmovement 0
	goto KurtsHouse_Kurt1_KurtHasLeftTheBuilding

KurtsHouse_Kurt1_KurtHasLeftTheBuilding::
	playse SE_EXIT
	removeobject 1
	clearflag FLAG_AZALEA_TOWN_KURT
	waitse
	fadedefaultbgm
	setvar VAR_SCENE_AZALEA_TOWN, SCENE_AZALEATOWN_KURT_RETURNS_GS_BALL
	releaseall
	end

KurtsHouseKurtAskYouHaveAnApricornText:
	.string "KURT: You have an\n"
	.string "APRICORN for me?\p"
	.string "Fine! I'll turn it\n"
	.string "into a BALL.$"

KurtsHouse_Kurt1_Cancel::
	message KurtsHouseKurtThatsALetdownText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

KurtsHouse_Kurt1_Blu::
	setflag FLAG_GAVE_KURT_BLU_APRICORN
	goto KurtsHouse_Kurt1_GaveKurtApricorns

KurtsHouse_Kurt1_Ylw::
	setflag FLAG_GAVE_KURT_YLW_APRICORN
	goto KurtsHouse_Kurt1_GaveKurtApricorns

KurtsHouse_Kurt1_Grn::
	setflag FLAG_GAVE_KURT_GRN_APRICORN
	goto KurtsHouse_Kurt1_GaveKurtApricorns

KurtsHouse_Kurt1_Wht::
	setflag FLAG_GAVE_KURT_WHT_APRICORN
	goto KurtsHouse_Kurt1_GaveKurtApricorns

KurtsHouse_Kurt1_Blk::
	setflag FLAG_GAVE_KURT_BLK_APRICORN
	goto KurtsHouse_Kurt1_GaveKurtApricorns

KurtsHouse_Kurt1_Pnk::
	setflag FLAG_GAVE_KURT_PNK_APRICORN
	goto KurtsHouse_Kurt1_GaveKurtApricorns

KurtsHouse_Kurt1_GaveKurtApricorns::
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1
	setflag FLAG_ENGINE_KURT_MAKING_BALLS
	goto KurtsHouse_Kurt1_WaitForApricorns

KurtsHouseKurtThatsALetdownText:
	.string "KURT: Oh…\n"
	.string "That's a letdown.$"

KurtsHouse_KurtsGranddaughter1::
	lock
	faceplayer
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, KurtsHouse_KurtsGranddaughter2Subscript
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_2, KurtsHouse_KurtsGranddaughterFunScript
	goto_if_set FLAG_FOREST_IS_RESTLESS, KurtsHouse_KurtsGranddaughter1_Lonely
	goto_if_set FLAG_FAST_SHIP_FIRST_TIME, KurtsHouse_KurtsGranddaughter1_Dad
	goto_if_set FLAG_CLEARED_SLOWPOKE_WELL, KurtsHouse_KurtsGranddaughter1_SlowpokeBack
	goto_if_set FLAG_AZALEA_TOWN_SLOWPOKETAIL_ROCKET, KurtsHouse_KurtsGranddaughter1_Lonely
	message KurtsHouse_KurtsGranddaughterSlowpokeGoneText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

KurtsHouse_KurtsGranddaughter2Subscript::
	goto_if_set FLAG_GAVE_GS_BALL_TO_KURT, KurtsHouse_KurtsGranddaughter2Subscript_GSBall
	message KurtsHouse_KurtsGranddaughterHelpText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 5, DIR_EAST
	releaseall
	end

KurtsHouse_KurtsGranddaughterFunScript::
	message KurtsHouse_KurtsGranddaughterFunText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

KurtsHouse_KurtsGranddaughter1_Lonely::
	message KurtsHouse_KurtsGranddaughterLonelyText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

KurtsHouse_KurtsGranddaughter1_Dad::
	message KurtsHouse_KurtsGranddaughterDadText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

KurtsHouse_KurtsGranddaughter1_SlowpokeBack::
	message KurtsHouse_KurtsGranddaughterSlowpokeBackText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

KurtsHouse_KurtsGranddaughterSlowpokeGoneText:
	.string "The SLOWPOKE are\n"
	.string "gone… Were they\p"
	.string "taken away by bad\n"
	.string "people?$"

KurtsHouse_KurtsGranddaughter2Subscript_GSBall::
	message KurtsHouse_KurtsGranddaughterGSBallText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 5, DIR_EAST
	releaseall
	end

KurtsHouse_KurtsGranddaughterHelpText:
	.string "I get to help\n"
	.string "Grandpa now!\p"
	.string "We'll make good\n"
	.string "BALLS for you, so\l"
	.string "please wait!$"

KurtsHouse_KurtsGranddaughterFunText:
	.string "It's fun to make\n"
	.string "BALLS!$"

KurtsHouse_KurtsGranddaughterLonelyText:
	.string "Grandpa's gone…\n"
	.string "I'm so lonely…$"

KurtsHouse_KurtsGranddaughterDadText:
	.string "Dad works at SILPH\n"
	.string "where he studies\l"
	.string "POKé BALLS.\p"
	.string "I have to stay\n"
	.string "home with Grandpa\l"
	.string "and SLOWPOKE.$"

KurtsHouse_KurtsGranddaughterSlowpokeBackText:
	.string "The SLOWPOKE my\n"
	.string "dad gave me came\p"
	.string "back! Its TAIL is\n"
	.string "growing back too!$"

KurtsHouse_KurtsGranddaughterGSBallText:
	.string "Grandpa's checking\n"
	.string "a BALL right now.\p"
	.string "So I'm waiting\n"
	.string "till he's done.$"

KurtsHouseSlowpoke::
	lock
	faceplayer
	message KurtsHouseSlowpokeText
	waitmessage
	playmoncry SPECIES_SLOWPOKE, 0
	waitbuttonpress
	closemessage
	releaseall
	end

KurtsHouseSlowpokeText:
	.string "SLOWPOKE: …\n"
	.string "Yawn?$"

KurtsHouse_Kurt2::
	lock
	faceplayer
	goto_if_set FLAG_GAVE_GS_BALL_TO_KURT, KurtsHouse_KurtScript_ImCheckingItNow
	goto KurtsHouse_KurtMakingBallsScript

KurtsHouse_KurtScript_ImCheckingItNow::
	message KurtsHouseKurtImCheckingItNowText
	waitmessage
	waitbuttonpress
	turnobject 4, DIR_NORTH
	message KurtsHouseKurtAhHaISeeText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

KurtsHouse_KurtsGranddaughter2::
	lock
	faceplayer
	goto KurtsHouse_KurtsGranddaughter2Subscript

KurtsHouseRadio::
	lockall
	goto Crystal_Std_Radio2Script

KurtsHouseBookshelf::
	lockall
	goto Crystal_Std_DifficultBookshelfScript

KurtsHouseOakPhoto_Text_0:
	.string "…A young PROF.\n"
	.string "OAK?$"

KurtsHouseCelebiStatue_Text_0:
	.string "It's a statue of\n"
	.string "the forest's pro-\l"
	.string "tector.$"
