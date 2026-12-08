CopycatsHouse2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CopycatsHouse2FWhichGenderCallback_Callback
	.byte 0


CopycatsHouse2FDoll::
	lock
	msgbox CopycatsHouse2F_Text_CopycatsHouse2FDollText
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
	checkitem ITEM_LOST_ITEM, 1
	compare VAR_RESULT, FALSE
	goto_if_ne CopycatsHouse2F_Copycat_ReturnLostItem
	checkplayergender
	compare VAR_RESULT, FALSE
	goto_if_ne CopycatsHouse2F_Copycat_Default_Female_1
	applymovement 1, CopycatsHouse2F_CopycatSpinAroundMovementData
	waitmovement 0
	faceplayer
	@ variablesprite SPRITE_COPYCAT, SPRITE_CHRIS: this variable sprite keeps its first look for now
	goto CopycatsHouse2F_Copycat_Default_Merge_1

CopycatsHouse2F_Copycat_GotPass::
	checkplayergender
	compare VAR_RESULT, FALSE
	goto_if_ne CopycatsHouse2F_Copycat_GotPass_Female_1
	applymovement 1, CopycatsHouse2F_CopycatSpinAroundMovementData
	waitmovement 0
	faceplayer
	@ variablesprite SPRITE_COPYCAT, SPRITE_CHRIS: this variable sprite keeps its first look for now
	goto CopycatsHouse2F_Copycat_GotPass_Merge_1

CopycatsHouse2F_Copycat_TryGivePassAgain::
	goto CopycatsHouse2F_Copycat_GivePass

CopycatsHouse2F_Copycat_ReturnLostItem::
	message CopycatsHouse2F_CopycatText_GiveDoll
	waitmessage
	waitbuttonpress
	removeitem ITEM_LOST_ITEM, 1
	setflag FLAG_RETURNED_LOST_ITEM_TO_COPYCAT
	clearflag FLAG_COPYCATS_HOUSE_2F_DOLL
	goto CopycatsHouse2F_Copycat_GivePass

CopycatsHouse2F_Copycat_Default_Female_1::
	applymovement 6, CopycatsHouse2F_CopycatSpinAroundMovementData
	waitmovement 0
	faceplayer
	@ variablesprite SPRITE_COPYCAT, SPRITE_KRIS: this variable sprite keeps its first look for now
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
	special Crystal_LoadUsedSpritesGFX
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
	@ variablesprite SPRITE_COPYCAT, SPRITE_KRIS: this variable sprite keeps its first look for now
	goto CopycatsHouse2F_Copycat_GotPass_Merge_1

CopycatsHouse2F_Copycat_GotPass_Merge_1::
	special Crystal_LoadUsedSpritesGFX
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
	giveitem ITEM_PASS, 1
	compare VAR_RESULT, FALSE
	goto_if_eq CopycatsHouse2F_Copycat_Cancel
	setflag FLAG_GOT_PASS_FROM_COPYCAT
	message CopycatsHouse2F_CopycatText_ExplainPass
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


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


CopycatsHouse2F_Copycat_GotPass_Merge_2::
	waitbuttonpress
	closemessage
	checkplayergender
	compare VAR_RESULT, FALSE
	goto_if_ne CopycatsHouse2F_Copycat_GotPass_Female_3
	applymovement 1, CopycatsHouse2F_CopycatSpinAroundMovementData
	waitmovement 0
	goto CopycatsHouse2F_Copycat_GotPass_Merge_3


CopycatsHouse2F_Copycat_Cancel::
	closemessage
	releaseall
	end


CopycatsHouse2F_Copycat_Default_Female_2b::
	message CopycatsHouse2F_CopycatText_Female_2
	waitmessage
	goto CopycatsHouse2F_Copycat_Default_Merge_2b


CopycatsHouse2F_Copycat_Default_Merge_2b::
	waitbuttonpress
	closemessage
	checkplayergender
	compare VAR_RESULT, FALSE
	goto_if_ne CopycatsHouse2F_Copycat_Default_Female_3b
	applymovement 1, CopycatsHouse2F_CopycatSpinAroundMovementData
	waitmovement 0
	goto CopycatsHouse2F_Copycat_Default_Merge_3b


CopycatsHouse2F_Copycat_Default_Female_3a::
	applymovement 6, CopycatsHouse2F_CopycatSpinAroundMovementData
	waitmovement 0
	goto CopycatsHouse2F_Copycat_Default_Merge_3a

CopycatsHouse2F_Copycat_Default_Merge_3a::
	faceplayer
	@ variablesprite SPRITE_COPYCAT, SPRITE_LASS: this variable sprite keeps its first look for now
	special Crystal_LoadUsedSpritesGFX
	message CopycatsHouse2F_CopycatText_QuickMimicking
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


CopycatsHouse2F_Copycat_GotPass_Female_3::
	applymovement 6, CopycatsHouse2F_CopycatSpinAroundMovementData
	waitmovement 0
	goto CopycatsHouse2F_Copycat_GotPass_Merge_3

CopycatsHouse2F_Copycat_GotPass_Merge_3::
	faceplayer
	@ variablesprite SPRITE_COPYCAT, SPRITE_LASS: this variable sprite keeps its first look for now
	special Crystal_LoadUsedSpritesGFX
	message CopycatsHouse2F_CopycatText_ItsAScream
	waitmessage
	waitbuttonpress
	goto CopycatsHouse2F_Copycat_Cancel


CopycatsHouse2F_Copycat_Default_Female_3b::
	applymovement 6, CopycatsHouse2F_CopycatSpinAroundMovementData
	waitmovement 0
	goto CopycatsHouse2F_Copycat_Default_Merge_3b

CopycatsHouse2F_Copycat_Default_Merge_3b::
	faceplayer
	@ variablesprite SPRITE_COPYCAT, SPRITE_LASS: this variable sprite keeps its first look for now
	special Crystal_LoadUsedSpritesGFX
	message CopycatsHouse2F_CopycatText_Worried
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_MET_COPYCAT_FOUND_OUT_ABOUT_LOST_ITEM
	releaseall
	end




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



CopycatsHouse2FBookshelf::
	lockall
	goto Crystal_Std_PictureBookshelfScript
