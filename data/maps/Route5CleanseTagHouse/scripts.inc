Route5CleanseTagHouse_MapScripts::
	.byte 0


Route5CleanseTagHouseTeacherScript::
	msgbox Route5CleanseTagHouseTeacherScript_Text_0, MSGBOX_NPC
	return


Route5CleanseTagHouseGrannyScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_CLEANSE_TAG, Route5CleanseTagHouseGrannyScript_GotCleanseTag
	message Route5CleanseTagHouseGrannyText1
	waitmessage
	waitbuttonpress
	giveitem ITEM_CLEANSE_TAG, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route5CleanseTagHouseGrannyScript_NoRoom
	setflag FLAG_GOT_CLEANSE_TAG
	goto Route5CleanseTagHouseGrannyScript_GotCleanseTag

Route5CleanseTagHouseGrannyScript_GotCleanseTag::
	message Route5CleanseTagHouseGrannyText2
	waitmessage
	waitbuttonpress
	goto Route5CleanseTagHouseGrannyScript_NoRoom

Route5CleanseTagHouseGrannyText1:
	.string "Eeyaaaah!\p"
	.string "I sense a sinister\n"
	.string "shadow hovering\l"
	.string "over you.\p"
	.string "Take this to ward\n"
	.string "it off!$"

Route5CleanseTagHouseGrannyScript_NoRoom::
	closemessage
	releaseall
	end

Route5CleanseTagHouseGrannyText2:
	.string "You were in mortal\n"
	.string "danger, but you\l"
	.string "are protected now.$"

Route5CleanseTagHouse_HouseForSaleBookshelf::
	lockall
	goto Crystal_Std_DifficultBookshelfScript

Route5CleanseTagHouseTeacherScript_Text_0:
	.string "My grandma is into\n"
	.string "warding off what\p"
	.string "she believes to be\n"
	.string "evil spirits.\p"
	.string "I'm sorry that she\n"
	.string "startled you.$"
