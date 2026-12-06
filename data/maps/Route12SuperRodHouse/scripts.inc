Route12SuperRodHouse_MapScripts::
	.byte 0


Route12SuperRodHouseFishingGuruScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_SUPER_ROD, Route12SuperRodHouseFishingGuruScript_GotSuperRod
	message Route12SuperRodHouse_OfferSuperRodText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq Route12SuperRodHouseFishingGuruScript_Refused
	message Route12SuperRodHouse_GiveSuperRodText
	waitmessage
	waitbuttonpress
	giveitem ITEM_SUPER_ROD, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route12SuperRodHouseFishingGuruScript_NoRoom
	setflag FLAG_GOT_SUPER_ROD
	goto Route12SuperRodHouseFishingGuruScript_GotSuperRod

Route12SuperRodHouseFishingGuruScript_GotSuperRod::
	message Route12SuperRodHouse_GaveSuperRodText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route12SuperRodHouseFishingGuruScript_Refused::
	message Route12SuperRodHouse_DontWantSuperRodText
	waitmessage
	waitbuttonpress
	goto Route12SuperRodHouseFishingGuruScript_NoRoom


Route12SuperRodHouseFishingGuruScript_NoRoom::
	closemessage
	releaseall
	end
