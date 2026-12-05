IlexForest_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, IlexForestFarfetchdCallback_Callback
	.byte 0


IlexForestRevive::
	finditem ITEM_REVIVE
	return


IlexForestLassScript::
	msgbox IlexForestLassScript_Text_0, MSGBOX_NPC
	return


IlexForestXAttack::
	finditem ITEM_X_ATTACK
	return


IlexForestAntidote::
	finditem ITEM_ANTIDOTE
	return


IlexForestEther::
	finditem ITEM_ETHER
	return


IlexForestSignpost::
	msgbox IlexForestSignpost_Text_0, MSGBOX_SIGN
	return


IlexForestFarfetchdCallback_Callback::
	goto_if_set FLAG_GOT_HM01_CUT, IlexForestFarfetchdCallback_Static_Callback
	copyvar VAR_RESULT, VAR_CRYSTAL_FARFETCHD_POSITION
	compare VAR_RESULT, 1
	goto_if_eq IlexForestFarfetchdCallback_PositionOne_Callback
	compare VAR_RESULT, 2
	goto_if_eq IlexForestFarfetchdCallback_PositionTwo_Callback
	compare VAR_RESULT, 3
	goto_if_eq IlexForestFarfetchdCallback_PositionThree_Callback
	compare VAR_RESULT, 4
	goto_if_eq IlexForestFarfetchdCallback_PositionFour_Callback
	compare VAR_RESULT, 5
	goto_if_eq IlexForestFarfetchdCallback_PositionFive_Callback
	compare VAR_RESULT, 6
	goto_if_eq IlexForestFarfetchdCallback_PositionSix_Callback
	compare VAR_RESULT, 7
	goto_if_eq IlexForestFarfetchdCallback_PositionSeven_Callback
	compare VAR_RESULT, 8
	goto_if_eq IlexForestFarfetchdCallback_PositionEight_Callback
	compare VAR_RESULT, 9
	goto_if_eq IlexForestFarfetchdCallback_PositionNine_Callback
	compare VAR_RESULT, 10
	goto_if_eq IlexForestFarfetchdCallback_PositionTen_Callback
	goto IlexForestFarfetchdCallback_Static_Callback

IlexForestFarfetchdCallback_Static_Callback::
	end

IlexForestFarfetchdCallback_PositionOne_Callback::
	setobjectxyperm 1, 14, 31
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	end

IlexForestFarfetchdCallback_PositionTwo_Callback::
	setobjectxyperm 1, 15, 25
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	end

IlexForestFarfetchdCallback_PositionThree_Callback::
	setobjectxyperm 1, 20, 24
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	end

IlexForestFarfetchdCallback_PositionFour_Callback::
	setobjectxyperm 1, 29, 22
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	end

IlexForestFarfetchdCallback_PositionFive_Callback::
	setobjectxyperm 1, 28, 31
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	end

IlexForestFarfetchdCallback_PositionSix_Callback::
	setobjectxyperm 1, 24, 35
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	end

IlexForestFarfetchdCallback_PositionSeven_Callback::
	setobjectxyperm 1, 22, 31
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	end

IlexForestFarfetchdCallback_PositionEight_Callback::
	setobjectxyperm 1, 15, 29
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	end

IlexForestFarfetchdCallback_PositionNine_Callback::
	setobjectxyperm 1, 10, 35
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	end

IlexForestFarfetchdCallback_PositionTen_Callback::
	setobjectxyperm 1, 6, 28
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	end

IlexForestFarfetchdScript::
	lock
	copyvar VAR_RESULT, VAR_CRYSTAL_FARFETCHD_POSITION
	compare VAR_RESULT, 1
	goto_if_eq IlexForestFarfetchdScript_Position1
	compare VAR_RESULT, 2
	goto_if_eq IlexForestFarfetchdScript_Position2
	compare VAR_RESULT, 3
	goto_if_eq IlexForestFarfetchdScript_Position3
	compare VAR_RESULT, 4
	goto_if_eq IlexForestFarfetchdScript_Position4
	compare VAR_RESULT, 5
	goto_if_eq IlexForestFarfetchdScript_Position5
	compare VAR_RESULT, 6
	goto_if_eq IlexForestFarfetchdScript_Position6
	compare VAR_RESULT, 7
	goto_if_eq IlexForestFarfetchdScript_Position7
	compare VAR_RESULT, 8
	goto_if_eq IlexForestFarfetchdScript_Position8
	compare VAR_RESULT, 9
	goto_if_eq IlexForestFarfetchdScript_Position9
	compare VAR_RESULT, 10
	goto_if_eq IlexForestFarfetchdScript_Position10
	goto IlexForestFarfetchdScript_Position1

