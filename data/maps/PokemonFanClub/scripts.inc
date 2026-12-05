PokemonFanClub_MapScripts::
	.byte 0


PokemonFanClubReceptionistScript::
	msgbox PokemonFanClubReceptionistScript_Text_0, MSGBOX_NPC
	return


PokemonFanClubTeacherScript::
	msgbox PokemonFanClubTeacherScript_Text_0, MSGBOX_NPC
	return


PokemonFanClubClefairyDollScript::
	lock
	msgbox PokemonFanClubClefairyDollScript_Text_0
	release
	return


PokemonFanClubListenSign::
	msgbox PokemonFanClubListenSign_Text_0, MSGBOX_SIGN
	return


PokemonFanClubBraggingSign::
	msgbox PokemonFanClubBraggingSign_Text_0, MSGBOX_SIGN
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

PokemonFanClubChairmanDidYouVisitToHearAboutMyMonText:
	.string "I'm the CHAIRMAN\n"
	.string "of the POKéMON FAN\l"
	.string "CLUB.\p"
	.string "I've raised over\n"
	.string "150 POKéMON.\p"
	.string "I'm very fussy\n"
	.string "when it comes to\l"
	.string "POKéMON.\p"
	.string "Did you visit just\n"
	.string "to hear about my\l"
	.string "POKéMON?$"

PokemonFanClubChairmanScript_NotListening::
	message PokemonFanClubChairmanHowDisappointingText
	waitmessage
	waitbuttonpress
	goto PokemonFanClubChairmanScript_BagFull

PokemonFanClubChairmanRapidashText:
	.string "Good!\n"
	.string "Then listen up!\p"
	.string "So… my favorite\n"
	.string "RAPIDASH…\p"
	.string "It… cute… lovely…\n"
	.string "smart… unbearably…\l"
	.string "plus… amazing… oh…\l"
	.string "you think so?…\l"
	.string "Too much… wild…\l"
	.string "beautiful… kindly…\l"
	.string "love it!\p"
	.string "Hug it… when…\n"
	.string "sleeping… warm and\l"
	.string "cuddly… Oh, and…\l"
	.string "spectacular…\l"
	.string "ravishing… simply\l"
	.string "divine…\l"
	.string "Oops! Look at the\l"
	.string "time! I've kept\l"
	.string "you too long!$"

PokemonFanClubChairmanMoreTalesToTellText:
	.string "Hello, {PLAYER}!\p"
	.string "Did you come see\n"
	.string "me about my POKé-\l"
	.string "MON again?\p"
	.string "No? Oh… I had more\n"
	.string "tales to tell…$"

PokemonFanClubChairmanIWantYouToHaveThisText:
	.string "Thanks for hearing\n"
	.string "me out. I want you\l"
	.string "to have this!$"

PokemonFanClubChairmanScript_BagFull::
	closemessage
	releaseall
	end

PokemonFanClubChairmanItsARareCandyText:
	.string "It's a RARE CANDY\n"
	.string "that makes POKéMON\l"
	.string "stronger.\p"
	.string "I prefer making my\n"
	.string "POKéMON stronger\p"
	.string "by battling, so\n"
	.string "you can have it.$"

PokemonFanClubChairmanHowDisappointingText:
	.string "How disappointing…\p"
	.string "Come back if you\n"
	.string "want to listen.$"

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

PokemonFanClubClefairyGuyClefairyIsSoAdorableText:
	.string "I love the way\n"
	.string "CLEFAIRY waggles\p"
	.string "its finger when\n"
	.string "it's trying to use\p"
	.string "METRONOME.\n"
	.string "It's so adorable!$"

PokemonFanClubClefairyGuyGoingToGetARealClefairyText:
	.string "You watch. I'm\n"
	.string "going to get a\p"
	.string "real CLEFAIRY as\n"
	.string "my friend.$"

PokemonFanClubClefairyGuyMakingDoWithADollIFoundText:
	.string "I love CLEFAIRY,\n"
	.string "but I could never\p"
	.string "catch one. So I'm\n"
	.string "making do with a\p"
	.string "POKé DOLL that I\n"
	.string "found.$"

PokemonFanClubClefairyGuyScript_MetCopycat::
	waitbuttonpress
	message PokemonFanClubClefairyGuyTakeThisDollBackToGirlText
	waitmessage
	waitbuttonpress
	waitse
	@ TODO: giveitem LOST_ITEM
	setvar VAR_RESULT, FALSE
	compare VAR_RESULT, FALSE
	goto_if_eq PokemonFanClubClefairyGuyScript_NoRoom
	removeobject 5
	message PokemonFanClubPlayerReceivedDollText
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	setflag FLAG_GOT_LOST_ITEM_FROM_FAN_CLUB
	closemessage
	releaseall
	end

PokemonFanClubClefairyGuyTakeThisDollBackToGirlText:
	.string "Oh, I see now. The\n"
	.string "girl who lost this\p"
	.string "POKé DOLL is sad…\p"
	.string "OK. Could you take\n"
	.string "this POKé DOLL\p"
	.string "back to that poor\n"
	.string "little girl?\p"
	.string "I'll befriend a\n"
	.string "real CLEFAIRY on\p"
	.string "my own one day.\n"
	.string "No worries!$"

PokemonFanClubClefairyGuyScript_NoRoom::
	message PokemonFanClubClefairyGuyPackIsJammedFullText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

PokemonFanClubPlayerReceivedDollText:
	.string "{PLAYER} received\n"
	.string "POKé DOLL.$"

PokemonFanClubClefairyGuyPackIsJammedFullText:
	.string "Your PACK is\n"
	.string "jammed full.$"

PokemonFanClubBayleefScript::
	lock
	message PokemonFanClubBayleefText
	waitmessage
	playmoncry SPECIES_BAYLEEF, 0
	waitbuttonpress
	closemessage
	releaseall
	end

PokemonFanClubBayleefText:
	.string "BAYLEEF: Li liif!$"

PokemonFanClubReceptionistScript_Text_0:
	.string "Our CHAIRMAN is\n"
	.string "very vocal when it\l"
	.string "comes to POKéMON…$"

PokemonFanClubTeacherScript_Text_0:
	.string "Look at my darling\n"
	.string "BAYLEEF!\p"
	.string "The leaf on its\n"
	.string "head is so cute!$"

PokemonFanClubClefairyDollScript_Text_0:
	.string "It's a CLEFAIRY!\n"
	.string "Huh?\p"
	.string "Oh, right. It's a\n"
	.string "CLEFAIRY POKé\l"
	.string "DOLL.$"

PokemonFanClubListenSign_Text_0:
	.string "Let's all listen\n"
	.string "politely to other\l"
	.string "trainers.$"

PokemonFanClubBraggingSign_Text_0:
	.string "If someone brags,\n"
	.string "brag right back!$"
