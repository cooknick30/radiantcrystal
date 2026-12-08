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
	setvar VAR_0x8004, SPECIES_EEVEE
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


BillsFamilysHouse_BillScript_Refused::
	message BillsFamilysHouse_BillNoEeveeText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


BillsFamilysHouse_BillScript_NoRoom::
	message BillsFamilysHouse_BillPartyFullText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end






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



BillsFamilysHouse_BillsYoungerSisterScript::
	lock
	faceplayer
	goto_if_set FLAG_PHONE_CARD_BILL, BillsFamilysHouse_BillsYoungerSisterScript_GotBillsNumber
	message BillsFamilysHouse_BillsYoungerSisterUsefulNumberText
	waitmessage
	yesnobox 20, 8
	setvar VAR_0x8008, PHONE_CONTACT_BILL
	specialvar VAR_RESULT, Crystal_RegisterCellNum
	compare VAR_RESULT, 1
	goto_if_eq BillsFamilysHouse_BillsYoungerSisterScript_NoRoom
	compare VAR_RESULT, 2
	goto_if_eq BillsFamilysHouse_BillsYoungerSisterScript_Refused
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





BillsFamilysHouse_BillsHouseBookshelf2::
	lockall
	goto Crystal_Std_MagazineBookshelfScript

BillsFamilysHouse_BillsHouseBookshelf1::
	lockall
	goto Crystal_Std_PictureBookshelfScript

BillsFamilysHouse_BillsHouseRadio::
	lockall
	goto Crystal_Std_Radio2Script