IlexForestFarfetchdScript_Position1::
	faceplayer
	message IlexForest_Text_ItsTheMissingPokemon
	waitmessage
	waitbuttonpress
	message IlexForest_Text_Kwaaaa
	waitmessage
	playmoncry SPECIES_FARFETCHD, 0
	waitbuttonpress
	closemessage
	applymovement 1, IlexForest_MovementData_Farfetchd_Pos1_Pos2
	waitmovement 0
	setobjectxyperm 1, 15, 25
	removeobject 1
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	addobject 1
	setvar VAR_CRYSTAL_FARFETCHD_POSITION, 2
	releaseall
	end

IlexForestFarfetchdScript_Position2::
	call IlexForestFarfetchdScript_CryAndCheckFacing_Call
	compare VAR_RESULT, 0
	goto_if_eq IlexForestFarfetchdScript_Position2_Down
	applymovement 1, IlexForest_MovementData_Farfetchd_Pos2_Pos3
	waitmovement 0
	setobjectxyperm 1, 20, 24
	removeobject 1
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	addobject 1
	setvar VAR_CRYSTAL_FARFETCHD_POSITION, 3
	releaseall
	end

IlexForestFarfetchdScript_Position3::
	call IlexForestFarfetchdScript_CryAndCheckFacing_Call
	compare VAR_RESULT, 2
	goto_if_eq IlexForestFarfetchdScript_Position3_Left
	applymovement 1, IlexForest_MovementData_Farfetchd_Pos3_Pos4
	waitmovement 0
	setobjectxyperm 1, 29, 22
	removeobject 1
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	addobject 1
	setvar VAR_CRYSTAL_FARFETCHD_POSITION, 4
	releaseall
	end

IlexForestFarfetchdScript_Position4::
	call IlexForestFarfetchdScript_CryAndCheckFacing_Call
	compare VAR_RESULT, 1
	goto_if_eq IlexForestFarfetchdScript_Position4_Up
	applymovement 1, IlexForest_MovementData_Farfetchd_Pos4_Pos5
	waitmovement 0
	setobjectxyperm 1, 28, 31
	removeobject 1
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	addobject 1
	setvar VAR_CRYSTAL_FARFETCHD_POSITION, 5
	releaseall
	end

IlexForestFarfetchdScript_Position5::
	call IlexForestFarfetchdScript_CryAndCheckFacing_Call
	compare VAR_RESULT, 1
	goto_if_eq IlexForestFarfetchdScript_Position5_Up
	compare VAR_RESULT, 2
	goto_if_eq IlexForestFarfetchdScript_Position5_Left
	compare VAR_RESULT, 3
	goto_if_eq IlexForestFarfetchdScript_Position5_Right
	applymovement 1, IlexForest_MovementData_Farfetchd_Pos5_Pos6
	waitmovement 0
	setobjectxyperm 1, 24, 35
	removeobject 1
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	addobject 1
	setvar VAR_CRYSTAL_FARFETCHD_POSITION, 6
	releaseall
	end

IlexForestFarfetchdScript_Position6::
	call IlexForestFarfetchdScript_CryAndCheckFacing_Call
	compare VAR_RESULT, 3
	goto_if_eq IlexForestFarfetchdScript_Position6_Right
	applymovement 1, IlexForest_MovementData_Farfetched_Pos6_Pos7
	waitmovement 0
	setobjectxyperm 1, 22, 31
	removeobject 1
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	addobject 1
	setvar VAR_CRYSTAL_FARFETCHD_POSITION, 7
	releaseall
	end

