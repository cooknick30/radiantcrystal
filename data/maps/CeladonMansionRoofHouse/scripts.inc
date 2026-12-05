CeladonMansionRoofHouse_MapScripts::
	.byte 0


CeladonMansionRoofHousePharmacistScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_TM03_CURSE, CeladonMansionRoofHousePharmacistScript_GotCurse
	message CeladonMansionRoofHousePharmacistIntroText
	waitmessage
	waitbuttonpress
	specialvar VAR_RESULT, Crystal_GetTimeOfDay
	compare VAR_RESULT, TIME_NIGHT
	goto_if_eq CeladonMansionRoofHousePharmacistScript_Night
	message CeladonMansionRoofHousePharmacistNotNightText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeladonMansionRoofHousePharmacistScript_GotCurse::
	message CeladonMansionRoofHousePharmacistCurseText
	waitmessage
	waitbuttonpress
	goto CeladonMansionRoofHousePharmacistScript_NoRoom

CeladonMansionRoofHousePharmacistIntroText:
	.string "Let me recount a\n"
	.string "terrifying tale…$"

CeladonMansionRoofHousePharmacistScript_Night::
	message CeladonMansionRoofHousePharmacistStoryText
	waitmessage
	waitbuttonpress
	@ TODO: verbosegiveitem TM_CURSE
	setvar VAR_RESULT, FALSE
	compare VAR_RESULT, FALSE
	goto_if_eq CeladonMansionRoofHousePharmacistScript_NoRoom
	setflag FLAG_GOT_TM03_CURSE
	goto CeladonMansionRoofHousePharmacistScript_GotCurse

CeladonMansionRoofHousePharmacistNotNightText:
	.string "Then again, it's\n"
	.string "not as scary while\p"
	.string "it's still light\n"
	.string "outside.\p"
	.string "Come back after\n"
	.string "sunset, OK?$"

CeladonMansionRoofHousePharmacistCurseText:
	.string "TM03 is CURSE.\p"
	.string "It's a terrifying\n"
	.string "move that slowly\p"
	.string "whittles down the\n"
	.string "victim's HP.$"

CeladonMansionRoofHousePharmacistScript_NoRoom::
	closemessage
	releaseall
	end

CeladonMansionRoofHousePharmacistStoryText:
	.string "Once upon a time,\n"
	.string "there was a little\p"
	.string "boy who was given\n"
	.string "a new BICYCLE…\p"
	.string "He wanted to try\n"
	.string "it right away…\p"
	.string "He was having so\n"
	.string "much fun that he\p"
	.string "didn't notice the\n"
	.string "sun had set…\p"
	.string "While riding home\n"
	.string "in the pitch-black\p"
	.string "night, the bike\n"
	.string "suddenly slowed!\p"
	.string "The pedals became\n"
	.string "heavy!\p"
	.string "When he stopped\n"
	.string "pedaling, the bike\p"
	.string "began slipping\n"
	.string "backwards!\p"
	.string "It was as if the\n"
	.string "bike were cursed\p"
	.string "and trying to drag\n"
	.string "him into oblivion!\p"
	.string "…\p"
	.string "…\p"
	.string "SHRIEEEEK!\p"
	.string "The boy had been\n"
	.string "riding uphill on\l"
	.string "CYCLING ROAD!\p"
	.string "…\n"
	.string "Ba-dum ba-dum!\p"
	.string "For listening so\n"
	.string "patiently, you may\l"
	.string "take this--TM03!$"
