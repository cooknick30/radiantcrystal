BlackthornCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, BlackthornCity_MAP_SCRIPT_ON_TRANSITION_Chain
	.byte 0


BlackthornGramps1Script::
	msgbox BlackthornCity_Text_BlackthornGrampsRefusesEntryText, MSGBOX_NPC
	return


BlackthornGramps2Script::
	msgbox BlackthornCity_Text_BlackthornGrampsGrantsEntryText, MSGBOX_NPC
	return


BlackthornCooltrainerF1Script::
	msgbox BlackthornCity_Text_BlackthornCooltrainerF1Text, MSGBOX_NPC
	return


BlackthornYoungsterScript::
	msgbox BlackthornCity_Text_BlackthornYoungsterText, MSGBOX_NPC
	return


BlackthornCooltrainerF2Script::
	msgbox BlackthornCity_Text_BlackthornCooltrainerF2Text, MSGBOX_NPC
	return


BlackthornCitySign::
	msgbox BlackthornCity_Text_BlackthornCitySignText, MSGBOX_SIGN
	return


BlackthornGymSign::
	msgbox BlackthornCity_Text_BlackthornGymSignText, MSGBOX_SIGN
	return


MoveDeletersHouseSign::
	msgbox BlackthornCity_Text_MoveDeletersHouseSignText, MSGBOX_SIGN
	return


DragonDensSign::
	msgbox BlackthornCity_Text_DragonDensSignText, MSGBOX_SIGN
	return


BlackthornCityTrainerTips::
	msgbox BlackthornCity_Text_BlackthornCityTrainerTipsText, MSGBOX_SIGN
	return


BlackthornCityMartSign::
	msgbox Crystal_StdText_MartSignText, MSGBOX_SIGN
	return


BlackthornCityPokecenterSign::
	msgbox Crystal_StdText_PokecenterSignText, MSGBOX_SIGN
	return


BlackthornCityFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_BLACKTHORN
	end

BlackthornCitySantosCallback_Callback::
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 6
	goto_if_eq BlackthornCitySantosCallback_SantosAppears_Callback
	setflag FLAG_BLACKTHORN_CITY_SANTOS_OF_SATURDAY
	end

BlackthornCitySantosCallback_SantosAppears_Callback::
	clearflag FLAG_BLACKTHORN_CITY_SANTOS_OF_SATURDAY
	end

BlackthornCity_MAP_SCRIPT_ON_TRANSITION_Chain::
	call BlackthornCityFlypointCallback_Callback_Ret
	goto BlackthornCitySantosCallback_Callback

BlackthornCityFlypointCallback_Callback_Ret::
	call BlackthornCityFlypointCallback_Callback
	return

BlackthornCity_BlackthornSuperNerdScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_CLAIR, BlackthornCity_BlackthornSuperNerdScript_BeatClair
	goto_if_set FLAG_CLEARED_RADIO_TOWER, BlackthornCity_BlackthornSuperNerdScript_ClearedRadioTower
	message BlackthornCity_Text_ClairIsOut
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BlackthornCity_BlackthornSuperNerdScript_BeatClair::
	message BlackthornCity_Text_ClairIsBeaten
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BlackthornCity_BlackthornSuperNerdScript_ClearedRadioTower::
	message BlackthornCity_Text_ClairIsIn
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end




BlackthornCity_BlackthornBlackBeltScript::
	lock
	faceplayer
	goto_if_set FLAG_CLEARED_RADIO_TOWER, BlackthornCity_BlackthornBlackBeltScript_ClearedRadioTower
	message BlackthornCity_BlackBeltText_WeirdRadio
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BlackthornCity_BlackthornBlackBeltScript_ClearedRadioTower::
	message BlackthornCity_BlackBeltText_VoicesInMyHead
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



BlackthornCity_SantosScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_SPELL_TAG_FROM_SANTOS, BlackthornCity_SantosScript_Saturday
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 6
	goto_if_ne BlackthornCity_SantosScript_NotSaturday
	goto_if_set FLAG_MET_SANTOS_OF_SATURDAY, BlackthornCity_SantosScript_MetSantos
	message BlackthornCity_MeetSantosText
	waitmessage
	waitbuttonpress
	setflag FLAG_MET_SANTOS_OF_SATURDAY
	goto BlackthornCity_SantosScript_MetSantos

BlackthornCity_SantosScript_Saturday::
	message BlackthornCity_SantosSaturdayText
	waitmessage
	waitbuttonpress
	goto BlackthornCity_SantosScript_Done

BlackthornCity_SantosScript_NotSaturday::
	message BlackthornCity_SantosNotSaturdayText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BlackthornCity_SantosScript_MetSantos::
	message BlackthornCity_SantosGivesGiftText
	waitmessage
	waitbuttonpress
	giveitem ITEM_SPELL_TAG, 1
	compare VAR_RESULT, FALSE
	goto_if_eq BlackthornCity_SantosScript_Done
	setflag FLAG_GOT_SPELL_TAG_FROM_SANTOS
	message BlackthornCity_SantosGaveGiftText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



BlackthornCity_SantosScript_Done::
	closemessage
	releaseall
	end
