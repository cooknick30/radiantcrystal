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

Route12SuperRodHouse_OfferSuperRodText:
	.string "I'm the FISHING\n"
	.string "GURU's younger\l"
	.string "brother.\p"
	.string "I can see that you\n"
	.string "like fishing.\p"
	.string "There's no doubt\n"
	.string "in my mind at all!\p"
	.string "So? I know I'm\n"
	.string "right.$"

Route12SuperRodHouseFishingGuruScript_Refused::
	message Route12SuperRodHouse_DontWantSuperRodText
	waitmessage
	waitbuttonpress
	goto Route12SuperRodHouseFishingGuruScript_NoRoom

Route12SuperRodHouse_GiveSuperRodText:
	.string "Yes, yes. Just as\n"
	.string "I thought!\p"
	.string "Here, fishing fan!\n"
	.string "Take this--it's a\l"
	.string "SUPER ROD.$"

Route12SuperRodHouseFishingGuruScript_NoRoom::
	closemessage
	releaseall
	end

Route12SuperRodHouse_GaveSuperRodText:
	.string "Try your hand at\n"
	.string "fishing wherever\l"
	.string "there is water.\p"
	.string "Remember--you can\n"
	.string "catch different\p"
	.string "POKéMON using\n"
	.string "different RODS.$"

Route12SuperRodHouse_DontWantSuperRodText:
	.string "Huh? My own eyes\n"
	.string "deceived me?$"