IlexForestFarfetchdScript_Position7::
	call IlexForestFarfetchdScript_CryAndCheckFacing_Call
	compare VAR_RESULT, 0
	goto_if_eq IlexForestFarfetchdScript_Position7_Down
	compare VAR_RESULT, 2
	goto_if_eq IlexForestFarfetchdScript_Position7_Left
	applymovement 1, IlexForest_MovementData_Farfetched_Pos7_Pos8
	waitmovement 0
	setobjectxyperm 1, 15, 29
	removeobject 1
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	addobject 1
	setvar VAR_CRYSTAL_FARFETCHD_POSITION, 8
	releaseall
	end

IlexForestFarfetchdScript_Position8::
	call IlexForestFarfetchdScript_CryAndCheckFacing_Call
	compare VAR_RESULT, 1
	goto_if_eq IlexForestFarfetchdScript_Position8_Up
	compare VAR_RESULT, 2
	goto_if_eq IlexForestFarfetchdScript_Position8_Left
	compare VAR_RESULT, 3
	goto_if_eq IlexForestFarfetchdScript_Position8_Right
	applymovement 1, IlexForest_MovementData_Farfetched_Pos8_Pos9
	waitmovement 0
	setobjectxyperm 1, 10, 35
	removeobject 1
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	addobject 1
	setvar VAR_CRYSTAL_FARFETCHD_POSITION, 9
	releaseall
	end

IlexForestFarfetchdScript_Position9::
	call IlexForestFarfetchdScript_CryAndCheckFacing_Call
	compare VAR_RESULT, 0
	goto_if_eq IlexForestFarfetchdScript_Position9_Down
	compare VAR_RESULT, 3
	goto_if_eq IlexForestFarfetchdScript_Position9_Right
	applymovement 1, IlexForest_MovementData_Farfetched_Pos9_Pos10
	waitmovement 0
	setobjectxyperm 1, 6, 28
	removeobject 1
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	addobject 1
	setvar VAR_CRYSTAL_FARFETCHD_POSITION, 10
	clearflag FLAG_ILEX_FOREST_CHARCOAL_MASTER
	addobject 3
	setflag FLAG_CHARCOAL_KILN_BOSS
	setflag FLAG_HERDED_FARFETCHD
	releaseall
	end

IlexForestFarfetchdScript_Position10::
	faceplayer
	message IlexForest_Text_Kwaaaa
	waitmessage
	playmoncry SPECIES_FARFETCHD, 0
	waitbuttonpress
	closemessage
	releaseall
	end

IlexForest_Text_ItsTheMissingPokemon:
	.string "It's the missing\n"
	.string "POKéMON!$"

IlexForest_Text_Kwaaaa:
	.string "FARFETCH'D: Kwaa!$"

IlexForest_MovementData_Farfetchd_Pos1_Pos2:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

IlexForestFarfetchdScript_CryAndCheckFacing_Call::
	faceplayer
	message IlexForest_Text_Kwaaaa
	waitmessage
	playmoncry SPECIES_FARFETCHD, 0
	waitbuttonpress
	closemessage
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	return

IlexForestFarfetchdScript_Position2_Down::
	applymovement 1, IlexForest_MovementData_Farfetchd_Pos2_Pos8
	waitmovement 0
	setobjectxyperm 1, 15, 29
	removeobject 1
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	addobject 1
	setvar VAR_CRYSTAL_FARFETCHD_POSITION, 8
	releaseall
	end

IlexForest_MovementData_Farfetchd_Pos2_Pos3:
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	step_end

IlexForestFarfetchdScript_Position3_Left::
	applymovement 1, IlexForest_MovementData_Farfetchd_Pos3_Pos2
	waitmovement 0
	setobjectxyperm 1, 15, 25
	removeobject 1
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	addobject 1
	setvar VAR_CRYSTAL_FARFETCHD_POSITION, 2
	releaseall
	end

IlexForest_MovementData_Farfetchd_Pos3_Pos4:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

