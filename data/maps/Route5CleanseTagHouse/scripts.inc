Route5CleanseTagHouse_MapScripts::
	.byte 0


Route5CleanseTagHouseTeacherScript::
	msgbox Route5CleanseTagHouse_Text_Route5CleanseTagHouseTeacherText, MSGBOX_NPC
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


Route5CleanseTagHouseGrannyScript_NoRoom::
	closemessage
	releaseall
	end


Route5CleanseTagHouse_HouseForSaleBookshelf::
	lockall
	goto Crystal_Std_DifficultBookshelfScript
