WhirlIslandLugiaChamber_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, WhirlIslandLugiaChamberLugiaCallback_Callback
	.byte 0


WhirlIslandLugiaChamberLugiaCallback_Callback::
	goto_if_set FLAG_FOUGHT_LUGIA, WhirlIslandLugiaChamberLugiaCallback_NoAppear_Callback
	@ TODO: checkitem SILVER_WING
	setvar VAR_RESULT, FALSE
	compare VAR_RESULT, FALSE
	goto_if_ne WhirlIslandLugiaChamberLugiaCallback_Appear_Callback
	goto WhirlIslandLugiaChamberLugiaCallback_NoAppear_Callback

WhirlIslandLugiaChamberLugiaCallback_NoAppear_Callback::
	setflag FLAG_WHIRL_ISLAND_LUGIA_CHAMBER_LUGIA
	end

WhirlIslandLugiaChamberLugiaCallback_Appear_Callback::
	clearflag FLAG_WHIRL_ISLAND_LUGIA_CHAMBER_LUGIA
	end

WhirlIslandLugiaChamber_Lugia::
	lock
	faceplayer
	message WhirlIslandLugiaChamber_LugiaText
	waitmessage
	playmoncry SPECIES_LUGIA, 0
	delay 30
	closemessage
	setflag FLAG_FOUGHT_LUGIA
	@ loadvar VAR_BATTLETYPE, BATTLETYPE_FORCEITEM: Emerald scripted wild battles cannot be run from
	setwildbattle SPECIES_LUGIA, 60, ITEM_NONE
	dowildbattle
	removeobject 1
	releaseall
	end

WhirlIslandLugiaChamber_LugiaText:
	.string "Gyaaas!$"