IlexForestFarfetchdScript_Position4_Up::
	applymovement 1, IlexForest_MovementData_Farfetchd_Pos4_Pos3
	waitmovement 0
	setobjectxyperm 1, 20, 24
	removeobject 1
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	addobject 1
	setvar VAR_CRYSTAL_FARFETCHD_POSITION, 3
	releaseall
	end

IlexForest_MovementData_Farfetchd_Pos4_Pos5:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

IlexForestFarfetchdScript_Position5_Up::
	applymovement 1, IlexForest_MovementData_Farfetched_Pos5_Pos4_Up
	waitmovement 0
	setobjectxyperm 1, 29, 22
	removeobject 1
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	addobject 1
	setvar VAR_CRYSTAL_FARFETCHD_POSITION, 4
	releaseall
	end

IlexForestFarfetchdScript_Position5_Left::
	applymovement 1, IlexForest_MovementData_Farfetchd_Pos5_Pos7
	waitmovement 0
	setobjectxyperm 1, 22, 31
	removeobject 1
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	addobject 1
	setvar VAR_CRYSTAL_FARFETCHD_POSITION, 7
	releaseall
	end

IlexForestFarfetchdScript_Position5_Right::
	applymovement 1, IlexForest_MovementData_Farfetched_Pos5_Pos4_Right
	waitmovement 0
	setobjectxyperm 1, 29, 22
	removeobject 1
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	addobject 1
	setvar VAR_CRYSTAL_FARFETCHD_POSITION, 4
	releaseall
	end

IlexForest_MovementData_Farfetchd_Pos5_Pos6:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

IlexForestFarfetchdScript_Position6_Right::
	applymovement 1, IlexForest_MovementData_Farfetched_Pos6_Pos5
	waitmovement 0
	setobjectxyperm 1, 28, 31
	removeobject 1
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	addobject 1
	setvar VAR_CRYSTAL_FARFETCHD_POSITION, 5
	releaseall
	end

IlexForest_MovementData_Farfetched_Pos6_Pos7:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_up
	walk_fast_up
	step_end

IlexForestFarfetchdScript_Position7_Down::
	applymovement 1, IlexForest_MovementData_Farfetched_Pos7_Pos5
	waitmovement 0
	setobjectxyperm 1, 28, 31
	removeobject 1
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	addobject 1
	setvar VAR_CRYSTAL_FARFETCHD_POSITION, 5
	releaseall
	end

IlexForestFarfetchdScript_Position7_Left::
	applymovement 1, IlexForest_MovementData_Farfetched_Pos7_Pos6
	waitmovement 0
	setobjectxyperm 1, 24, 35
	removeobject 1
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	addobject 1
	setvar VAR_CRYSTAL_FARFETCHD_POSITION, 6
	releaseall
	end

IlexForest_MovementData_Farfetched_Pos7_Pos8:
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

IlexForestFarfetchdScript_Position8_Up::
	goto IlexForestFarfetchdScript_Position8_Left

IlexForestFarfetchdScript_Position8_Left::
	applymovement 1, IlexForest_MovementData_Farfetched_Pos8_Pos2
	waitmovement 0
	setobjectxyperm 1, 15, 25
	removeobject 1
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	addobject 1
	setvar VAR_CRYSTAL_FARFETCHD_POSITION, 2
	releaseall
	end

IlexForestFarfetchdScript_Position8_Right::
	applymovement 1, IlexForest_MovementData_Farfetched_Pos8_Pos7
	waitmovement 0
	setobjectxyperm 1, 22, 31
	removeobject 1
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	addobject 1
	setvar VAR_CRYSTAL_FARFETCHD_POSITION, 7
	releaseall
	end

IlexForest_MovementData_Farfetched_Pos8_Pos9:
	walk_fast_down
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

IlexForestFarfetchdScript_Position9_Down::
	applymovement 1, IlexForest_MovementData_Farfetched_Pos9_Pos8_Down
	waitmovement 0
	setobjectxyperm 1, 15, 29
	removeobject 1
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	addobject 1
	setvar VAR_CRYSTAL_FARFETCHD_POSITION, 8
	releaseall
	end

