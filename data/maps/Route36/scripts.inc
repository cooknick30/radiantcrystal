Route36_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route36ArthurCallback_Callback
	.byte 0


Route36FruitTree::
	setvar VAR_0x8004, 13
	goto Crystal_EventScript_FruitTree
	return


Route36TrainerTips2::
	msgbox Route36_Text_Route36TrainerTips2Text, MSGBOX_SIGN
	return


RuinsOfAlphNorthSign::
	msgbox Route36_Text_RuinsOfAlphNorthSignText, MSGBOX_SIGN
	return


Route36Sign::
	msgbox Route36_Text_Route36SignText, MSGBOX_SIGN
	return


Route36TrainerTips1::
	msgbox Route36_Text_Route36TrainerTips1Text, MSGBOX_SIGN
	return


Route36ArthurCallback_Callback::
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 4
	goto_if_eq Route36ArthurCallback_ArthurAppears_Callback
	setflag FLAG_ROUTE_36_ARTHUR_OF_THURSDAY
	end

Route36ArthurCallback_ArthurAppears_Callback::
	clearflag FLAG_ROUTE_36_ARTHUR_OF_THURSDAY
	end

Route36_TrainerPsychicMark::
	trainerbattle_single TRAINER_MARK, Route36_PsychicMarkSeenText, Route36_PsychicMarkBeatenText
	goto Route36_TrainerPsychicMark_Script



Route36_TrainerPsychicMark_Script::
	message Route36_PsychicMarkAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route36_TrainerSchoolboyAlan1::
	trainerbattle_single TRAINER_ALAN, Route36_SchoolboyAlan1SeenText, Route36_SchoolboyAlan1BeatenText
	goto Route36_TrainerSchoolboyAlan1_Script



Route36_TrainerSchoolboyAlan1_Script::
	setvar VAR_0x8008, 7
	call CrystalPhoneRematchNpcScript
	releaseall
	end

Route36_SudowoodoScript::
	lock
	checkitem ITEM_SQUIRTBOTTLE, 1
	compare VAR_RESULT, FALSE
	goto_if_ne Route36_SudowoodoScript_Fight
	waitse
	playse SE_SELECT
	applymovement 3, Route36_SudowoodoShakeMovement
	waitmovement 0
	releaseall
	end

Route36_SudowoodoScript_Fight::
	message Route36_UseSquirtbottleText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq Route36_DidntUseSquirtbottleScript
	closemessage
	goto Route36_WateredWeirdTreeScript

Route36_SudowoodoShakeMovement:
	@ TODO: tree_shake
	step_end


Route36_DidntUseSquirtbottleScript::
	closemessage
	releaseall
	end

Route36_WateredWeirdTreeScript::
	message Route36_UsedSquirtbottleText
	waitmessage
	waitbuttonpress
	closemessage
	waitse
	playse SE_SELECT
	applymovement 3, Route36_SudowoodoShakeMovement
	waitmovement 0
	message Route36_SudowoodoAttackedText
	waitmessage
	waitbuttonpress
	closemessage
	setwildbattle SPECIES_SUDOWOODO, 20, ITEM_NONE
	dowildbattle
	special Crystal_GetBattleResult
	setflag FLAG_FOUGHT_SUDOWOODO
	compare VAR_RESULT, 2
	goto_if_eq Route36_DidntCatchSudowoodo
	removeobject 3
	setvar VAR_OBJ_GFX_ID_D, OBJ_EVENT_GFX_LITTLE_GIRL
	releaseall
	end



Route36_DidntCatchSudowoodo::
	applymovement 3, Route36_WeirdTreeMovement_Flee
	waitmovement 0
	removeobject 3
	setvar VAR_OBJ_GFX_ID_D, OBJ_EVENT_GFX_LITTLE_GIRL
	special Crystal_LoadUsedSpritesGFX
	releaseall
	end

Route36_WeirdTreeMovement_Flee:
	jump_2_up
	jump_2_up
	step_end

Route36LassScript::
	lock
	faceplayer
	goto_if_set FLAG_FOUGHT_SUDOWOODO, Route36LassScript_ClearedSudowoodo
	message Route36LassText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36LassScript_ClearedSudowoodo::
	message Route36LassText_ClearedSudowoodo
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



