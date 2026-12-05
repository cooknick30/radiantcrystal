GoldenrodCity_BillsFamilysHouse_MapScripts::
	.byte 0


BillsFamilysHouse_BillScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_EEVEE, BillsFamilysHouse_BillScript_GotEevee
	message BillsFamilysHouse_BillTakeThisEeveeText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq BillsFamilysHouse_BillScript_Refused
	message BillsFamilysHouse_BillImCountingOnYouText
	waitmessage
	waitbuttonpress
	waitse
	getpartysize
	compare VAR_RESULT, 6
	goto_if_eq BillsFamilysHouse_BillScript_NoRoom
	message BillsFamilysHouse_ReceivedEeveeText
	waitmessage
	playfanfare MUS_CAUGHT
	waitfanfare
	givemon SPECIES_EEVEE, 20, ITEM_NONE
	call Crystal_EventScript_GivePokeResult
	setflag FLAG_GOT_EEVEE
	message BillsFamilysHouse_BillEeveeMayEvolveText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BillsFamilysHouse_BillScript_GotEevee::
	message BillsFamilysHouse_BillPopWontWorkText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BillsFamilysHouse_BillTakeThisEeveeText:
	.string "BILL: Hi, {PLAYER}!\n"
	.string "Do us a favor and\l"
	.string "take this EEVEE.\p"
	.string "It came over when\n"
	.string "I was adjusting\l"
	.string "the TIME CAPSULE.\p"
	.string "Someone has to\n"
	.string "take care of it,\p"
	.string "but I don't like\n"
	.string "being outside.\p"
	.string "Can I count on you\n"
	.string "to play with it,\l"
	.string "{PLAYER}?$"

BillsFamilysHouse_BillScript_Refused::
	message BillsFamilysHouse_BillNoEeveeText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BillsFamilysHouse_BillImCountingOnYouText:
	.string "BILL: I knew you'd\n"
	.string "come through!\p"
	.string "Way to go! You're\n"
	.string "the real deal!\p"
	.string "OK, I'm counting\n"
	.string "on you.\p"
	.string "Take good care of\n"
	.string "it!$"

BillsFamilysHouse_BillScript_NoRoom::
	message BillsFamilysHouse_BillPartyFullText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BillsFamilysHouse_ReceivedEeveeText:
	.string "{PLAYER} received\n"
	.string "EEVEE!$"

BillsFamilysHouse_BillEeveeMayEvolveText:
	.string "BILL: PROF.ELM\n"
	.string "claims EEVEE may\p"
	.string "evolve in new and\n"
	.string "unknown ways.$"

BillsFamilysHouse_BillPopWontWorkText:
	.string "BILL: My pop, he\n"
	.string "won't work. All he\p"
	.string "does is goof off\n"
	.string "all day long.\p"
	.string "He's getting to be\n"
	.string "a real headache…$"

BillsFamilysHouse_BillNoEeveeText:
	.string "Oh… Now what to\n"
	.string "do?$"

BillsFamilysHouse_BillPartyFullText:
	.string "Whoa, wait. You\n"
	.string "can't carry any\l"
	.string "more POKéMON.$"

BillsFamilysHouse_BillsMomScript::
	lock
	faceplayer
	goto_if_unset FLAG_MET_BILL, BillsFamilysHouse_BillsMomScript_HaventMetBill
	message BillsFamilysHouse_BillsMomText_BeforeEcruteak
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BillsFamilysHouse_BillsMomScript_HaventMetBill::
	message BillsFamilysHouse_BillsMomText_AfterEcruteak
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BillsFamilysHouse_BillsMomText_BeforeEcruteak:
	.string "Oh, you collect\n"
	.string "POKéMON? My son\l"
	.string "BILL is an expert.\p"
	.string "He just got called\n"
	.string "to the POKéMON\p"
	.string "CENTER in ECRUTEAK\n"
	.string "CITY.\p"
	.string "My husband went\n"
	.string "off to the GAME\p"
	.string "CORNER without\n"
	.string "being called…$"

BillsFamilysHouse_BillsMomText_AfterEcruteak:
	.string "My husband was\n"
	.string "once known as a\p"
	.string "POKéMANIAC.\n"
	.string "BILL must have\p"
	.string "taken after his\n"
	.string "father.$"

BillsFamilysHouse_BillsYoungerSisterScript::
	lock
	faceplayer
	goto_if_set FLAG_PHONE_CARD_BILL, BillsFamilysHouse_BillsYoungerSisterScript_GotBillsNumber
	message BillsFamilysHouse_BillsYoungerSisterUsefulNumberText
	waitmessage
	@ TODO: askforphonenumber PHONE_BILL
	goto_if_set FLAG_PHONE_CARD_BILL, BillsFamilysHouse_BillsYoungerSisterScript_NoRoom
	goto_if_unset FLAG_PHONE_CARD_BILL, BillsFamilysHouse_BillsYoungerSisterScript_Refused
	waitse
	setflag FLAG_PHONE_CARD_BILL
	message BillsFamilysHouse_RecordedBillsNumberText
	waitmessage
	playfanfare MUS_REGISTER_PHONE
	waitfanfare
	waitbuttonpress
	goto BillsFamilysHouse_BillsYoungerSisterScript_GotBillsNumber

BillsFamilysHouse_BillsYoungerSisterScript_GotBillsNumber::
	message BillsFamilysHouse_BillsYoungerSisterStorageSystemText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BillsFamilysHouse_BillsYoungerSisterUsefulNumberText:
	.string "Are you a trainer?\p"
	.string "I've got a useful\n"
	.string "phone number for\l"
	.string "you.$"

BillsFamilysHouse_BillsYoungerSisterScript_NoRoom::
	message BillsFamilysHouse_BillsYoungerSisterPhoneFullText
	waitmessage
	waitbuttonpress
	goto BillsFamilysHouse_BillsYoungerSisterScript_Refused

BillsFamilysHouse_BillsYoungerSisterScript_Refused::
	message BillsFamilysHouse_BillsYoungerSisterRefusedNumberText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BillsFamilysHouse_RecordedBillsNumberText:
	.string "{PLAYER} recorded\n"
	.string "BILL's number.$"

BillsFamilysHouse_BillsYoungerSisterStorageSystemText:
	.string "My big brother\n"
	.string "BILL made the PC\p"
	.string "POKéMON storage\n"
	.string "system.$"

BillsFamilysHouse_BillsYoungerSisterPhoneFullText:
	.string "You can't record\n"
	.string "any more numbers.$"

BillsFamilysHouse_BillsYoungerSisterRefusedNumberText:
	.string "My brother made\n"
	.string "the PC POKéMON\l"
	.string "storage system.\p"
	.string "I was going to\n"
	.string "give you BILL's\l"
	.string "number…$"

BillsFamilysHouse_BillsHouseBookshelf2::
	lockall
	goto Crystal_Std_MagazineBookshelfScript

BillsFamilysHouse_BillsHouseBookshelf1::
	lockall
	goto Crystal_Std_PictureBookshelfScript

BillsFamilysHouse_BillsHouseRadio::
	lockall
	goto Crystal_Std_Radio2Script
