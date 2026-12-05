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
	@ TODO: giveitem SECRETPOTION
	setvar VAR_RESULT, FALSE
	message CianwoodPharmacy_ReceivedSecretpotionText
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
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

CianwoodPharmacy_PharmacistGiveSecretpotionText:
	.string "Your POKéMON ap-\n"
	.string "pear to be fine.\p"
	.string "Is something wor- \n"
	.string "rying you?\p"
	.string "…\p"
	.string "The LIGHTHOUSE\n"
	.string "POKéMON is in\l"
	.string "trouble?\p"
	.string "I got it!\p"
	.string "This ought to do\n"
	.string "the trick.$"

CianwoodPharmacy_ReceivedSecretpotionText:
	.string "{PLAYER} received\n"
	.string "SECRETPOTION.$"

CianwoodPharmacy_PharmacistDescribeSecretpotionText:
	.string "My SECRETPOTION is\n"
	.string "a tad too strong.\p"
	.string "I only offer it in\n"
	.string "an emergency.$"

CianwoodPharmacyBookshelf::
	lockall
	goto Crystal_Std_DifficultBookshelfScript
