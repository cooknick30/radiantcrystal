CopycatsHouse2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CopycatsHouse2FWhichGenderCallback_Callback
	.byte 0


CopycatsHouse2FDoll::
	lock
	msgbox CopycatsHouse2FDoll_Text_0
	release
	return


CopycatsHouse2FWhichGenderCallback_Callback::
	checkplayergender
	compare VAR_RESULT, FALSE
	goto_if_ne CopycatsHouse2FWhichGenderCallback_Female_Callback
	setflag FLAG_COPYCAT_2
	clearflag FLAG_COPYCAT_1
	goto CopycatsHouse2FWhichGenderCallback_Done_Callback

CopycatsHouse2FWhichGenderCallback_Female_Callback::
	setflag FLAG_COPYCAT_1
	clearflag FLAG_COPYCAT_2
	goto CopycatsHouse2FWhichGenderCallback_Done_Callback

CopycatsHouse2FWhichGenderCallback_Done_Callback::
	end

CopycatsHouse2F_Copycat::
	lock
	faceplayer
	goto_if_set FLAG_GOT_PASS_FROM_COPYCAT, CopycatsHouse2F_Copycat_GotPass
	goto_if_set FLAG_RETURNED_LOST_ITEM_TO_COPYCAT, CopycatsHouse2F_Copycat_TryGivePassAgain
	@ TODO: checkitem LOST_ITEM
	setvar VAR_RESULT, FALSE
	compare VAR_RESULT, FALSE
	goto_if_ne CopycatsHouse2F_Copycat_ReturnLostItem
	checkplayergender
	compare VAR_RESULT, FALSE
	goto_if_ne CopycatsHouse2F_Copycat_Default_Female_1
	applymovement 1, CopycatsHouse2F_CopycatSpinAroundMovementData
	waitmovement 0
	faceplayer
	@ variablesprite SPRITE_COPYCAT, SPRITE_CHRIS: variable sprites keep their first look for now
	goto CopycatsHouse2F_Copycat_Default_Merge_1

CopycatsHouse2F_Copycat_GotPass::
	checkplayergender
	compare VAR_RESULT, FALSE
	goto_if_ne CopycatsHouse2F_Copycat_GotPass_Female_1
	applymovement 1, CopycatsHouse2F_CopycatSpinAroundMovementData
	waitmovement 0
	faceplayer
	@ variablesprite SPRITE_COPYCAT, SPRITE_CHRIS: variable sprites keep their first look for now
	goto CopycatsHouse2F_Copycat_GotPass_Merge_1

CopycatsHouse2F_Copycat_TryGivePassAgain::
	goto CopycatsHouse2F_Copycat_GivePass

CopycatsHouse2F_Copycat_ReturnLostItem::
	message CopycatsHouse2F_CopycatText_GiveDoll
	waitmessage
	waitbuttonpress
	@ TODO: takeitem LOST_ITEM
	setvar VAR_RESULT, FALSE
	setflag FLAG_RETURNED_LOST_ITEM_TO_COPYCAT
	clearflag FLAG_COPYCATS_HOUSE_2F_DOLL
	goto CopycatsHouse2F_Copycat_GivePass

CopycatsHouse2F_Copycat_Default_Female_1::
	applymovement 6, CopycatsHouse2F_CopycatSpinAroundMovementData
	waitmovement 0
	faceplayer
	@ variablesprite SPRITE_COPYCAT, SPRITE_KRIS: variable sprites keep their first look for now
	goto CopycatsHouse2F_Copycat_Default_Merge_1

CopycatsHouse2F_CopycatSpinAroundMovementData:
	face_down
	face_left
	face_up
	face_right
	face_down
	face_left
	face_up
	face_right
	face_down
	step_end

CopycatsHouse2F_Copycat_Default_Merge_1::
	goto_if_set FLAG_RETURNED_MACHINE_PART, CopycatsHouse2F_Copycat_TalkAboutLostItem
	checkplayergender
	compare VAR_RESULT, FALSE
	goto_if_ne CopycatsHouse2F_Copycat_Default_Female_2a
	message CopycatsHouse2F_CopycatText_Male_1
	waitmessage
	goto CopycatsHouse2F_Copycat_Default_Merge_2a

CopycatsHouse2F_Copycat_GotPass_Female_1::
	applymovement 6, CopycatsHouse2F_CopycatSpinAroundMovementData
	waitmovement 0
	faceplayer
	@ variablesprite SPRITE_COPYCAT, SPRITE_KRIS: variable sprites keep their first look for now
	goto CopycatsHouse2F_Copycat_GotPass_Merge_1

CopycatsHouse2F_Copycat_GotPass_Merge_1::
	checkplayergender
	compare VAR_RESULT, FALSE
	goto_if_ne CopycatsHouse2F_Copycat_GotPass_Female_2
	message CopycatsHouse2F_CopycatText_Male_3
	waitmessage
	goto CopycatsHouse2F_Copycat_GotPass_Merge_2

