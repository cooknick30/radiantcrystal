SafariZoneWardensHome_MapScripts::
	.byte 0


WardenPhoto::
	msgbox SafariZoneWardensHome_Text_WardenPhotoText, MSGBOX_SIGN
	return


SafariZonePhoto::
	msgbox SafariZoneWardensHome_Text_SafariZonePhotoText, MSGBOX_SIGN
	return


SafariZoneWardensHome_WardensGranddaughter::
	lock
	faceplayer
	goto_if_set FLAG_TALKED_TO_WARDENS_GRANDDAUGHTER, SafariZoneWardensHome_WardensGranddaughter_AlreadyMet
	message SafariZoneWardensHome_WardensGranddaughterText1
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_TALKED_TO_WARDENS_GRANDDAUGHTER
	releaseall
	end

SafariZoneWardensHome_WardensGranddaughter_AlreadyMet::
	message SafariZoneWardensHome_WardensGranddaughterText2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



SafariZoneWardensHome_WardensHomeBookshelf::
	lockall
	goto Crystal_Std_PictureBookshelfScript
