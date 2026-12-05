CeladonCafe_MapScripts::
	.byte 0


EatathonContestPoster::
	msgbox EatathonContestPoster_Text_0, MSGBOX_SIGN
	return


CeladonCafeChef::
	lock
	faceplayer
	message CeladonCafe_ChefText_Eatathon
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeladonCafe_ChefText_Eatathon:
	.string "Hi!\p"
	.string "We're holding an\n"
	.string "eatathon contest.\p"
	.string "We can't serve you\n"
	.string "right now. Sorry.$"

CeladonCafeFisher1::
	lock
	message CeladonCafe_Fisher1Text_Snarfle
	waitmessage
	waitbuttonpress
	closemessage
	faceplayer
	message CeladonCafe_Fisher1Text_Concentration
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 2, DIR_WEST
	releaseall
	end

CeladonCafe_Fisher1Text_Snarfle:
	.string "…Snarfle, chew…$"

CeladonCafe_Fisher1Text_Concentration:
	.string "Don't talk to me!\p"
	.string "You'll break my\n"
	.string "concentration!$"

CeladonCafeFisher2::
	lock
	message CeladonCafe_Fisher2Text_GulpChew
	waitmessage
	waitbuttonpress
	closemessage
	faceplayer
	message CeladonCafe_Fisher2Text_Quantity
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 3, DIR_EAST
	releaseall
	end

CeladonCafe_Fisher2Text_GulpChew:
	.string "…Gulp… Chew…$"

CeladonCafe_Fisher2Text_Quantity:
	.string "I take quantity\n"
	.string "over quality!\p"
	.string "I'm happy when I'm\n"
	.string "full!$"

CeladonCafeFisher3::
	lock
	message CeladonCafe_Fisher3Text_MunchMunch
	waitmessage
	waitbuttonpress
	closemessage
	faceplayer
	message CeladonCafe_Fisher3Text_GoldenrodIsBest
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 4, DIR_EAST
	releaseall
	end

CeladonCafe_Fisher3Text_MunchMunch:
	.string "Munch, munch…$"

CeladonCafe_Fisher3Text_GoldenrodIsBest:
	.string "The food is good\n"
	.string "here, but GOLDEN-\l"
	.string "ROD has the best\l"
	.string "food anywhere.$"

CeladonCafeTeacher::
	lock
	checkitem ITEM_COIN_CASE, 1
	compare VAR_RESULT, FALSE
	goto_if_ne CeladonCafeTeacher_HasCoinCase
	message CeladonCafe_TeacherText_CrunchCrunch
	waitmessage
	waitbuttonpress
	closemessage
	faceplayer
	message CeladonCafe_TeacherText_NoCoinCase
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 5, DIR_WEST
	releaseall
	end

CeladonCafeTeacher_HasCoinCase::
	message CeladonCafe_TeacherText_KeepEating
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 5, DIR_EAST
	message CeladonCafe_TeacherText_MoreChef
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 5, DIR_WEST
	releaseall
	end

CeladonCafe_TeacherText_CrunchCrunch:
	.string "Crunch… Crunch…$"

CeladonCafe_TeacherText_NoCoinCase:
	.string "Nobody here will\n"
	.string "give you a COIN\p"
	.string "CASE. You should\n"
	.string "look in JOHTO.$"

CeladonCafe_TeacherText_KeepEating:
	.string "Crunch… Crunch…\p"
	.string "I can keep eating!$"

CeladonCafe_TeacherText_MoreChef:
	.string "More, CHEF!$"

CeladonCafeTrashcan::
	lockall
	goto_if_set FLAG_FOUND_LEFTOVERS_IN_CELADON_CAFE, CeladonCafeTrashcan_TrashEmpty
	additem ITEM_LEFTOVERS, 1
	compare VAR_RESULT, FALSE
	goto_if_eq CeladonCafeTrashcan_PackFull
	bufferitemname 0, ITEM_LEFTOVERS
	message CeladonCafe_FoundLeftoversText
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	closemessage
	setflag FLAG_FOUND_LEFTOVERS_IN_CELADON_CAFE
	releaseall
	end

CeladonCafeTrashcan_TrashEmpty::
	goto Crystal_Std_TrashCanScript

CeladonCafeTrashcan_PackFull::
	bufferitemname 0, ITEM_LEFTOVERS
	message CeladonCafe_FoundLeftoversText
	waitmessage
	waitbuttonpress
	message CeladonCafe_NoRoomForLeftoversText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeladonCafe_FoundLeftoversText:
	.string "{PLAYER} found\n"
	.string "{STR_VAR_1}!$"

CeladonCafe_NoRoomForLeftoversText:
	.string "But {PLAYER} can't\n"
	.string "hold another item…$"

EatathonContestPoster_Text_0:
	.string "Eatathon Contest!\n"
	.string "No time limit!\p"
	.string "A battle without\n"
	.string "end! The biggest\p"
	.string "muncher gets it\n"
	.string "all for free!$"
