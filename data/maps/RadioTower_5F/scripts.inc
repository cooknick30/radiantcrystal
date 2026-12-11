RadioTower_5F_MapScripts::
	.byte 0


Ben::
	msgbox RadioTower5F_Text_BenText, MSGBOX_NPC
	return


RadioTower5FUltraBall::
	finditem ITEM_ULTRA_BALL
	return


RadioTower5FDirectorsOfficeSign::
	msgbox RadioTower5F_Text_RadioTower5FDirectorsOfficeSignText, MSGBOX_SIGN
	return


RadioTower5FStudio1Sign::
	msgbox RadioTower5F_Text_RadioTower5FStudio1SignText, MSGBOX_SIGN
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



RadioTower5F_ObjectEvent::
	lock
	faceplayer
	message RadioTower5F_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


RadioTower5F_TrainerExecutivef1::
	trainerbattle_single TRAINER_EXECUTIVE_F_1, RadioTower5F_Executivef1SeenText, RadioTower5F_Executivef1BeatenText
	goto RadioTower5F_TrainerExecutivef1_Script



RadioTower5F_TrainerExecutivef1_Script::
	message RadioTower5F_Executivef1AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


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


RadioTower5F_FakeDirectorMovement:
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	step_end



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
	fadescreen FADE_TO_BLACK
	removeobject 2
	removeobject 3
	delay 30
	fadescreen FADE_FROM_BLACK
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
	setobjectxyperm 1, 12, 1
	addobject 1
	applymovement 1, RadioTower5FDirectorWalksIn
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	message RadioTower5FDirectorThankYouText
	waitmessage
	waitbuttonpress
	giveitem ITEM_CLEAR_BELL, 1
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



RadioTower5FRocketBossScript_UselessJump::
	applymovement 1, RadioTower5FDirectorWalksOut
	waitmovement 0
	playse SE_EXIT
	removeobject 1
	@ He has no hide flag, so the game brings him back as soon as his square
	@ is near the screen: that has to be his office, not the stairs he left by.
	setobjectxyperm 1, 3, 7
	@ Ben is back from here on. Put him in the studio now, while the player
	@ stands still, or he appears on the player's first step, under his feet
	@ if that step is onto Ben's square.
	addobject 4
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
