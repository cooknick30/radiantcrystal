GoldenrodCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodCity_MAP_SCRIPT_ON_TRANSITION_Chain
	.byte 0


GoldenrodCityPokefanMScript::
	msgbox GoldenrodCity_Text_GoldenrodCityPokefanMText, MSGBOX_NPC
	return


GoldenrodCityYoungster1Script::
	msgbox GoldenrodCity_Text_GoldenrodCityYoungster1Text, MSGBOX_NPC
	return


GoldenrodCityYoungster2Script::
	msgbox GoldenrodCity_Text_GoldenrodCityYoungster2Text, MSGBOX_NPC
	return


GoldenrodCityLassScript::
	msgbox GoldenrodCity_Text_GoldenrodCityLassText, MSGBOX_NPC
	return


GoldenrodCityGrampsScript::
	msgbox GoldenrodCity_Text_GoldenrodCityGrampsText, MSGBOX_NPC
	return


GoldenrodCityRocket1Script::
	msgbox GoldenrodCity_Text_GoldenrodCityRocket1Text, MSGBOX_NPC
	return


GoldenrodCityRocket2Script::
	msgbox GoldenrodCity_Text_GoldenrodCityRocket2Text, MSGBOX_NPC
	return


GoldenrodCityRocket3Script::
	msgbox GoldenrodCity_Text_GoldenrodCityRocket3Text, MSGBOX_NPC
	return


GoldenrodCityRocket4Script::
	msgbox GoldenrodCity_Text_GoldenrodCityRocket4Text, MSGBOX_NPC
	return


GoldenrodCityRocket5Script::
	msgbox GoldenrodCity_Text_GoldenrodCityRocket5Text, MSGBOX_NPC
	return


GoldenrodCityRocket6Script::
	msgbox GoldenrodCity_Text_GoldenrodCityRocket6Text, MSGBOX_NPC
	return


GoldenrodCityStationSign::
	msgbox GoldenrodCity_Text_GoldenrodCityStationSignText, MSGBOX_SIGN
	return


GoldenrodCityRadioTowerSign::
	msgbox GoldenrodCity_Text_GoldenrodCityRadioTowerSignText, MSGBOX_SIGN
	return


GoldenrodDeptStoreSign::
	msgbox GoldenrodCity_Text_GoldenrodDeptStoreSignText, MSGBOX_SIGN
	return


GoldenrodGymSign::
	msgbox GoldenrodCity_Text_GoldenrodGymSignText, MSGBOX_SIGN
	return


GoldenrodCitySign::
	msgbox GoldenrodCity_Text_GoldenrodCitySignText, MSGBOX_SIGN
	return


GoldenrodCityBikeShopSign::
	msgbox GoldenrodCity_Text_GoldenrodCityBikeShopSignText, MSGBOX_SIGN
	return


GoldenrodCityGameCornerSign::
	msgbox GoldenrodCity_Text_GoldenrodCityGameCornerSignText, MSGBOX_SIGN
	return


GoldenrodCityNameRaterSign::
	msgbox GoldenrodCity_Text_GoldenrodCityNameRaterSignText, MSGBOX_SIGN
	return


GoldenrodCityUndergroundSignNorth::
	msgbox GoldenrodCity_Text_GoldenrodCityUndergroundSignNorthText, MSGBOX_SIGN
	return


GoldenrodCityUndergroundSignSouth::
	msgbox GoldenrodCity_Text_GoldenrodCityUndergroundSignSouthText, MSGBOX_SIGN
	return


GoldenrodCityPokecenterSign::
	msgbox Crystal_StdText_PokecenterSignText, MSGBOX_SIGN
	return


GoldenrodCityFlowerShopSign::
	msgbox GoldenrodCity_Text_GoldenrodCityFlowerShopSignText, MSGBOX_SIGN
	return


GoldenrodCityFlypointAndFloriaCallback_Callback::
	setflag FLAG_VISITED_GOLDENROD_CITY
	setflag FLAG_ENGINE_REACHED_GOLDENROD
	goto_if_set FLAG_MET_FLORIA, GoldenrodCityFlypointAndFloriaCallback_FloriaDone_Callback
	clearflag FLAG_FLORIA_AT_SUDOWOODO
	goto GoldenrodCityFlypointAndFloriaCallback_FloriaDone_Callback

