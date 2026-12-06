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



CharcoalKilnApprentice_Done::
	closemessage
	releaseall
	end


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


CharcoalKilnBookshelf::
	lockall
	goto Crystal_Std_MagazineBookshelfScript

CharcoalKilnRadio::
	lockall
	goto Crystal_Std_Radio2Script
