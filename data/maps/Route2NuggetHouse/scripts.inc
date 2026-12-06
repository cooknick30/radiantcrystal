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


Route2NuggetHouseFisherScript_NoRoom::
	closemessage
	releaseall
	end
