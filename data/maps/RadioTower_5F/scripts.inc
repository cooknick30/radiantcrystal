RadioTower_5F_MapScripts::
	.byte 0


Ben::
	msgbox Ben_Text_0, MSGBOX_NPC
	return


RadioTower5FUltraBall::
	finditem ITEM_ULTRA_BALL
	return


RadioTower5FDirectorsOfficeSign::
	msgbox RadioTower5FDirectorsOfficeSign_Text_0, MSGBOX_SIGN
	return


RadioTower5FStudio1Sign::
	msgbox RadioTower5FStudio1Sign_Text_0, MSGBOX_SIGN
	return


RadioTower5F_Director::
	lock
	faceplayer
	goto_if_set FLAG_CLEARED_RADIO_TOWER, RadioTower5F_Director_TrueDirector
	message RadioTower5F_FakeDirectorTextAfter
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower5F_Director_TrueDirector::
	message RadioTower5FDirectorText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower5F_FakeDirectorTextAfter:
	.string "We stashed the\n"
	.string "real DIRECTOR in\p"
	.string "the UNDERGROUND\n"
	.string "WAREHOUSE.\p"
	.string "It's at the far\n"
	.string "end of the UNDER-\l"
	.string "GROUND.\p"
	.string "But I doubt you'll\n"
	.string "get that far.$"

RadioTower5FDirectorText:
	.string "DIRECTOR: Hello,\n"
	.string "{PLAYER}!\p"
	.string "You know, I love\n"
	.string "POKéMON.\p"
	.string "I built this RADIO\n"
	.string "TOWER so I could\p"
	.string "express my love\n"
	.string "of POKéMON.\p"
	.string "It would be nice\n"
	.string "if people enjoyed\l"
	.string "our programs.$"

RadioTower5F_ObjectEvent::
	lock
	faceplayer
	message RadioTower5F_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower5F_ObjectEventText:
	.string "Object event$"

RadioTower5F_TrainerExecutivef1::
	trainerbattle_single TRAINER_EXECUTIVE_F_1, RadioTower5F_Executivef1SeenText, RadioTower5F_Executivef1BeatenText
	goto RadioTower5F_TrainerExecutivef1_Script

RadioTower5F_Executivef1SeenText:
	.string "Remember me from\n"
	.string "the HIDEOUT in\l"
	.string "MAHOGANY TOWN?\p"
	.string "I lost then, but I\n"
	.string "won't this time.$"

RadioTower5F_Executivef1BeatenText:
	.string "This can't be\n"
	.string "happening!\p"
	.string "I fought hard, but\n"
	.string "I still lost…$"

RadioTower5F_TrainerExecutivef1_Script::
	message RadioTower5F_Executivef1AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RadioTower5F_Executivef1AfterBattleText:
	.string "{PLAYER}, isn't it?\p"
	.string "A brat like you\n"
	.string "won't appreciate\p"
	.string "the magnificence\n"
	.string "of TEAM ROCKET.\p"
	.string "That's too bad.\n"
	.string "I really admire\l"
	.string "your power.$"

RadioTower5F_FakeDirectorScript::
	lockall
	turnobject 1, DIR_NORTH
	applymovement 1, Crystal_Movement_EmoteShock
	waitmovement 0
	message RadioTower5F_FakeDirectorTextBefore1
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 1, RadioTower5F_FakeDirectorMovement
	waitmovement 0
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	message RadioTower5F_FakeDirectorTextBefore2
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_LAST_TALKED, 1
	trainerbattle_no_intro TRAINER_EXECUTIVE_M_3, RadioTower5F_FakeDirectorWinText
	message RadioTower5F_FakeDirectorTextAfter
	waitmessage
	waitbuttonpress
	giveitem ITEM_BASEMENT_KEY, 1
	closemessage
	setvar VAR_SCENE_RADIO_TOWER_5F, SCENE_RADIOTOWER5F_ROCKET_BOSS
	setflag FLAG_BEAT_ROCKET_EXECUTIVEM_3
	releaseall
	end

RadioTower5F_FakeDirectorTextBefore1:
	.string "Y-you! You came to\n"
	.string "rescue me?$"

RadioTower5F_FakeDirectorMovement:
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	step_end

RadioTower5F_FakeDirectorTextBefore2:
	.string "Is that what you\n"
	.string "were expecting?\p"
	.string "Wrong!\n"
	.string "I'm an imposter!\p"
	.string "I pretended to be\n"
	.string "the real thing to\p"
	.string "prepare for our\n"
	.string "takeover.\p"
	.string "Do you want to\n"
	.string "know where we hid\l"
	.string "the real DIRECTOR?\p"
	.string "Sure, I'll tell\n"
	.string "you. But only if\l"
	.string "you can beat me!$"

RadioTower5F_FakeDirectorWinText:
	.string "OK, OK. I'll tell\n"
	.string "you where he is.$"

