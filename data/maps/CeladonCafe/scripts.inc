CeladonCafe_MapScripts::
	.byte 0


EatathonContestPoster::
	msgbox CeladonCafe_Text_EatathonContestPosterText, MSGBOX_SIGN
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
	setvar VAR_0x8000, ITEM_LEFTOVERS
	call Crystal_EventScript_ItemNotify
	closemessage
	setflag FLAG_FOUND_LEFTOVERS_IN_CELADON_CAFE
	releaseall
	end

CeladonCafeTrashcan_TrashEmpty::
	message CeladonCafe_PlateEmptyText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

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

@ FireRed's restaurant has no trash can: the LEFTOVERS lie on the plate on the counter
CeladonCafe_PlateEmptyText:
	.string "Only an empty plate is left.$"