GoldenrodCityFlypointAndFloriaCallback_FloriaDone_Callback::
	end

GoldenrodCityMoveTutorCallback_Callback::
	goto_if_unset FLAG_BEAT_ELITE_FOUR, GoldenrodCityMoveTutorCallback_MoveTutorDone_Callback
	checkitem ITEM_COIN_CASE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodCityMoveTutorCallback_MoveTutorDisappear_Callback
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 3
	goto_if_eq GoldenrodCityMoveTutorCallback_MoveTutorAppear_Callback
	compare VAR_RESULT, 6
	goto_if_eq GoldenrodCityMoveTutorCallback_MoveTutorAppear_Callback
	goto GoldenrodCityMoveTutorCallback_MoveTutorDisappear_Callback

GoldenrodCityMoveTutorCallback_MoveTutorDone_Callback::
	end

GoldenrodCityMoveTutorCallback_MoveTutorDisappear_Callback::
	setflag FLAG_GOLDENROD_CITY_MOVE_TUTOR
	end

GoldenrodCityMoveTutorCallback_MoveTutorAppear_Callback::
	goto_if_set FLAG_ENGINE_DAILY_MOVE_TUTOR, GoldenrodCityMoveTutorCallback_MoveTutorDone_Callback
	clearflag FLAG_GOLDENROD_CITY_MOVE_TUTOR
	goto GoldenrodCityMoveTutorCallback_MoveTutorDone_Callback

GoldenrodCityFlypointAndFloriaCallback_CallbackSub::
	setflag FLAG_VISITED_GOLDENROD_CITY
	setflag FLAG_ENGINE_REACHED_GOLDENROD
	goto_if_set FLAG_MET_FLORIA, GoldenrodCityFlypointAndFloriaCallback_FloriaDone_CallbackSub
	clearflag FLAG_FLORIA_AT_SUDOWOODO
	goto GoldenrodCityFlypointAndFloriaCallback_FloriaDone_CallbackSub

GoldenrodCityFlypointAndFloriaCallback_FloriaDone_CallbackSub::
	return

GoldenrodCity_MAP_SCRIPT_ON_TRANSITION_Chain::
	call GoldenrodCityFlypointAndFloriaCallback_CallbackSub
	goto GoldenrodCityMoveTutorCallback_Callback

GoldenrodCityCooltrainerF1Script::
	lock
	faceplayer
	goto_if_set FLAG_CLEARED_RADIO_TOWER, GoldenrodCityCooltrainerF1Script_ClearedRadioTower
	message GoldenrodCityCooltrainerF1Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodCityCooltrainerF1Script_ClearedRadioTower::
	message GoldenrodCityCooltrainerF1Text_ClearedRadioTower
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



GoldenrodCityCooltrainerF2Script::
	lock
	faceplayer
	goto_if_set FLAG_SYS_HAS_RADIO_CARD, GoldenrodCityCooltrainerF2Script_GotRadioCard
	message GoldenrodCityCooltrainerF2Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodCityCooltrainerF2Script_GotRadioCard::
	message GoldenrodCityCooltrainerF2Text_GotRadioCard
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



GoldenrodCityRocketScoutScript::
	lock
	message GoldenrodCityRocketScoutText1
	waitmessage
	waitbuttonpress
	faceplayer
	message GoldenrodCityRocketScoutText2
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 8, DIR_NORTH
	releaseall
	end