CopycatsHouse2F_Copycat_GivePass::
	message CopycatsHouse2F_CopycatText_GivePass
	waitmessage
	waitbuttonpress
	@ TODO: verbosegiveitem PASS
	setvar VAR_RESULT, FALSE
	compare VAR_RESULT, FALSE
	goto_if_eq CopycatsHouse2F_Copycat_Cancel
	setflag FLAG_GOT_PASS_FROM_COPYCAT
	message CopycatsHouse2F_CopycatText_ExplainPass
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CopycatsHouse2F_CopycatText_GiveDoll:
	.string "COPYCAT: Yay!\n"
	.string "That's my CLEFAIRY\l"
	.string "POKé DOLL!\p"
	.string "See the tear where\n"
	.string "the right leg is\p"
	.string "sewn on? That's\n"
	.string "proof!$"

CopycatsHouse2F_Copycat_TalkAboutLostItem::
	checkplayergender
	compare VAR_RESULT, FALSE
	goto_if_ne CopycatsHouse2F_Copycat_Default_Female_2b
	message CopycatsHouse2F_CopycatText_Male_2
	waitmessage
	goto CopycatsHouse2F_Copycat_Default_Merge_2b

CopycatsHouse2F_Copycat_Default_Female_2a::
	message CopycatsHouse2F_CopycatText_Female_1
	waitmessage
	goto CopycatsHouse2F_Copycat_Default_Merge_2a

CopycatsHouse2F_CopycatText_Male_1:
	.string "{PLAYER}: Hi! Do\n"
	.string "you like POKéMON?\p"
	.string "{PLAYER}: Uh, no, I\n"
	.string "just asked you.\p"
	.string "{PLAYER}: Huh?\n"
	.string "You're strange!$"

CopycatsHouse2F_Copycat_Default_Merge_2a::
	waitbuttonpress
	closemessage
	checkplayergender
	compare VAR_RESULT, FALSE
	goto_if_ne CopycatsHouse2F_Copycat_Default_Female_3a
	applymovement 1, CopycatsHouse2F_CopycatSpinAroundMovementData
	waitmovement 0
	goto CopycatsHouse2F_Copycat_Default_Merge_3a

CopycatsHouse2F_Copycat_GotPass_Female_2::
	message CopycatsHouse2F_CopycatText_Female_3
	waitmessage
	goto CopycatsHouse2F_Copycat_GotPass_Merge_2

CopycatsHouse2F_CopycatText_Male_3:
	.string "{PLAYER}: Hi!\n"
	.string "Thanks a lot for\l"
	.string "the rail PASS!\p"
	.string "{PLAYER}: Pardon?\p"
	.string "{PLAYER}: Is it\n"
	.string "that fun to mimic\l"
	.string "my every move?$"

CopycatsHouse2F_Copycat_GotPass_Merge_2::
	waitbuttonpress
	closemessage
	checkplayergender
	compare VAR_RESULT, FALSE
	goto_if_ne CopycatsHouse2F_Copycat_GotPass_Female_3
	applymovement 1, CopycatsHouse2F_CopycatSpinAroundMovementData
	waitmovement 0
	goto CopycatsHouse2F_Copycat_GotPass_Merge_3

CopycatsHouse2F_CopycatText_GivePass:
	.string "OK. Here's the\n"
	.string "MAGNET TRAIN PASS\l"
	.string "like I promised!$"

CopycatsHouse2F_Copycat_Cancel::
	closemessage
	releaseall
	end

CopycatsHouse2F_CopycatText_ExplainPass:
	.string "COPYCAT: That's\n"
	.string "the PASS for the\l"
	.string "MAGNET TRAIN.\p"
	.string "The rail company\n"
	.string "man gave me that\p"
	.string "when they tore\n"
	.string "down our old house\l"
	.string "for the STATION.$"

CopycatsHouse2F_Copycat_Default_Female_2b::
	message CopycatsHouse2F_CopycatText_Female_2
	waitmessage
	goto CopycatsHouse2F_Copycat_Default_Merge_2b

CopycatsHouse2F_CopycatText_Male_2:
	.string "{PLAYER}: Hi!\n"
	.string "I heard that you\p"
	.string "lost your favorite\n"
	.string "POKé DOLL.\p"
	.string "{PLAYER}: If I find\n"
	.string "it, you'll give me\l"
	.string "a rail PASS?\p"
	.string "{PLAYER}: I'll go\n"
	.string "find it for you.\p"
	.string "You think you lost\n"
	.string "it when you went\l"
	.string "to VERMILION CITY?$"