IlexForestFarfetchdScript_Position9_Right::
	applymovement 1, IlexForest_MovementData_Farfetched_Pos9_Pos8_Right
	waitmovement 0
	setobjectxyperm 1, 15, 29
	removeobject 1
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	addobject 1
	setvar VAR_CRYSTAL_FARFETCHD_POSITION, 8
	releaseall
	end

IlexForest_MovementData_Farfetched_Pos9_Pos10:
	walk_fast_left
	walk_fast_left
	lock_facing_direction
	jump_2_right
	delay_8
	delay_8
	unlock_facing_direction
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

IlexForest_MovementData_Farfetchd_Pos2_Pos8:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

IlexForest_MovementData_Farfetchd_Pos3_Pos2:
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

IlexForest_MovementData_Farfetchd_Pos4_Pos3:
	walk_fast_left
	jump_2_left
	walk_fast_left
	walk_fast_left
	step_end

IlexForest_MovementData_Farfetched_Pos5_Pos4_Up:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_up
	step_end

IlexForest_MovementData_Farfetchd_Pos5_Pos7:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

IlexForest_MovementData_Farfetched_Pos5_Pos4_Right:
	walk_fast_right
	face_up
	delay_1
	face_down
	delay_1
	face_up
	delay_1
	walk_fast_down
	walk_fast_down
	lock_facing_direction
	jump_2_up
	delay_8
	delay_8
	unlock_facing_direction
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

IlexForest_MovementData_Farfetched_Pos6_Pos5:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

IlexForest_MovementData_Farfetched_Pos7_Pos5:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

IlexForest_MovementData_Farfetched_Pos7_Pos6:
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

IlexForest_MovementData_Farfetched_Pos8_Pos2:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

IlexForest_MovementData_Farfetched_Pos8_Pos7:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

IlexForest_MovementData_Farfetched_Pos9_Pos8_Down:
	walk_fast_left
	walk_fast_left
	lock_facing_direction
	jump_2_right
	delay_8
	delay_8
	unlock_facing_direction
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

IlexForest_MovementData_Farfetched_Pos9_Pos8_Right:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

IlexForestCharcoalApprenticeScript::
	lock
	faceplayer
	goto_if_set FLAG_HERDED_FARFETCHD, IlexForestCharcoalApprenticeScript_DoneFarfetchd
	message IlexForestApprenticeIntroText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

IlexForestCharcoalApprenticeScript_DoneFarfetchd::
	message IlexForestApprenticeAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

IlexForestApprenticeIntroText:
	.string "Oh, man… My boss\n"
	.string "is going to be\l"
	.string "steaming…\p"
	.string "The FARFETCH'D\n"
	.string "that CUTS trees\p"
	.string "for charcoal took\n"
	.string "off on me.\p"
	.string "I can't go looking\n"
	.string "for it here in the\l"
	.string "ILEX FOREST.\p"
	.string "It's too big, dark\n"
	.string "and scary for me…$"

IlexForestApprenticeAfterText:
	.string "Wow! Thanks a\n"
	.string "whole bunch!\p"
	.string "My boss's POKéMON\n"
	.string "won't obey me be-\l"
	.string "cause I don't have\l"
	.string "a BADGE.$"

IlexForestCharcoalMasterScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_HM01_CUT, IlexForestCharcoalMasterScript_AlreadyGotCut
	message IlexForest_Text_CharcoalMasterIntro
	waitmessage
	waitbuttonpress
	giveitem ITEM_HM01_CUT, 1
	setflag FLAG_GOT_HM01_CUT
	message IlexForest_Text_CharcoalMasterOutro
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_ILEX_FOREST_FARFETCHD
	setflag FLAG_ILEX_FOREST_APPRENTICE
	setflag FLAG_ILEX_FOREST_CHARCOAL_MASTER
	clearflag FLAG_CHARCOAL_KILN_FARFETCH_D
	clearflag FLAG_CHARCOAL_KILN_APPRENTICE
	clearflag FLAG_CHARCOAL_KILN_BOSS
	releaseall
	end

