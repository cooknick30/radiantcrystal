PewterCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PewterCityFlypointCallback_Callback
	.byte 0


PewterCityCooltrainerFScript::
	msgbox PewterCityCooltrainerFScript_Text_0, MSGBOX_NPC
	return


PewterCityBugCatcherScript::
	msgbox PewterCityBugCatcherScript_Text_0, MSGBOX_NPC
	return


PewterCitySign::
	msgbox PewterCitySign_Text_0, MSGBOX_SIGN
	return


PewterGymSign::
	msgbox PewterGymSign_Text_0, MSGBOX_SIGN
	return


PewterMuseumSign::
	msgbox PewterMuseumSign_Text_0, MSGBOX_SIGN
	return


PewterCityMtMoonGiftShopSign::
	msgbox PewterCityMtMoonGiftShopSign_Text_0, MSGBOX_SIGN
	return


PewterCityWelcomeSign::
	msgbox PewterCityWelcomeSign_Text_0, MSGBOX_SIGN
	return


PewterCityPokecenterSign::
	msgbox PewterCityPokecenterSign_Text_0, MSGBOX_SIGN
	return


PewterCityMartSign::
	msgbox PewterCityMartSign_Text_0, MSGBOX_SIGN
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
	@ TODO: verbosegiveitem SILVER_WING
	setvar VAR_RESULT, FALSE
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

PewterCityGrampsText:
	.string "Ah, you came all\n"
	.string "the way out here\l"
	.string "from JOHTO?\p"
	.string "That brings back\n"
	.string "memories. When I\p"
	.string "was young, I went\n"
	.string "to JOHTO to train.\p"
	.string "You remind me so\n"
	.string "much of what I was\p"
	.string "like as a young\n"
	.string "man.\p"
	.string "Here. I want you\n"
	.string "to have this item\l"
	.string "I found in JOHTO.$"

PewterCityGrampsText_GotSilverWing:
	.string "Going to new, un-\n"
	.string "known places and\l"
	.string "seeing new people…\p"
	.string "Those are the joys\n"
	.string "of travel.$"

PewterCityCooltrainerFScript_Text_0:
	.string "Have you visited\n"
	.string "PEWTER GYM?\p"
	.string "The LEADER uses\n"
	.string "rock-type POKéMON.$"

PewterCityBugCatcherScript_Text_0:
	.string "At night, CLEFAIRY\n"
	.string "come out to play\l"
	.string "at MT.MOON.\p"
	.string "But not every\n"
	.string "night.$"

PewterCitySign_Text_0:
	.string "PEWTER CITY\n"
	.string "A Stone Gray City$"

PewterGymSign_Text_0:
	.string "PEWTER CITY\n"
	.string "POKéMON GYM\l"
	.string "LEADER: BROCK\p"
	.string "The Rock Solid\n"
	.string "POKéMON Trainer$"

PewterMuseumSign_Text_0:
	.string "There's a notice\n"
	.string "here…\p"
	.string "PEWTER MUSEUM OF\n"
	.string "SCIENCE is closed\l"
	.string "for renovations…$"

PewterCityMtMoonGiftShopSign_Text_0:
	.string "There's a notice\n"
	.string "here…\p"
	.string "MT.MOON GIFT SHOP\n"
	.string "NOW OPEN!$"

PewterCityWelcomeSign_Text_0:
	.string "WELCOME TO\n"
	.string "PEWTER CITY!$"

PewterCityPokecenterSign_Text_0:
	.string "Heal Your POKéMON!\n"
	.string "POKéMON CENTER$"

PewterCityMartSign_Text_0:
	.string "For All Your\n"
	.string "POKéMON Needs\p"
	.string "POKéMON MART$"
