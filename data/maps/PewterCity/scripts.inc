PewterCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PewterCityFlypointCallback_Callback
	.byte 0


PewterCityCooltrainerFScript::
	msgbox PewterCity_Text_PewterCityCooltrainerFText, MSGBOX_NPC
	return


PewterCityBugCatcherScript::
	msgbox PewterCity_Text_PewterCityBugCatcherText, MSGBOX_NPC
	return


PewterCityFruitTree1::
	setvar VAR_0x8004, 28
	goto Crystal_EventScript_FruitTree
	return


PewterCityFruitTree2::
	setvar VAR_0x8004, 29
	goto Crystal_EventScript_FruitTree
	return


PewterCitySign::
	msgbox PewterCity_Text_PewterCitySignText, MSGBOX_SIGN
	return


PewterGymSign::
	msgbox PewterCity_Text_PewterGymSignText, MSGBOX_SIGN
	return


PewterMuseumSign::
	msgbox PewterCity_Text_PewterMuseumSignText, MSGBOX_SIGN
	return


PewterCityMtMoonGiftShopSign::
	msgbox PewterCity_Text_PewterCityMtMoonGiftShopSignText, MSGBOX_SIGN
	return


PewterCityWelcomeSign::
	msgbox PewterCity_Text_PewterCityWelcomeSignText, MSGBOX_SIGN
	return


PewterCityPokecenterSign::
	msgbox Crystal_StdText_PokecenterSignText, MSGBOX_SIGN
	return


PewterCityMartSign::
	msgbox Crystal_StdText_MartSignText, MSGBOX_SIGN
	return


PewterCityFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_PEWTER
	end

PewterCityGrampsScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_SILVER_WING, PewterCityGrampsScript_GotSilverWing
	message PewterCityGrampsText
	waitmessage
	waitbuttonpress
	giveitem ITEM_SILVER_WING, 1
	setflag FLAG_GOT_SILVER_WING
	closemessage
	releaseall
	end

PewterCityGrampsScript_GotSilverWing::
	message PewterCityGrampsText_GotSilverWing
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
