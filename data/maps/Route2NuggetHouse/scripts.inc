Route2NuggetHouse_MapScripts::
	.byte 0


Route2NuggetHouseFisherScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_NUGGET_FROM_GUY, Route2NuggetHouseFisherScript_GotNugget
	message Route2NuggetHouseFisherText
	waitmessage
	waitbuttonpress
	giveitem ITEM_NUGGET, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route2NuggetHouseFisherScript_NoRoom
	setflag FLAG_GOT_NUGGET_FROM_GUY
	goto Route2NuggetHouseFisherScript_GotNugget

Route2NuggetHouseFisherScript_GotNugget::
	message Route2NuggetHouseFisherText_GotNugget
	waitmessage
	waitbuttonpress
	goto Route2NuggetHouseFisherScript_NoRoom

Route2NuggetHouseFisherText:
	.string "Hi! Wow, I'm glad\n"
	.string "to see you.\p"
	.string "You're the first\n"
	.string "visitor I've had\l"
	.string "in a long time.\p"
	.string "I'm super-happy!\n"
	.string "Let me give you a\l"
	.string "little present.$"

Route2NuggetHouseFisherScript_NoRoom::
	closemessage
	releaseall
	end

Route2NuggetHouseFisherText_GotNugget:
	.string "That's a NUGGET.\p"
	.string "I can't give you\n"
	.string "any nuggets of\p"
	.string "wisdom, so that'll\n"
	.string "have to do!$"