CopycatsHouse2F_Copycat_Default_Merge_2b::
	waitbuttonpress
	closemessage
	checkplayergender
	compare VAR_RESULT, FALSE
	goto_if_ne CopycatsHouse2F_Copycat_Default_Female_3b
	applymovement 1, CopycatsHouse2F_CopycatSpinAroundMovementData
	waitmovement 0
	goto CopycatsHouse2F_Copycat_Default_Merge_3b

CopycatsHouse2F_CopycatText_Female_1:
	.string "{PLAYER}: Hi. You\n"
	.string "must like POKéMON.\p"
	.string "{PLAYER}: No, not\n"
	.string "me. I asked you.\p"
	.string "{PLAYER}: Pardon?\n"
	.string "You're weird!$"

CopycatsHouse2F_Copycat_Default_Female_3a::
	applymovement 6, CopycatsHouse2F_CopycatSpinAroundMovementData
	waitmovement 0
	goto CopycatsHouse2F_Copycat_Default_Merge_3a

CopycatsHouse2F_Copycat_Default_Merge_3a::
	faceplayer
	@ variablesprite SPRITE_COPYCAT, SPRITE_LASS: variable sprites keep their first look for now
	message CopycatsHouse2F_CopycatText_QuickMimicking
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CopycatsHouse2F_CopycatText_Female_3:
	.string "{PLAYER}: Thank you\n"
	.string "for the rail PASS!\p"
	.string "{PLAYER}: …Pardon?\p"
	.string "{PLAYER}: Is it\n"
	.string "really that fun to\p"
	.string "copy what I say\n"
	.string "and do?$"

CopycatsHouse2F_Copycat_GotPass_Female_3::
	applymovement 6, CopycatsHouse2F_CopycatSpinAroundMovementData
	waitmovement 0
	goto CopycatsHouse2F_Copycat_GotPass_Merge_3

CopycatsHouse2F_Copycat_GotPass_Merge_3::
	faceplayer
	@ variablesprite SPRITE_COPYCAT, SPRITE_LASS: variable sprites keep their first look for now
	message CopycatsHouse2F_CopycatText_ItsAScream
	waitmessage
	waitbuttonpress
	goto CopycatsHouse2F_Copycat_Cancel

CopycatsHouse2F_CopycatText_Female_2:
	.string "{PLAYER}: Hi. Did\n"
	.string "you really lose\l"
	.string "your POKé DOLL?\p"
	.string "{PLAYER}: You'll\n"
	.string "really give me a\p"
	.string "rail PASS if I\n"
	.string "find it for you?\p"
	.string "{PLAYER}: Sure,\n"
	.string "I'll look for it!\p"
	.string "You think you lost\n"
	.string "it when you were\l"
	.string "in VERMILION?$"

CopycatsHouse2F_Copycat_Default_Female_3b::
	applymovement 6, CopycatsHouse2F_CopycatSpinAroundMovementData
	waitmovement 0
	goto CopycatsHouse2F_Copycat_Default_Merge_3b

CopycatsHouse2F_Copycat_Default_Merge_3b::
	faceplayer
	@ variablesprite SPRITE_COPYCAT, SPRITE_LASS: variable sprites keep their first look for now
	message CopycatsHouse2F_CopycatText_Worried
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_MET_COPYCAT_FOUND_OUT_ABOUT_LOST_ITEM
	releaseall
	end

CopycatsHouse2F_CopycatText_QuickMimicking:
	.string "COPYCAT: Hmm?\n"
	.string "Quit mimicking?\p"
	.string "But that's my\n"
	.string "favorite hobby!$"

CopycatsHouse2F_CopycatText_ItsAScream:
	.string "COPYCAT: You bet!\n"
	.string "It's a scream!$"

CopycatsHouse2F_CopycatText_Worried:
	.string "COPYCAT: Pardon?\p"
	.string "I shouldn't decide\n"
	.string "what you should\l"
	.string "do?\p"
	.string "But I'm really\n"
	.string "worried… What if\l"
	.string "someone finds it?$"

CopycatsHouse2F_CopycatsDodrio::
	lock
	message CopycatsHouse2F_CopycatsDodrioText1
	waitmessage
	playmoncry SPECIES_DODRIO, 0
	waitbuttonpress
	message CopycatsHouse2F_CopycatsDodrioText2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CopycatsHouse2F_CopycatsDodrioText1:
	.string "DODRIO: Gii giii!$"

CopycatsHouse2F_CopycatsDodrioText2:
	.string "MIRROR, MIRROR ON\n"
	.string "THE WALL, WHO'S\p"
	.string "THE FAIREST ONE OF\n"
	.string "ALL?$"

CopycatsHouse2FBookshelf::
	lockall
	goto Crystal_Std_PictureBookshelfScript

CopycatsHouse2FDoll_Text_0:
	.string "This is a rare\n"
	.string "POKéMON! Huh?\p"
	.string "It's only a doll…$"
