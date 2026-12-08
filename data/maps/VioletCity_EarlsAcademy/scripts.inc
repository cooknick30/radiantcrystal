VioletCity_EarlsAcademy_MapScripts::
	.byte 0


EarlsPokemonAcademyYoungster1Script::
	msgbox EarlsPokemonAcademy_Text_EarlsPokemonAcademyYoungster1Text, MSGBOX_NPC
	return


EarlsPokemonAcademyYoungster2Script::
	msgbox EarlsPokemonAcademy_Text_EarlsPokemonAcademyYoungster2Text, MSGBOX_NPC
	return


EarlsPokemonAcademy_AcademyEarl::
	lock
	applymovement 1, EarlsPokemonAcademy_AcademyEarlSpinMovement
	waitmovement 0
	faceplayer
	message EarlsPokemonAcademy_AcademyEarlIntroText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq EarlsPokemonAcademy_AcademyEarl_Part1
	message EarlsPokemonAcademy_AcademyEarlTeachHowToWinText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq EarlsPokemonAcademy_AcademyEarl_Done
	goto EarlsPokemonAcademy_AcademyEarl_Part1

EarlsPokemonAcademy_AcademyEarlSpinMovement:
	face_down
	face_left
	face_up
	face_right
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


EarlsPokemonAcademy_AcademyEarl_Part1::
	message EarlsPokemonAcademy_AcademyEarlTeachMoreText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq EarlsPokemonAcademy_AcademyEarl_Done
	message EarlsPokemonAcademy_AcademyEarlTeachHowToRaiseWellText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


EarlsPokemonAcademy_AcademyEarl_Done::
	message EarlsPokemonAcademy_AcademyEarlNoMoreToTeachText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end




EarlsPokemonAcademyGameboyKid1Script::
	lock
	faceplayer
	message EarlsPokemonAcademyGameboyKid1Text
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 3, DIR_SOUTH
	releaseall
	end


EarlsPokemonAcademyGameboyKid2Script::
	lock
	faceplayer
	message EarlsPokemonAcademyGameboyKid2Text
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 4, DIR_SOUTH
	releaseall
	end


EarlsPokemonAcademy_AcademyNotebook::
	lock
	message EarlsPokemonAcademy_AcademyNotebookText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq EarlsPokemonAcademy_AcademyNotebook_Done
	message EarlsPokemonAcademy_AcademyNotebookText1
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq EarlsPokemonAcademy_AcademyNotebook_Done
	message EarlsPokemonAcademy_AcademyNotebookText2
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq EarlsPokemonAcademy_AcademyNotebook_Done
	message EarlsPokemonAcademy_AcademyNotebookText3
	waitmessage
	waitbuttonpress
	goto EarlsPokemonAcademy_AcademyNotebook_Done


EarlsPokemonAcademy_AcademyNotebook_Done::
	closemessage
	releaseall
	end




EarlsPokemonAcademy_AcademyBookshelf::
	lockall
	goto Crystal_Std_DifficultBookshelfScript

EarlsPokemonAcademy_AcademyBlackboard::
	lockall
	message EarlsPokemonAcademy_AcademyBlackboardText
	waitmessage
	goto EarlsPokemonAcademy_AcademyBlackboard_Loop


EarlsPokemonAcademy_AcademyBlackboard_Loop::
	@ Crystal's 3 x 2 menu: PSN PAR / SLP BRN / FRZ QUIT, answers 1 to 5 (QUIT and B fall through)
	multichoicegrid 0, 0, MULTI_STATUS_INFO, 2, FALSE
	addvar VAR_RESULT, 1
	compare VAR_RESULT, 1
	goto_if_eq EarlsPokemonAcademy_AcademyBlackboard_Poison
	compare VAR_RESULT, 2
	goto_if_eq EarlsPokemonAcademy_AcademyBlackboard_Paralysis
	compare VAR_RESULT, 3
	goto_if_eq EarlsPokemonAcademy_AcademyBlackboard_Sleep
	compare VAR_RESULT, 4
	goto_if_eq EarlsPokemonAcademy_AcademyBlackboard_Burn
	compare VAR_RESULT, 5
	goto_if_eq EarlsPokemonAcademy_AcademyBlackboard_Freeze
	closemessage
	releaseall
	end

EarlsPokemonAcademy_AcademyBlackboard_Poison::
	message EarlsPokemonAcademy_AcademyPoisonText
	waitmessage
	waitbuttonpress
	goto EarlsPokemonAcademy_AcademyBlackboard_Loop

EarlsPokemonAcademy_AcademyBlackboard_Paralysis::
	message EarlsPokemonAcademy_AcademyParalysisText
	waitmessage
	waitbuttonpress
	goto EarlsPokemonAcademy_AcademyBlackboard_Loop

EarlsPokemonAcademy_AcademyBlackboard_Sleep::
	message EarlsPokemonAcademy_AcademySleepText
	waitmessage
	waitbuttonpress
	goto EarlsPokemonAcademy_AcademyBlackboard_Loop

EarlsPokemonAcademy_AcademyBlackboard_Burn::
	message EarlsPokemonAcademy_AcademyBurnText
	waitmessage
	waitbuttonpress
	goto EarlsPokemonAcademy_AcademyBlackboard_Loop

EarlsPokemonAcademy_AcademyBlackboard_Freeze::
	message EarlsPokemonAcademy_AcademyFreezeText
	waitmessage
	waitbuttonpress
	goto EarlsPokemonAcademy_AcademyBlackboard_Loop
