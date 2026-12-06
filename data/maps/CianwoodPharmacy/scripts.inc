CianwoodPharmacy_MapScripts::
	.byte 0


CianwoodPharmacy_CianwoodPharmacist::
	lock
	faceplayer
	goto_if_set FLAG_GOT_SECRETPOTION_FROM_PHARMACY, CianwoodPharmacy_CianwoodPharmacist_Mart
	goto_if_unset FLAG_JASMINE_EXPLAINED_AMPHYS_SICKNESS, CianwoodPharmacy_CianwoodPharmacist_Mart
	message CianwoodPharmacy_PharmacistGiveSecretpotionText
	waitmessage
	waitbuttonpress
	additem ITEM_SECRETPOTION, 1
	message CianwoodPharmacy_ReceivedSecretpotionText
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	setvar VAR_0x8000, ITEM_SECRETPOTION
	call Crystal_EventScript_ItemNotify
	setflag FLAG_GOT_SECRETPOTION_FROM_PHARMACY
	message CianwoodPharmacy_PharmacistDescribeSecretpotionText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

	.align 2
CianwoodPharmacy_MartCianwood:
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_NONE

CianwoodPharmacy_CianwoodPharmacist_Mart::
	message gText_HowMayIHelpYou
	waitmessage
	pokemart CianwoodPharmacy_MartCianwood
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end




CianwoodPharmacyBookshelf::
	lockall
	goto Crystal_Std_DifficultBookshelfScript
