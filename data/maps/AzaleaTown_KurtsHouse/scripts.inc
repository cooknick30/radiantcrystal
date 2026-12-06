AzaleaTown_KurtsHouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, KurtsHouseKurtCallback_Callback
	.byte 0


KurtsHouseOakPhoto::
	msgbox KurtsHouse_Text_KurtsHouseOakPhotoText, MSGBOX_SIGN
	return


KurtsHouseCelebiStatue::
	msgbox KurtsHouse_Text_KurtsHouseCelebiStatueText, MSGBOX_SIGN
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
	giveitem ITEM_LEVEL_BALL, VAR_KURT_GIVEN_APRICORN_QTY
	compare VAR_RESULT, FALSE
	goto_if_eq KurtsHouse_Kurt1_NoRoomForBall
	clearflag FLAG_GAVE_KURT_RED_APRICORN
	goto KurtsHouse_Kurt1__ThatTurnedOutGreat

KurtsHouse_Kurt1_GiveLureBall::
	goto_if_set FLAG_ENGINE_KURT_MAKING_BALLS, KurtsHouse_KurtMakingBallsScript
	message KurtsHouseKurtJustFinishedYourBallText
	waitmessage
	waitbuttonpress
	giveitem ITEM_LURE_BALL, VAR_KURT_GIVEN_APRICORN_QTY
	compare VAR_RESULT, FALSE
	goto_if_eq KurtsHouse_Kurt1_NoRoomForBall
	clearflag FLAG_GAVE_KURT_BLU_APRICORN
	goto KurtsHouse_Kurt1__ThatTurnedOutGreat

KurtsHouse_Kurt1_GiveMoonBall::
	goto_if_set FLAG_ENGINE_KURT_MAKING_BALLS, KurtsHouse_KurtMakingBallsScript
	message KurtsHouseKurtJustFinishedYourBallText
	waitmessage
	waitbuttonpress
	giveitem ITEM_MOON_BALL, VAR_KURT_GIVEN_APRICORN_QTY
	compare VAR_RESULT, FALSE
	goto_if_eq KurtsHouse_Kurt1_NoRoomForBall
	clearflag FLAG_GAVE_KURT_YLW_APRICORN
	goto KurtsHouse_Kurt1__ThatTurnedOutGreat

KurtsHouse_Kurt1_GiveFriendBall::
	goto_if_set FLAG_ENGINE_KURT_MAKING_BALLS, KurtsHouse_KurtMakingBallsScript
	message KurtsHouseKurtJustFinishedYourBallText
	waitmessage
	waitbuttonpress
	giveitem ITEM_FRIEND_BALL, VAR_KURT_GIVEN_APRICORN_QTY
	compare VAR_RESULT, FALSE
	goto_if_eq KurtsHouse_Kurt1_NoRoomForBall
	clearflag FLAG_GAVE_KURT_GRN_APRICORN
	goto KurtsHouse_Kurt1__ThatTurnedOutGreat

KurtsHouse_Kurt1_GiveFastBall::
	goto_if_set FLAG_ENGINE_KURT_MAKING_BALLS, KurtsHouse_KurtMakingBallsScript
	message KurtsHouseKurtJustFinishedYourBallText
	waitmessage
	waitbuttonpress
	giveitem ITEM_FAST_BALL, VAR_KURT_GIVEN_APRICORN_QTY
	compare VAR_RESULT, FALSE
	goto_if_eq KurtsHouse_Kurt1_NoRoomForBall
	clearflag FLAG_GAVE_KURT_WHT_APRICORN
	goto KurtsHouse_Kurt1__ThatTurnedOutGreat

KurtsHouse_Kurt1_GiveHeavyBall::
	goto_if_set FLAG_ENGINE_KURT_MAKING_BALLS, KurtsHouse_KurtMakingBallsScript
	message KurtsHouseKurtJustFinishedYourBallText
	waitmessage
	waitbuttonpress
	giveitem ITEM_HEAVY_BALL, VAR_KURT_GIVEN_APRICORN_QTY
	compare VAR_RESULT, FALSE
	goto_if_eq KurtsHouse_Kurt1_NoRoomForBall
	clearflag FLAG_GAVE_KURT_BLK_APRICORN
	goto KurtsHouse_Kurt1__ThatTurnedOutGreat

KurtsHouse_Kurt1_GiveLoveBall::
	goto_if_set FLAG_ENGINE_KURT_MAKING_BALLS, KurtsHouse_KurtMakingBallsScript
	message KurtsHouseKurtJustFinishedYourBallText
	waitmessage
	waitbuttonpress
	giveitem ITEM_LOVE_BALL, VAR_KURT_GIVEN_APRICORN_QTY
	compare VAR_RESULT, FALSE
	goto_if_eq KurtsHouse_Kurt1_NoRoomForBall
	clearflag FLAG_GAVE_KURT_PNK_APRICORN
	goto KurtsHouse_Kurt1__ThatTurnedOutGreat

KurtsHouse_Kurt1_CanGiveGSBallToKurt::
	goto_if_set FLAG_GAVE_GS_BALL_TO_KURT, KurtsHouse_Kurt1_GaveGSBallToKurt
	checkitem ITEM_GS_BALL, 1
	compare VAR_RESULT, FALSE
	goto_if_eq KurtsHouse_Kurt1_NoGSBall
	message KurtsHouseKurtWhatIsThatText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_GAVE_GS_BALL_TO_KURT
	removeitem ITEM_GS_BALL, 1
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


KurtsHouse_KurtMakingBallsScript::
	goto_if_unset FLAG_BUGGING_KURT_TOO_MUCH, KurtsHouse_Script_FirstTimeBuggingKurt
	message KurtsHouseKurtDontBotherMeText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 4, DIR_NORTH
	releaseall
	end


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


KurtsHouse_Script_FirstTimeBuggingKurt::
	message KurtsHouseKurtGranddaughterHelpingWorkFasterText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 4, DIR_NORTH
	setflag FLAG_BUGGING_KURT_TOO_MUCH
	releaseall
	end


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



KurtsHouse_Kurt1_AskApricorn::
	message KurtsHouseKurtAskYouHaveAnApricornText
	waitmessage
	waitbuttonpress
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_3
	call Crystal_EventScript_SelectApricornForKurt
	compare VAR_RESULT, 0
	goto_if_eq KurtsHouse_Kurt1_Cancel
	compare VAR_RESULT, ITEM_BLU_APRICORN
	goto_if_eq KurtsHouse_Kurt1_Blu
	compare VAR_RESULT, ITEM_YLW_APRICORN
	goto_if_eq KurtsHouse_Kurt1_Ylw
	compare VAR_RESULT, ITEM_GRN_APRICORN
	goto_if_eq KurtsHouse_Kurt1_Grn
	compare VAR_RESULT, ITEM_WHT_APRICORN
	goto_if_eq KurtsHouse_Kurt1_Wht
	compare VAR_RESULT, ITEM_BLK_APRICORN
	goto_if_eq KurtsHouse_Kurt1_Blk
	compare VAR_RESULT, ITEM_PNK_APRICORN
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


KurtsHouse_KurtsGranddaughter2Subscript_GSBall::
	message KurtsHouse_KurtsGranddaughterGSBallText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 5, DIR_EAST
	releaseall
	end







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
