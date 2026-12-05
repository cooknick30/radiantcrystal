TinTowerRoof_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, TinTowerRoofHoOhCallback_Callback
	.byte 0


TinTowerRoofHoOhCallback_Callback::
	goto_if_set FLAG_FOUGHT_HO_OH, TinTowerRoofHoOhCallback_NoAppear_Callback
	@ TODO: checkitem RAINBOW_WING
	setvar VAR_RESULT, FALSE
	compare VAR_RESULT, FALSE
	goto_if_ne TinTowerRoofHoOhCallback_Appear_Callback
	goto TinTowerRoofHoOhCallback_NoAppear_Callback

TinTowerRoofHoOhCallback_NoAppear_Callback::
	setflag FLAG_TIN_TOWER_ROOF_HO_OH
	end

TinTowerRoofHoOhCallback_Appear_Callback::
	clearflag FLAG_TIN_TOWER_ROOF_HO_OH
	end

TinTowerRoof_TinTowerHoOh::
	lock
	faceplayer
	message TinTowerRoof_HoOhText
	waitmessage
	playmoncry SPECIES_HO_OH, 0
	delay 30
	closemessage
	setflag FLAG_FOUGHT_HO_OH
	@ loadvar VAR_BATTLETYPE, BATTLETYPE_FORCEITEM: Emerald scripted wild battles cannot be run from
	setwildbattle SPECIES_HO_OH, 60, ITEM_NONE
	dowildbattle
	removeobject 1
	setflag FLAG_SET_WHEN_FOUGHT_HO_OH
	releaseall
	end

TinTowerRoof_HoOhText:
	.string "Shaoooh!$"
