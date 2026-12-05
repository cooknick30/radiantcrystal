AzaleaTown_CharcoalKiln_MapScripts::
	.byte 0


CharcoalKilnBoss::
	lock
	faceplayer
	goto_if_set FLAG_GOT_HM01_CUT, CharcoalKilnBoss_GotCut
	goto_if_set FLAG_CLEARED_SLOWPOKE_WELL, CharcoalKilnBoss_SavedSlowpoke
	message CharcoalKilnBossText1
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CharcoalKilnBoss_GotCut::
	message CharcoalKilnBossText3
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CharcoalKilnBoss_SavedSlowpoke::
	message CharcoalKilnBossText2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CharcoalKilnBossText1:
	.string "All the SLOWPOKE\n"
	.string "have disappeared\l"
	.string "from the town.\p"
	.string "The forest's pro-\n"
	.string "tector may be\l"
	.string "angry with us…\p"
	.string "It may be a bad\n"
	.string "omen. We should\l"
	.string "stay in.$"

CharcoalKilnBossText3:
	.string "You chased off\n"
	.string "TEAM ROCKET and\p"
	.string "went to ILEX\n"
	.string "FOREST alone?\p"
	.string "That takes guts!\n"
	.string "I like that. Come\l"
	.string "train with us.$"

CharcoalKilnBossText2:
	.string "The SLOWPOKE have\n"
	.string "returned…\p"
	.string "But my APPRENTICE\n"
	.string "hasn't come back\l"
	.string "from ILEX FOREST.\p"
	.string "Where in the world\n"
	.string "is that lazy guy?$"

CharcoalKilnApprentice::
	lock
	faceplayer
	goto_if_set FLAG_GOT_CHARCOAL_IN_CHARCOAL_KILN, CharcoalKilnApprentice_YoureTheCoolest
	goto_if_set FLAG_GOT_HM01_CUT, CharcoalKilnApprentice_Thanks
	message CharcoalKilnApprenticeText1
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CharcoalKilnApprentice_YoureTheCoolest::
	message CharcoalKilnApprenticeText3
	waitmessage
	waitbuttonpress
	goto CharcoalKilnApprentice_Done

CharcoalKilnApprentice_Thanks::
	message CharcoalKilnApprenticeText2
	waitmessage
	waitbuttonpress
	giveitem ITEM_CHARCOAL, 1
	compare VAR_RESULT, FALSE
	goto_if_eq CharcoalKilnApprentice_Done
	setflag FLAG_GOT_CHARCOAL_IN_CHARCOAL_KILN
	closemessage
	releaseall
	end

CharcoalKilnApprenticeText1:
	.string "Where have all the\n"
	.string "SLOWPOKE gone?\p"
	.string "Are they out play-\n"
	.string "ing somewhere?$"

CharcoalKilnApprenticeText3:
	.string "The SLOWPOKE came\n"
	.string "back, and you even\l"
	.string "found FARFETCH'D.\p"
	.string "You're the cool-\n"
	.string "est, man!$"

CharcoalKilnApprentice_Done::
	closemessage
	releaseall
	end

CharcoalKilnApprenticeText2:
	.string "I'm sorry--I for-\n"
	.string "got to thank you.\p"
	.string "This is CHARCOAL\n"
	.string "that I made.\p"
	.string "Fire-type POKéMON\n"
	.string "would be happy to\l"
	.string "hold that.$"

CharcoalKilnFarfetchd::
	lock
	faceplayer
	message CharcoalKiln_FarfetchdText
	waitmessage
	playmoncry SPECIES_FARFETCHD, 0
	waitbuttonpress
	closemessage
	releaseall
	end

CharcoalKiln_FarfetchdText:
	.string "FARFETCH'D: Kwaa!$"

CharcoalKilnBookshelf::
	lockall
	goto Crystal_Std_MagazineBookshelfScript

CharcoalKilnRadio::
	lockall
	goto Crystal_Std_Radio2Script
