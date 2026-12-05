VioletCity_EarlsAcademy_MapScripts::
	.byte 0


EarlsPokemonAcademyYoungster1Script::
	msgbox EarlsPokemonAcademyYoungster1Script_Text_0, MSGBOX_NPC
	return


EarlsPokemonAcademyYoungster2Script::
	msgbox EarlsPokemonAcademyYoungster2Script_Text_0, MSGBOX_NPC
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

EarlsPokemonAcademy_AcademyEarlIntroText:
	.string "EARL, I am!\p"
	.string "Wonderful are\n"
	.string "POKéMON, yes!\p"
	.string "Teach you I will\n"
	.string "to be a better\l"
	.string "trainer!\p"
	.string "What you want to\n"
	.string "know? Want to be\l"
	.string "a winner is you?$"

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

EarlsPokemonAcademy_AcademyEarlTeachHowToWinText:
	.string "Good! Teach you,\n"
	.string "I will!\p"
	.string "In battle, POKéMON\n"
	.string "top on list jump\l"
	.string "out first!\p"
	.string "Change order in\n"
	.string "list, make battle\l"
	.string "easy, maybe!\p"
	.string "More from me you\n"
	.string "want to hear?$"

EarlsPokemonAcademy_AcademyEarl_Done::
	message EarlsPokemonAcademy_AcademyEarlNoMoreToTeachText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

EarlsPokemonAcademy_AcademyEarlTeachMoreText:
	.string "So, want to know\n"
	.string "how to raise\l"
	.string "POKéMON well?$"

EarlsPokemonAcademy_AcademyEarlTeachHowToRaiseWellText:
	.string "Fine! Teach you,\n"
	.string "I will!\p"
	.string "If POKéMON come\n"
	.string "out in battle even\p"
	.string "briefly, some EXP.\n"
	.string "Points it gets.\p"
	.string "At top of list put\n"
	.string "weak POKéMON.\p"
	.string "Switch in battle\n"
	.string "quick!\p"
	.string "This way, weak\n"
	.string "POKéMON strong\l"
	.string "become!$"

EarlsPokemonAcademy_AcademyEarlNoMoreToTeachText:
	.string "Oh! Smart student\n"
	.string "you are! Nothing\l"
	.string "more do I teach!\p"
	.string "Good to POKéMON\n"
	.string "you must be!$"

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

EarlsPokemonAcademyGameboyKid1Text:
	.string "I traded my best\n"
	.string "POKéMON to the\l"
	.string "guy beside me.$"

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

EarlsPokemonAcademyGameboyKid2Text:
	.string "Huh? The POKéMON I\n"
	.string "just got is hold-\l"
	.string "ing something!$"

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

EarlsPokemonAcademy_AcademyNotebookText:
	.string "It's this kid's\n"
	.string "notebook…\p"
	.string "Catch POKéMON\n"
	.string "using POKé BALLS.\p"
	.string "Up to six can be\n"
	.string "in your party.\p"
	.string "Keep reading?$"

EarlsPokemonAcademy_AcademyNotebook_Done::
	closemessage
	releaseall
	end

EarlsPokemonAcademy_AcademyNotebookText1:
	.string "Before throwing a\n"
	.string "POKé BALL, weaken\l"
	.string "the target first.\p"
	.string "A poisoned or\n"
	.string "burned POKéMON is\l"
	.string "easier to catch.\p"
	.string "Keep reading?$"

EarlsPokemonAcademy_AcademyNotebookText2:
	.string "Some moves may\n"
	.string "cause confusion.\p"
	.string "Confusion may make\n"
	.string "a POKéMON attack\l"
	.string "itself.\p"
	.string "Leaving battle\n"
	.string "clears up any\l"
	.string "confusion.\p"
	.string "Keep reading?$"

EarlsPokemonAcademy_AcademyNotebookText3:
	.string "People who catch\n"
	.string "and use POKéMON\p"
	.string "in battle are\n"
	.string "POKéMON trainers.\p"
	.string "They are expected\n"
	.string "to visit POKéMON\p"
	.string "GYMS and defeat\n"
	.string "other trainers.\p"
	.string "The next page\n"
	.string "is… Blank!\p"
	.string "Boy: E-he-he…\p"
	.string "I haven't written\n"
	.string "anymore…$"

EarlsPokemonAcademy_AcademyBookshelf::
	lockall
	goto Crystal_Std_DifficultBookshelfScript

EarlsPokemonAcademy_AcademyBlackboard::
	lockall
	message EarlsPokemonAcademy_AcademyBlackboardText
	waitmessage
	goto EarlsPokemonAcademy_AcademyBlackboard_Loop

EarlsPokemonAcademy_AcademyBlackboardText:
	.string "The blackboard\n"
	.string "describes POKéMON\p"
	.string "status changes in\n"
	.string "battle.$"

EarlsPokemonAcademy_AcademyBlackboard_Loop::
	@ TODO: loadmenu .BlackboardMenuHeader
	@ TODO: _2dmenu
	@ TODO: closewindow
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

EarlsPokemonAcademy_AcademyPoisonText:
	.string "If poisoned, a\n"
	.string "POKéMON steadily\l"
	.string "loses HP.\p"
	.string "Poison lingers\n"
	.string "after the battle,\p"
	.string "and HP is lost as\n"
	.string "you walk.\p"
	.string "To cure it, use an\n"
	.string "ANTIDOTE.$"

EarlsPokemonAcademy_AcademyParalysisText:
	.string "Paralysis reduces\n"
	.string "speed and may\l"
	.string "prevent movement.\p"
	.string "It remains after\n"
	.string "battle, so use\l"
	.string "a PARLYZ HEAL.$"

EarlsPokemonAcademy_AcademySleepText:
	.string "If asleep, your\n"
	.string "POKéMON can't make\l"
	.string "a move.\p"
	.string "A sleeping POKéMON\n"
	.string "doesn't wake up\l"
	.string "after battle.\p"
	.string "Wake it up with\n"
	.string "an AWAKENING.$"

EarlsPokemonAcademy_AcademyBurnText:
	.string "A burn steadily\n"
	.string "consumes HP.\p"
	.string "It also reduces\n"
	.string "attack power.\p"
	.string "A burn lingers\n"
	.string "after battle.\p"
	.string "Use a BURN HEAL as\n"
	.string "the cure.$"

EarlsPokemonAcademy_AcademyFreezeText:
	.string "If your POKéMON is\n"
	.string "frozen, it can't\l"
	.string "do a thing.\p"
	.string "It remains frozen\n"
	.string "after battle.\p"
	.string "Thaw it out with\n"
	.string "an ICE HEAL.$"

EarlsPokemonAcademyYoungster1Script_Text_0:
	.string "I'm taking notes\n"
	.string "of the teacher's\l"
	.string "lecture.\p"
	.string "I'd better copy\n"
	.string "the stuff on the\l"
	.string "blackboard too.$"

EarlsPokemonAcademyYoungster2Script_Text_0:
	.string "A POKéMON holding\n"
	.string "a BERRY will heal\l"
	.string "itself in battle.\p"
	.string "Many other items\n"
	.string "can be held by\l"
	.string "POKéMON…\p"
	.string "It sure is tough\n"
	.string "taking notes…$"
