VermilionCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VermilionCityFlypointCallback_Callback
	.byte 0


VermilionCityTeacherScript::
	msgbox VermilionCity_Text_VermilionCityTeacherText, MSGBOX_NPC
	return


VermilionMachopOwner::
	msgbox VermilionCity_Text_VermilionMachopOwnerText, MSGBOX_NPC
	return


VermilionCitySuperNerdScript::
	msgbox VermilionCity_Text_VermilionCitySuperNerdText, MSGBOX_NPC
	return


VermilionCitySign::
	msgbox VermilionCity_Text_VermilionCitySignText, MSGBOX_SIGN
	return


VermilionGymSign::
	msgbox VermilionCity_Text_VermilionGymSignText, MSGBOX_SIGN
	return


PokemonFanClubSign::
	msgbox VermilionCity_Text_PokemonFanClubSignText, MSGBOX_SIGN
	return


VermilionCityDiglettsCaveSign::
	msgbox VermilionCity_Text_VermilionCityDiglettsCaveSignText, MSGBOX_SIGN
	return


VermilionCityPortSign::
	msgbox VermilionCity_Text_VermilionCityPortSignText, MSGBOX_SIGN
	return


VermilionCityPokecenterSign::
	msgbox Crystal_StdText_PokecenterSignText, MSGBOX_SIGN
	return


VermilionCityMartSign::
	msgbox Crystal_StdText_MartSignText, MSGBOX_SIGN
	return


VermilionCityFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_VERMILION
	end

VermilionCity_VermilionMachop::
	lock
	message VermilionCity_VermilionMachopText1
	waitmessage
	playmoncry SPECIES_MACHOP, 0
	waitbuttonpress
	closemessage
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 7
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	message VermilionCity_VermilionMachopText2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



VermilionCity_VermilionSnorlax::
	lock
	@ TODO: special SnorlaxAwake
	compare VAR_RESULT, FALSE
	goto_if_ne VermilionCity_VermilionSnorlax_Awake
	message VermilionCitySnorlaxSleepingText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

VermilionCity_VermilionSnorlax_Awake::
	message VermilionCityRadioNearSnorlaxText
	waitmessage
	delay 30
	playmoncry SPECIES_SNORLAX, 0
	closemessage
	@ loadvar VAR_BATTLETYPE, BATTLETYPE_FORCEITEM: Emerald scripted wild battles cannot be run from
	setwildbattle SPECIES_SNORLAX, 50, ITEM_NONE
	dowildbattle
	special Crystal_GetBattleResult
	removeobject 5
	setflag FLAG_FOUGHT_SNORLAX
	releaseall
	end



VermilionCity_VermilionGymBadgeGuy::
	lock
	faceplayer
	goto_if_set FLAG_GOT_HP_UP_FROM_VERMILION_GUY, VermilionCity_VermilionGymBadgeGuy_AlreadyGotItem
	specialvar VAR_RESULT, Crystal_CountBadges
	compare VAR_RESULT, 16
	goto_if_eq VermilionCity_VermilionGymBadgeGuy_AllBadges
	compare VAR_RESULT, 13
	goto_if_gt VermilionCity_VermilionGymBadgeGuy_MostBadges
	compare VAR_RESULT, 9
	goto_if_gt VermilionCity_VermilionGymBadgeGuy_SomeBadges
	message VermilionCityBadgeGuyTrainerText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

VermilionCity_VermilionGymBadgeGuy_AlreadyGotItem::
	message VermilionCityBadgeGuyBattleEdgeText
	waitmessage
	waitbuttonpress
	goto VermilionCity_VermilionGymBadgeGuy_Done

VermilionCity_VermilionGymBadgeGuy_AllBadges::
	message VermilionCityBadgeGuyAllBadgesText
	waitmessage
	waitbuttonpress
	giveitem ITEM_HP_UP, 1
	compare VAR_RESULT, FALSE
	goto_if_eq VermilionCity_VermilionGymBadgeGuy_Done
	setflag FLAG_GOT_HP_UP_FROM_VERMILION_GUY
	goto VermilionCity_VermilionGymBadgeGuy_AlreadyGotItem

VermilionCity_VermilionGymBadgeGuy_MostBadges::
	message VermilionCityBadgeGuyMostBadgesText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

VermilionCity_VermilionGymBadgeGuy_SomeBadges::
	message VermilionCityBadgeGuySomeBadgesText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



VermilionCity_VermilionGymBadgeGuy_Done::
	closemessage
	releaseall
	end