Route36RockSmashGuyScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_TM08_ROCK_SMASH, Route36RockSmashGuyScript_AlreadyGotRockSmash
	goto_if_set FLAG_FOUGHT_SUDOWOODO, Route36RockSmashGuyScript_ClearedSudowoodo
	message Route36_RockSmashGuyText1
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36RockSmashGuyScript_AlreadyGotRockSmash::
	message Route36_RockSmashGuyText3
	waitmessage
	waitbuttonpress
	goto Route36RockSmashGuyScript_NoRoomForTM

Route36RockSmashGuyScript_ClearedSudowoodo::
	message Route36_RockSmashGuyText2
	waitmessage
	waitbuttonpress
	giveitem ITEM_TM08_ROCK_SMASH, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route36RockSmashGuyScript_NoRoomForTM
	setflag FLAG_GOT_TM08_ROCK_SMASH
	goto Route36RockSmashGuyScript_AlreadyGotRockSmash



Route36RockSmashGuyScript_NoRoomForTM::
	closemessage
	releaseall
	end


Route36_ArthurScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_HARD_STONE_FROM_ARTHUR, Route36_ArthurScript_AlreadyGotStone
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 4
	goto_if_ne Route36_ArthurNotThursdayScript
	goto_if_set FLAG_MET_ARTHUR_OF_THURSDAY, Route36_ArthurScript_MetArthur
	message Route36_MeetArthurText
	waitmessage
	waitbuttonpress
	setflag FLAG_MET_ARTHUR_OF_THURSDAY
	goto Route36_ArthurScript_MetArthur

Route36_ArthurScript_AlreadyGotStone::
	message Route36_ArthurThursdayText
	waitmessage
	waitbuttonpress
	goto Route36_ArthurScript_BagFull

Route36_ArthurNotThursdayScript::
	message Route36_ArthurNotThursdayText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route36_ArthurScript_MetArthur::
	message Route36_ArthurGivesGiftText
	waitmessage
	waitbuttonpress
	giveitem ITEM_HARD_STONE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route36_ArthurScript_BagFull
	setflag FLAG_GOT_HARD_STONE_FROM_ARTHUR
	message Route36_ArthurGaveGiftText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



Route36_ArthurScript_BagFull::
	closemessage
	releaseall
	end




Route36FloriaScript::
	lock
	faceplayer
	goto_if_set FLAG_TALKED_TO_FLORIA_AT_FLOWER_SHOP, Route36FloriaScript_SecondTimeTalking
	setflag FLAG_MET_FLORIA
	message Route36_FloriaText1
	waitmessage
	waitbuttonpress
	closemessage
	clearflag FLAG_FLORIA_AT_FLOWER_SHOP
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 1
	goto_if_eq Route36FloriaScript_Up
	applymovement 8, Route36_FloriaMovement1
	waitmovement 0
	removeobject 8
	releaseall
	end

Route36FloriaScript_SecondTimeTalking::
	message Route36_FloriaText2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route36FloriaScript_Up::
	applymovement 8, Route36_FloriaMovement2
	waitmovement 0
	removeobject 8
	releaseall
	end

Route36_FloriaMovement1:
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end


Route36_FloriaMovement2:
	walk_left
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

Route36_ObjectEvent::
	lock
	faceplayer
	message Route36_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route36SuicuneScript::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	delay 30
	playse SE_WARP_OUT
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	applymovement 9, Route36SuicuneMovement
	waitmovement 0
	removeobject 9
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	delay 20
	setvar VAR_SCENE_ROUTE_36, SCENE_ROUTE36_NOOP
	clearflag FLAG_SAW_SUICUNE_AT_CIANWOOD_CITY
	setvar VAR_SCENE_CIANWOOD_CITY, SCENE_CIANWOODCITY_SUICUNE_AND_EUSINE
	releaseall
	end

Route36SuicuneMovement:
	@ set_sliding: no walking animation in Crystal; Emerald walks normally
	jump_2_down
	jump_2_down
	jump_2_down
	jump_2_right
	jump_2_right
	jump_2_right
	@ remove_sliding: no walking animation in Crystal; Emerald walks normally
	step_end