RadioTower5FRocketBossScript::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, RadioTower5FPlayerTwoStepsLeftMovement
	waitmovement 0
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	turnobject 2, DIR_EAST
	message RadioTower5FRocketBossBeforeText
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_LAST_TALKED, 2
	trainerbattle_no_intro TRAINER_EXECUTIVE_M_1, RadioTower5FRocketBossWinText
	message RadioTower5FRocketBossAfterText
	waitmessage
	waitbuttonpress
	closemessage
	@ TODO: special FadeOutToBlack
	removeobject 2
	removeobject 3
	delay 30
	@ TODO: special FadeInFromBlack
	setflag FLAG_BEAT_ROCKET_EXECUTIVEM_1
	setflag FLAG_CLEARED_RADIO_TOWER
	clearflag FLAG_ENGINE_ROCKETS_IN_RADIO_TOWER
	setflag FLAG_GOLDENROD_CITY_ROCKET_SCOUT
	setflag FLAG_GOLDENROD_CITY_ROCKET_TAKEOVER
	setflag FLAG_RADIO_TOWER_ROCKET_TAKEOVER
	clearflag FLAG_MAHOGANY_MART_OWNERS
	clearflag FLAG_ENGINE_ROCKETS_IN_MAHOGANY
	clearflag FLAG_GOLDENROD_CITY_CIVILIANS
	clearflag FLAG_RADIO_TOWER_CIVILIANS_AFTER
	setflag FLAG_BLACKTHORN_CITY_SUPER_NERD_BLOCKS_GYM
	clearflag FLAG_BLACKTHORN_CITY_SUPER_NERD_DOES_NOT_BLOCK_GYM
	fadedefaultbgm
	removeobject 1
	setobjectxyperm 1, 12, 0
	addobject 1
	applymovement 1, RadioTower5FDirectorWalksIn
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	message RadioTower5FDirectorThankYouText
	waitmessage
	waitbuttonpress
	@ TODO: verbosegiveitem CLEAR_BELL
	setvar VAR_RESULT, FALSE
	message RadioTower5FDirectorDescribeClearBellText
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_SCENE_RADIO_TOWER_5F, SCENE_RADIOTOWER5F_NOOP
	setvar VAR_SCENE_ECRUTEAK_TIN_TOWER_ENTRANCE, SCENE_ECRUTEAKTINTOWERENTRANCE_SAGE_BLOCKS
	setflag FLAG_GOT_CLEAR_BELL
	setflag FLAG_TEAM_ROCKET_DISBANDED
	goto RadioTower5FRocketBossScript_UselessJump

RadioTower5FPlayerTwoStepsLeftMovement:
	walk_left
	walk_left
	step_end

RadioTower5FRocketBossBeforeText:
	.string "Oh? You managed to\n"
	.string "get this far?\p"
	.string "You must be quite\n"
	.string "the trainer.\p"
	.string "We intend to take\n"
	.string "over this RADIO\p"
	.string "STATION and an-\n"
	.string "nounce our come-\l"
	.string "back.\p"
	.string "That should bring\n"
	.string "our boss GIOVANNI\p"
	.string "back from his solo\n"
	.string "training.\p"
	.string "We are going to\n"
	.string "regain our former\l"
	.string "glory.\p"
	.string "I won't allow you\n"
	.string "to interfere with\l"
	.string "our plans.$"

RadioTower5FRocketBossWinText:
	.string "No! Forgive me,\n"
	.string "GIOVANNI!$"

RadioTower5FRocketBossAfterText:
	.string "How could this be?\p"
	.string "Our dreams have\n"
	.string "come to naught.\p"
	.string "I wasn't up to the\n"
	.string "task after all.\p"
	.string "Like GIOVANNI did\n"
	.string "before me, I will\p"
	.string "disband TEAM\n"
	.string "ROCKET here today.\p"
	.string "Farewell.$"

RadioTower5FDirectorWalksIn:
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_left
	step_end

RadioTower5FDirectorThankYouText:
	.string "DIRECTOR: {PLAYER},\n"
	.string "thank you!\p"
	.string "Your courageous\n"
	.string "actions have saved\p"
	.string "POKéMON nation-\n"
	.string "wide.\p"
	.string "I know it's not\n"
	.string "much, but please\l"
	.string "take this.$"

RadioTower5FDirectorDescribeClearBellText:
	.string "There used to be a\n"
	.string "tower right here\l"
	.string "in GOLDENROD CITY.\p"
	.string "But it was old and\n"
	.string "creaky.\p"
	.string "So we replaced it\n"
	.string "with our RADIO\l"
	.string "TOWER.\p"
	.string "We dug up that\n"
	.string "bell during\l"
	.string "construction.\p"
	.string "I heard that all\n"
	.string "sorts of POKéMON\p"
	.string "lived in GOLDENROD\n"
	.string "in the past.\p"
	.string "Perhaps…\p"
	.string "That bell has some\n"
	.string "connection to the\p"
	.string "TIN TOWER in\n"
	.string "ECRUTEAK CITY…\p"
	.string "Ah!\p"
	.string "That reminds me…\p"
	.string "I overheard TEAM\n"
	.string "ROCKET whispering.\p"
	.string "Apparently, some-\n"
	.string "thing is going on\l"
	.string "at the TIN TOWER.\p"
	.string "I have no idea\n"
	.string "what is happening,\p"
	.string "but you might look\n"
	.string "into it.\p"
	.string "OK, I better go to\n"
	.string "my OFFICE.$"

RadioTower5FRocketBossScript_UselessJump::
	applymovement 1, RadioTower5FDirectorWalksOut
	waitmovement 0
	playse SE_EXIT
	removeobject 1
	releaseall
	end

RadioTower5FDirectorWalksOut:
	walk_right
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	step_end

RadioTower5FBookshelf::
	lockall
	goto Crystal_Std_MagazineBookshelfScript

Ben_Text_0:
	.string "BEN: Do you listen\n"
	.string "to our music?$"

RadioTower5FDirectorsOfficeSign_Text_0:
	.string "5F DIRECTOR'S\n"
	.string "   OFFICE$"

RadioTower5FStudio1Sign_Text_0:
	.string "5F STUDIO 1$"