GoldenrodCity_MoveTutorScript::
	lock
	faceplayer
	message GoldenrodCityMoveTutorAskTeachAMoveText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodCity_MoveTutorScript_Refused
	special Crystal_DisplayCoinCaseBalance
	message GoldenrodCityMoveTutorAsk4000CoinsOkayText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodCity_MoveTutorScript_Refused2
	setvar VAR_0x8004, 4000
	specialvar VAR_RESULT, Crystal_CheckCoins
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodCity_MoveTutorScript_NotEnoughMoney
	message GoldenrodCityMoveTutorWhichMoveShouldITeachText
	waitmessage
	multichoicedefault 0, 2, MULTI_CRYSTAL_MOVETUTORSCRIPT_MOVEMENUHEADER, 0, FALSE
	addvar VAR_RESULT, 1
	compare VAR_RESULT, 1
	goto_if_eq GoldenrodCity_MoveTutorScript_Flamethrower
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodCity_MoveTutorScript_Thunderbolt
	compare VAR_RESULT, 3
	goto_if_eq GoldenrodCity_MoveTutorScript_IceBeam
	goto GoldenrodCity_MoveTutorScript_Incompatible


GoldenrodCity_MoveTutorScript_Refused::
	message GoldenrodCityMoveTutorAwwButTheyreAmazingText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


GoldenrodCity_MoveTutorScript_Refused2::
	message GoldenrodCityMoveTutorHmTooBadText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodCity_MoveTutorScript_NotEnoughMoney::
	message GoldenrodCityMoveTutorYouDontHaveEnoughCoinsText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


GoldenrodCity_MoveTutorScript_Flamethrower::
	setvar VAR_RESULT, 1
	message GoldenrodCityMoveTutorMoveText
	waitmessage
	call Crystal_EventScript_MoveTutor
	compare VAR_RESULT, 0
	goto_if_eq GoldenrodCity_MoveTutorScript_TeachMove
	goto GoldenrodCity_MoveTutorScript_Incompatible

GoldenrodCity_MoveTutorScript_Thunderbolt::
	setvar VAR_RESULT, 2
	message GoldenrodCityMoveTutorMoveText
	waitmessage
	call Crystal_EventScript_MoveTutor
	compare VAR_RESULT, 0
	goto_if_eq GoldenrodCity_MoveTutorScript_TeachMove
	goto GoldenrodCity_MoveTutorScript_Incompatible

GoldenrodCity_MoveTutorScript_IceBeam::
	setvar VAR_RESULT, 3
	message GoldenrodCityMoveTutorMoveText
	waitmessage
	call Crystal_EventScript_MoveTutor
	compare VAR_RESULT, 0
	goto_if_eq GoldenrodCity_MoveTutorScript_TeachMove
	goto GoldenrodCity_MoveTutorScript_Incompatible

GoldenrodCity_MoveTutorScript_Incompatible::
	message GoldenrodCityMoveTutorBButText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end





GoldenrodCity_MoveTutorScript_TeachMove::
	message GoldenrodCityMoveTutorIfYouUnderstandYouveMadeItText
	waitmessage
	waitbuttonpress
	removecoins 4000
	waitse
	playse SE_SHOP
	special Crystal_DisplayCoinCaseBalance
	message GoldenrodCityMoveTutorFarewellKidText
	waitmessage
	waitbuttonpress
	closemessage
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 2
	goto_if_eq GoldenrodCity_MoveTutorScript_WalkAroundPlayer
	applymovement 15, GoldenrodCityMoveTutorEnterGameCornerMovement
	waitmovement 0
	goto GoldenrodCity_MoveTutorScript_GoInside




GoldenrodCity_MoveTutorScript_WalkAroundPlayer::
	applymovement 15, GoldenrodCityMoveTutorWalkAroundPlayerThenEnterGameCornerMovement
	waitmovement 0
	goto GoldenrodCity_MoveTutorScript_GoInside

GoldenrodCityMoveTutorEnterGameCornerMovement:
	walk_right
	walk_right
	walk_up
	step_end

GoldenrodCity_MoveTutorScript_GoInside::
	playse SE_DOOR
	removeobject 15
	clearflag FLAG_GOLDENROD_GAME_CORNER_MOVE_TUTOR
	setflag FLAG_ENGINE_DAILY_MOVE_TUTOR
	waitse
	releaseall
	end

GoldenrodCityMoveTutorWalkAroundPlayerThenEnterGameCornerMovement:
	walk_down
	walk_right
	walk_right
	walk_up
	walk_up
	step_end