IlexForestCharcoalMasterScript_AlreadyGotCut::
	message IlexForest_Text_CharcoalMasterTalkAfter
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

IlexForest_Text_CharcoalMasterIntro:
	.string "Ah! My FARFETCH'D!\p"
	.string "You found it for\n"
	.string "us, kid?\p"
	.string "Without it, we\n"
	.string "wouldn't be able\p"
	.string "to CUT trees for\n"
	.string "charcoal.\p"
	.string "Thanks, kid!\p"
	.string "Now, how can I\n"
	.string "thank you…\p"
	.string "I know! Here, take\n"
	.string "this.$"

IlexForest_Text_CharcoalMasterOutro:
	.string "That's the CUT HM.\n"
	.string "Teach that to a\p"
	.string "POKéMON to clear\n"
	.string "small trees.\p"
	.string "Of course, you\n"
	.string "have to have the\p"
	.string "GYM BADGE from\n"
	.string "AZALEA to use it.$"

IlexForest_Text_CharcoalMasterTalkAfter:
	.string "Do you want to\n"
	.string "apprentice as a\p"
	.string "charcoal maker\n"
	.string "with me?\p"
	.string "You'll be first-\n"
	.string "rate in ten years!$"

IlexForestHeadbuttGuyScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_TM02_HEADBUTT, IlexForestHeadbuttGuyScript_AlreadyGotHeadbutt
	message IlexForest_Text_HeadbuttIntro
	waitmessage
	waitbuttonpress
	giveitem ITEM_TM02_HEADBUTT, 1
	compare VAR_RESULT, FALSE
	goto_if_eq IlexForestHeadbuttGuyScript_BagFull
	setflag FLAG_GOT_TM02_HEADBUTT
	goto IlexForestHeadbuttGuyScript_AlreadyGotHeadbutt

IlexForestHeadbuttGuyScript_AlreadyGotHeadbutt::
	message IlexForest_Text_HeadbuttOutro
	waitmessage
	waitbuttonpress
	goto IlexForestHeadbuttGuyScript_BagFull

IlexForest_Text_HeadbuttIntro:
	.string "What am I doing?\p"
	.string "I'm shaking trees\n"
	.string "using HEADBUTT.\p"
	.string "It's fun. Here,\n"
	.string "you try it too!$"

IlexForestHeadbuttGuyScript_BagFull::
	closemessage
	releaseall
	end

IlexForest_Text_HeadbuttOutro:
	.string "Rattle trees with\n"
	.string "HEADBUTT. Some-\l"
	.string "times, sleeping\l"
	.string "POKéMON fall out.$"

IlexForest_ObjectEvent::
	lock
	faceplayer
	message IlexForest_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

IlexForest_ObjectEventText:
	.string "Object event$"

IlexForest_TrainerBugCatcherWayne::
	trainerbattle_single TRAINER_WAYNE, IlexForest_BugCatcherWayneSeenText, IlexForest_BugCatcherWayneBeatenText
	goto IlexForest_TrainerBugCatcherWayne_Script

IlexForest_BugCatcherWayneSeenText:
	.string "Don't sneak up on\n"
	.string "me like that!\p"
	.string "You frightened a\n"
	.string "POKéMON away!$"

IlexForest_BugCatcherWayneBeatenText:
	.string "I hadn't seen that\n"
	.string "POKéMON before…$"

IlexForest_TrainerBugCatcherWayne_Script::
	message IlexForest_BugCatcherWayneAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

IlexForest_BugCatcherWayneAfterBattleText:
	.string "A POKéMON I've\n"
	.string "never seen before\p"
	.string "fell out of the\n"
	.string "tree when I used\l"
	.string "HEADBUTT.\p"
	.string "I ought to use\n"
	.string "HEADBUTT in other\l"
	.string "places too.$"

IlexForestShrineScript::
	lockall
	goto_if_set FLAG_FOREST_IS_RESTLESS, IlexForestShrineScript_ForestIsRestless
	goto IlexForestShrineScript_DontDoCelebiEvent

