PokemonFanClub_MapScripts::
	.byte 0


PokemonFanClubReceptionistScript::
	msgbox PokemonFanClub_Text_PokemonFanClubReceptionistText, MSGBOX_NPC
	return


PokemonFanClubTeacherScript::
	msgbox PokemonFanClub_Text_PokemonFanClubTeacherText, MSGBOX_NPC
	return


PokemonFanClubClefairyDollScript::
	lock
	msgbox PokemonFanClub_Text_PokemonFanClubClefairyDollText
	release
	return


PokemonFanClubListenSign::
	msgbox PokemonFanClub_Text_PokemonFanClubListenSignText, MSGBOX_SIGN
	return


PokemonFanClubBraggingSign::
	msgbox PokemonFanClub_Text_PokemonFanClubBraggingSignText, MSGBOX_SIGN
	return


PokemonFanClubChairmanScript::
	lock
	faceplayer
	goto_if_set FLAG_LISTENED_TO_FAN_CLUB_PRESIDENT, PokemonFanClubChairmanScript_HeardSpeech
	goto_if_set FLAG_LISTENED_TO_FAN_CLUB_PRESIDENT_BUT_BAG_WAS_FULL, PokemonFanClubChairmanScript_HeardSpeechButBagFull
	message PokemonFanClubChairmanDidYouVisitToHearAboutMyMonText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq PokemonFanClubChairmanScript_NotListening
	message PokemonFanClubChairmanRapidashText
	waitmessage
	waitbuttonpress
	goto PokemonFanClubChairmanScript_HeardSpeechButBagFull

PokemonFanClubChairmanScript_HeardSpeech::
	message PokemonFanClubChairmanMoreTalesToTellText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

PokemonFanClubChairmanScript_HeardSpeechButBagFull::
	message PokemonFanClubChairmanIWantYouToHaveThisText
	waitmessage
	waitbuttonpress
	giveitem ITEM_RARE_CANDY, 1
	compare VAR_RESULT, FALSE
	goto_if_eq PokemonFanClubChairmanScript_BagFull
	setflag FLAG_LISTENED_TO_FAN_CLUB_PRESIDENT
	message PokemonFanClubChairmanItsARareCandyText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


PokemonFanClubChairmanScript_NotListening::
	message PokemonFanClubChairmanHowDisappointingText
	waitmessage
	waitbuttonpress
	goto PokemonFanClubChairmanScript_BagFull




PokemonFanClubChairmanScript_BagFull::
	closemessage
	releaseall
	end



PokemonFanClubClefairyGuyScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_LOST_ITEM_FROM_FAN_CLUB, PokemonFanClubClefairyGuyScript_GotLostItem
	goto_if_set FLAG_RETURNED_MACHINE_PART, PokemonFanClubClefairyGuyScript_FoundClefairyDoll
	message PokemonFanClubClefairyGuyClefairyIsSoAdorableText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

PokemonFanClubClefairyGuyScript_GotLostItem::
	message PokemonFanClubClefairyGuyGoingToGetARealClefairyText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

PokemonFanClubClefairyGuyScript_FoundClefairyDoll::
	message PokemonFanClubClefairyGuyMakingDoWithADollIFoundText
	waitmessage
	goto_if_set FLAG_MET_COPYCAT_FOUND_OUT_ABOUT_LOST_ITEM, PokemonFanClubClefairyGuyScript_MetCopycat
	waitbuttonpress
	closemessage
	releaseall
	end




PokemonFanClubClefairyGuyScript_MetCopycat::
	waitbuttonpress
	message PokemonFanClubClefairyGuyTakeThisDollBackToGirlText
	waitmessage
	waitbuttonpress
	waitse
	additem ITEM_LOST_ITEM, 1
	compare VAR_RESULT, FALSE
	goto_if_eq PokemonFanClubClefairyGuyScript_NoRoom
	removeobject 5
	message PokemonFanClubPlayerReceivedDollText
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	setvar VAR_0x8000, ITEM_LOST_ITEM
	call Crystal_EventScript_ItemNotify
	setflag FLAG_GOT_LOST_ITEM_FROM_FAN_CLUB
	closemessage
	releaseall
	end


PokemonFanClubClefairyGuyScript_NoRoom::
	message PokemonFanClubClefairyGuyPackIsJammedFullText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



PokemonFanClubBayleefScript::
	lock
	message PokemonFanClubBayleefText
	waitmessage
	playmoncry SPECIES_BAYLEEF, 0
	waitbuttonpress
	closemessage
	releaseall
	end
