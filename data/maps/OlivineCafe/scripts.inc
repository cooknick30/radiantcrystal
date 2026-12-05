OlivineCafe_MapScripts::
	.byte 0


OlivineCafeFishingGuruScript::
	msgbox OlivineCafeFishingGuruScript_Text_0, MSGBOX_NPC
	return


OlivineCafeSailorScript::
	msgbox OlivineCafeSailorScript_Text_0, MSGBOX_NPC
	return


OlivineCafeStrengthSailorScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_HM04_STRENGTH, OlivineCafeStrengthSailorScript_GotStrength
	message OlivineCafeStrengthSailorText
	waitmessage
	waitbuttonpress
	giveitem ITEM_HM04_STRENGTH, 1
	setflag FLAG_GOT_HM04_STRENGTH
	goto OlivineCafeStrengthSailorScript_GotStrength

OlivineCafeStrengthSailorScript_GotStrength::
	message OlivineCafeStrengthSailorText_GotStrength
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OlivineCafeStrengthSailorText:
	.string "Hah! Your POKéMON\n"
	.string "sure look like\l"
	.string "lightweights!\p"
	.string "They don't have\n"
	.string "the power to move\l"
	.string "boulders aside.\p"
	.string "Here, use this\n"
	.string "and teach them\l"
	.string "STRENGTH!$"

OlivineCafeStrengthSailorText_GotStrength:
	.string "On the sea, the\n"
	.string "only thing you can\p"
	.string "count on is your\n"
	.string "own good self!\p"
	.string "I'm so proud of my\n"
	.string "buff bod!$"

OlivineCafeFishingGuruScript_Text_0:
	.string "OLIVINE CAFE's\n"
	.string "menu is chock full\p"
	.string "of hearty fare for\n"
	.string "beefy SAILORS!$"

OlivineCafeSailorScript_Text_0:
	.string "Whenever I roll\n"
	.string "into this town, I\p"
	.string "always visit the\n"
	.string "OLIVINE CAFE.\p"
	.string "Everything on the\n"
	.string "menu makes me feel\p"
	.string "stronger. I can't\n"
	.string "stop eating!$"