IlexForestShrineScript_ForestIsRestless::
	@ TODO: checkitem GS_BALL
	setvar VAR_RESULT, FALSE
	compare VAR_RESULT, FALSE
	goto_if_ne IlexForestShrineScript_AskCelebiEvent
	goto IlexForestShrineScript_DontDoCelebiEvent

IlexForestShrineScript_DontDoCelebiEvent::
	message IlexForest_Text_IlexForestShrine
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

IlexForestShrineScript_AskCelebiEvent::
	message IlexForest_Text_ShrineCelebiEvent
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_ne IlexForestShrineScript_CelebiEvent
	closemessage
	releaseall
	end

IlexForest_Text_IlexForestShrine:
	.string "ILEX FOREST\n"
	.string "SHRINE…\p"
	.string "It's in honor of\n"
	.string "the forest's\l"
	.string "protector…$"

IlexForest_Text_ShrineCelebiEvent:
	.string "ILEX FOREST\n"
	.string "SHRINE…\p"
	.string "It's in honor of\n"
	.string "the forest's\l"
	.string "protector…\p"
	.string "Oh? What is this?\p"
	.string "It's a hole.\n"
	.string "It looks like the\p"
	.string "GS BALL would fit\n"
	.string "inside it.\p"
	.string "Want to put the GS\n"
	.string "BALL here?$"

IlexForestShrineScript_CelebiEvent::
	@ TODO: takeitem GS_BALL
	setvar VAR_RESULT, FALSE
	clearflag FLAG_FOREST_IS_RESTLESS
	setflag FLAG_AZALEA_TOWN_KURT
	removeobject 7
	clearflag FLAG_ROUTE_34_ILEX_FOREST_GATE_LASS
	message IlexForest_Text_InsertGSBall
	waitmessage
	waitbuttonpress
	closemessage
	delay 40
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	fadeoutbgm 0
	applymovement OBJ_EVENT_ID_PLAYER, IlexForestPlayerStepsDownMovement
	waitmovement 0
	delay 60
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	delay 40
	clearflag FLAG_ENGINE_FOREST_IS_RESTLESS
	@ TODO: special CelebiShrineEvent
	setwildbattle SPECIES_CELEBI, 30, ITEM_NONE
	dowildbattle
	delay 40
	@ TODO: special CheckCaughtCelebi
	compare VAR_RESULT, FALSE
	goto_if_eq IlexForestShrineScript_DidntCatchCelebi
	clearflag FLAG_ILEX_FOREST_KURT
	addobject 6
	applymovement 6, IlexForestKurtStepsUpMovement
	waitmovement 0
	message IlexForest_Text_KurtCaughtCelebi
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 6, IlexForestKurtStepsDownMovement
	waitmovement 0
	removeobject 6
	goto IlexForestShrineScript_DidntCatchCelebi

IlexForest_Text_InsertGSBall:
	.string "{PLAYER} put in the\n"
	.string "GS BALL.$"

IlexForestPlayerStepsDownMovement:
	lock_facing_direction
	walk_slow_down
	unlock_facing_direction
	step_end

IlexForestShrineScript_DidntCatchCelebi::
	releaseall
	end

IlexForestKurtStepsUpMovement:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

IlexForest_Text_KurtCaughtCelebi:
	.string "Whew, wasn't that\n"
	.string "something!\p"
	.string "{PLAYER}, that was\n"
	.string "fantastic. Thanks!\p"
	.string "The legends about\n"
	.string "that SHRINE were\l"
	.string "real after all.\p"
	.string "I feel inspired by\n"
	.string "what I just saw.\p"
	.string "It motivates me to\n"
	.string "make better BALLS!\p"
	.string "I'm going!$"

IlexForestKurtStepsDownMovement:
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

IlexForestLassScript_Text_0:
	.string "Did something\n"
	.string "happen to the\l"
	.string "forest's guardian?$"

IlexForestSignpost_Text_0:
	.string "ILEX FOREST is\n"
	.string "so overgrown with\p"
	.string "trees that you\n"
	.string "can't see the sky.\p"
	.string "Please watch out\n"
	.string "for items that may\l"
	.string "have been dropped.$"
