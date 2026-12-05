TeamRocketBaseB2F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, TeamRocketBaseB2FTransmitterDoorCallback_Callback
	.byte 0


TeamRocketBaseB2FTMThief::
	finditem ITEM_TM46_THIEF
	return


TeamRocketBaseB2FTransmitterDoorCallback_Callback::
	goto_if_set FLAG_OPENED_DOOR_TO_ROCKET_HIDEOUT_TRANSMITTER, TeamRocketBaseB2FTransmitterDoorCallback_OpenDoor_Callback
	end

TeamRocketBaseB2FTransmitterDoorCallback_OpenDoor_Callback::
	setmetatile 14, 12, 642, FALSE
	setmetatile 15, 12, 642, FALSE
	setmetatile 14, 13, 642, FALSE
	setmetatile 15, 13, 642, FALSE
	end

TeamRocketBaseB2F_ObjectEvent::
	lock
	faceplayer
	message TeamRocketBaseB2F_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

TeamRocketBaseB2F_ObjectEventText:
	.string "Object event$"

TeamRocketBaseB2F_RocketElectrode1::
	lock
	playmoncry SPECIES_ELECTRODE, 0
	setwildbattle SPECIES_ELECTRODE, 23, ITEM_NONE
	dowildbattle
	compare VAR_RESULT, FALSE
	goto_if_ne TeamRocketBaseB2FReloadMap
	removeobject 5
	removeobject 8
	goto_if_unset FLAG_TEAM_ROCKET_BASE_B2F_ELECTRODE_1, TeamRocketBaseB2FReloadMap
	goto_if_unset FLAG_TEAM_ROCKET_BASE_B2F_ELECTRODE_2, TeamRocketBaseB2FReloadMap
	goto_if_unset FLAG_TEAM_ROCKET_BASE_B2F_ELECTRODE_3, TeamRocketBaseB2FReloadMap
	fadedefaultbgm
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB2F_RocketBasePlayerLeavesElectrodesMovement1
	waitmovement 0
	goto TeamRocketBaseB2F_RocketBaseElectrodeScript

TeamRocketBaseB2FReloadMap::
	releaseall
	end

TeamRocketBaseB2F_RocketBasePlayerLeavesElectrodesMovement1:
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

TeamRocketBaseB2F_RocketBaseElectrodeScript::
	setobjectxyperm 3, 18, 6
	clearflag FLAG_TEAM_ROCKET_BASE_B2F_LANCE
	addobject 3
	applymovement 3, TeamRocketBaseB2F_RocketBaseLanceLeavesElectrodesMovement
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	message TeamRocketBaseB2F_RocketBaseLanceElectrodeDoneText
	waitmessage
	waitbuttonpress
	@ TODO: verbosegiveitem HM_WHIRLPOOL
	setvar VAR_RESULT, FALSE
	setflag FLAG_GOT_HM06_WHIRLPOOL
	message TeamRocketBaseB2F_RocketBaseLanceWhirlpoolText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 3, DIR_SOUTH
	message TeamRocketBaseB2F_RocketBaseLanceMonMasterText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	applymovement 3, TeamRocketBaseB2F_RocketBaseLanceLeavesBaseMovement
	waitmovement 0
	removeobject 3
	setflag FLAG_CLEARED_ROCKET_HIDEOUT
	clearflag FLAG_ENGINE_ROCKET_SIGNAL_ON_CH20
	setflag FLAG_ROUTE_43_GATE_ROCKETS
	setflag FLAG_MAHOGANY_TOWN_POKEFAN_M_BLOCKS_GYM
	setvar VAR_SCENE_TEAM_ROCKET_BASE_B2F, SCENE_TEAMROCKETBASEB2F_NOOP
	clearflag FLAG_LAKE_OF_RAGE_CIVILIANS
	setflag FLAG_TURNED_OFF_SECURITY_CAMERAS
	setflag FLAG_SECURITY_CAMERA_1
	setflag FLAG_SECURITY_CAMERA_2
	setflag FLAG_SECURITY_CAMERA_3
	setflag FLAG_SECURITY_CAMERA_4
	setflag FLAG_SECURITY_CAMERA_5
	releaseall
	end

TeamRocketBaseB2F_RocketBaseLanceLeavesElectrodesMovement:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	step_end

TeamRocketBaseB2F_RocketBaseLanceElectrodeDoneText:
	.string "LANCE: That odd\n"
	.string "signal has finally\l"
	.string "stopped.\p"
	.string "The LAKE should be\n"
	.string "back to normal.\p"
	.string "You're the hero!\n"
	.string "Let me thank you\p"
	.string "on behalf of all\n"
	.string "the POKéMON.\p"
	.string "Oh, yes. You\n"
	.string "should take this.\p"
	.string "I found it here,\n"
	.string "but I don't have\l"
	.string "any need for it.$"

TeamRocketBaseB2F_RocketBaseLanceWhirlpoolText:
	.string "That's WHIRLPOOL.\n"
	.string "Teach it to a\p"
	.string "POKéMON to get\n"
	.string "across wild water.\p"
	.string "But keep this in\n"
	.string "mind.\p"
	.string "You can use that\n"
	.string "out of battle only\p"
	.string "with the BADGE\n"
	.string "from MAHOGANY GYM.$"

TeamRocketBaseB2F_RocketBaseLanceMonMasterText:
	.string "{PLAYER}…\p"
	.string "The journey to be-\n"
	.string "coming the POKéMON\p"
	.string "MASTER is long and\n"
	.string "difficult.\p"
	.string "Knowing that, will\n"
	.string "you keep going?\p"
	.string "…\p"
	.string "I see. No, you're\n"
	.string "right.\p"
	.string "If you would give\n"
	.string "up that easily,\p"
	.string "you would have\n"
	.string "never chased that\p"
	.string "dream in the first\n"
	.string "place.\p"
	.string "I look forward to\n"
	.string "seeing you again!$"

TeamRocketBaseB2F_RocketBaseLanceLeavesBaseMovement:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

TeamRocketBaseB2F_RocketElectrode2::
	lock
	playmoncry SPECIES_ELECTRODE, 0
	setwildbattle SPECIES_ELECTRODE, 23, ITEM_NONE
	dowildbattle
	compare VAR_RESULT, FALSE
	goto_if_ne TeamRocketBaseB2FReloadMap
	removeobject 6
	removeobject 9
	goto_if_unset FLAG_TEAM_ROCKET_BASE_B2F_ELECTRODE_1, TeamRocketBaseB2FReloadMap
	goto_if_unset FLAG_TEAM_ROCKET_BASE_B2F_ELECTRODE_2, TeamRocketBaseB2FReloadMap
	goto_if_unset FLAG_TEAM_ROCKET_BASE_B2F_ELECTRODE_3, TeamRocketBaseB2FReloadMap
	fadedefaultbgm
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB2F_RocketBasePlayerLeavesElectrodesMovement2
	waitmovement 0
	goto TeamRocketBaseB2F_RocketBaseElectrodeScript

TeamRocketBaseB2F_RocketBasePlayerLeavesElectrodesMovement2:
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

TeamRocketBaseB2F_RocketElectrode3::
	lock
	playmoncry SPECIES_ELECTRODE, 0
	setwildbattle SPECIES_ELECTRODE, 23, ITEM_NONE
	dowildbattle
	compare VAR_RESULT, FALSE
	goto_if_ne TeamRocketBaseB2FReloadMap
	removeobject 7
	removeobject 10
	goto_if_unset FLAG_TEAM_ROCKET_BASE_B2F_ELECTRODE_1, TeamRocketBaseB2FReloadMap
	goto_if_unset FLAG_TEAM_ROCKET_BASE_B2F_ELECTRODE_2, TeamRocketBaseB2FReloadMap
	goto_if_unset FLAG_TEAM_ROCKET_BASE_B2F_ELECTRODE_3, TeamRocketBaseB2FReloadMap
	fadedefaultbgm
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB2F_RocketBasePlayerLeavesElectrodesMovement3
	waitmovement 0
	goto TeamRocketBaseB2F_RocketBaseElectrodeScript

TeamRocketBaseB2F_RocketBasePlayerLeavesElectrodesMovement3:
	walk_right
	walk_right
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

TeamRocketBaseB2F_TrainerGruntM17::
	trainerbattle_single TRAINER_GRUNT_M_17, TeamRocketBaseB2F_GruntM17SeenText, TeamRocketBaseB2F_GruntM17BeatenText
	goto TeamRocketBaseB2F_TrainerGruntM17_Script

TeamRocketBaseB2F_GruntM17SeenText:
	.string "The door won't\n"
	.string "open?\p"
	.string "Well, duh.\n"
	.string "It has to have a\p"
	.string "password that only\n"
	.string "TEAM ROCKET knows.$"

TeamRocketBaseB2F_GruntM17BeatenText:
	.string "What? I lost?$"

TeamRocketBaseB2F_TrainerGruntM17_Script::
	message TeamRocketBaseB2F_GruntM17AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

TeamRocketBaseB2F_GruntM17AfterBattleText:
	.string "Heh, I'm just a\n"
	.string "GRUNT.\p"
	.string "I don't know the\n"
	.string "password. Too bad\l"
	.string "for you.$"

TeamRocketBaseB2F_TrainerGruntM18::
	trainerbattle_single TRAINER_GRUNT_M_18, TeamRocketBaseB2F_GruntM18SeenText, TeamRocketBaseB2F_GruntM18BeatenText
	goto TeamRocketBaseB2F_TrainerGruntM18_Script

TeamRocketBaseB2F_GruntM18SeenText:
	.string "Oh, a kid? I don't\n"
	.string "really like this,\p"
	.string "but eliminate you\n"
	.string "I must.$"

TeamRocketBaseB2F_GruntM18BeatenText:
	.string "I knew I'd lose…$"

TeamRocketBaseB2F_TrainerGruntM18_Script::
	message TeamRocketBaseB2F_GruntM18AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

TeamRocketBaseB2F_GruntM18AfterBattleText:
	.string "I got wiped out on\n"
	.string "the last mission\l"
	.string "by a kid too.\p"
	.string "When we were ab-\n"
	.string "ducting POKéMON,\p"
	.string "this kid with long\n"
	.string "red hair and mean-\p"
	.string "looking eyes just\n"
	.string "creamed me…$"

TeamRocketBaseB2F_TrainerGruntM19::
	trainerbattle_single TRAINER_GRUNT_M_19, TeamRocketBaseB2F_GruntM19SeenText, TeamRocketBaseB2F_GruntM19BeatenText
	goto TeamRocketBaseB2F_TrainerGruntM19_Script

TeamRocketBaseB2F_GruntM19SeenText:
	.string "You rotten little\n"
	.string "pest!$"

TeamRocketBaseB2F_GruntM19BeatenText:
	.string "Grrrr…$"

TeamRocketBaseB2F_TrainerGruntM19_Script::
	message TeamRocketBaseB2F_GruntM19AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

TeamRocketBaseB2F_GruntM19AfterBattleText:
	.string "Heh, only the boss\n"
	.string "knows the password\l"
	.string "for that door.\p"
	.string "Where's the boss?\n"
	.string "Who knows? Go look\l"
	.string "for yourself.$"

TeamRocketBaseB2F_LanceHealsScript1::
	lockall
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	goto TeamRocketBaseB2F_LanceHealsCommon

TeamRocketBaseB2F_LanceHealsCommon::
	message TeamRocketBaseB2F_LanceHealsText1
	waitmessage
	waitbuttonpress
	closemessage
	fadescreen FADE_TO_WHITE
	@ TODO: special StubbedTrainerRankings_Healings
	playse SE_USE_ITEM
	special HealPlayerParty
	fadescreen FADE_FROM_WHITE
	message TeamRocketBaseB2F_LanceHealsText2
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_SCENE_TEAM_ROCKET_BASE_B2F, SCENE_TEAMROCKETBASEB2F_ROCKET_BOSS
	setflag FLAG_LANCE_HEALED_YOU_IN_TEAM_ROCKET_BASE
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 3
	goto_if_eq TeamRocketBaseB2F_LanceHealsCommon_FacingRight
	applymovement 3, TeamRocketBaseB2F_RocketBaseLanceLeavesAfterHealMovement
	waitmovement 0
	removeobject 3
	releaseall
	end

TeamRocketBaseB2F_LanceHealsText1:
	.string "LANCE: Are you all\n"
	.string "right?\p"
	.string "Your POKéMON are\n"
	.string "hurt and tired.\p"
	.string "Here, give them\n"
	.string "some of my medi-\l"
	.string "cine.$"

TeamRocketBaseB2F_LanceHealsText2:
	.string "LANCE: {PLAYER},\n"
	.string "let's give it our\l"
	.string "best for POKéMON.$"

TeamRocketBaseB2F_LanceHealsCommon_FacingRight::
	applymovement 3, TeamRocketBaseB2F_RocketBaseLanceLeavesAfterHealRightMovement
	waitmovement 0
	removeobject 3
	releaseall
	end

TeamRocketBaseB2F_RocketBaseLanceLeavesAfterHealMovement:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

TeamRocketBaseB2F_RocketBaseLanceLeavesAfterHealRightMovement:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

TeamRocketBaseB2F_LanceHealsScript2::
	lockall
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	turnobject 3, DIR_WEST
	goto TeamRocketBaseB2F_LanceHealsCommon

TeamRocketBaseB2F_RocketBaseBossFLeft::
	lockall
	setobjectxyperm 3, 9, 13
	goto TeamRocketBaseB2F_RocketBaseBossFScript

TeamRocketBaseB2F_RocketBaseBossFScript::
	clearflag FLAG_TEAM_ROCKET_BASE_B2F_EXECUTIVE
	addobject 2
	clearflag FLAG_TEAM_ROCKET_BASE_B2F_GRUNT_WITH_EXECUTIVE
	addobject 1
	message TeamRocketBaseB2F_RocketBaseExecutiveFHoldItText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB2F_RocketBasePlayerApproachesBossFMovement
	waitmovement 0
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	applymovement 2, TeamRocketBaseB2F_RocketBaseBossFApproachesPlayerMovement
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	applymovement 1, TeamRocketBaseB2F_RocketBaseGruntApproachesPlayerMovement
	waitmovement 0
	message TeamRocketBaseB2F_RocketBaseBossFThrashText
	waitmessage
	waitbuttonpress
	closemessage
	playmoncry SPECIES_DRAGONITE, 0
	turnobject 2, DIR_WEST
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	clearflag FLAG_TEAM_ROCKET_BASE_B2F_DRAGONITE
	addobject 4
	applymovement 4, TeamRocketBaseB2F_RocketBaseDragoniteAttacksMovement
	waitmovement 0
	applymovement 2, TeamRocketBaseB2F_RocketBaseBossFHitMovement
	waitmovement 0
	applymovement 1, TeamRocketBaseB2F_RocketBaseGruntProtectsBossFMovement
	waitmovement 0
	clearflag FLAG_TEAM_ROCKET_BASE_B2F_LANCE
	addobject 3
	applymovement 3, TeamRocketBaseB2F_RocketBaseLanceApproachesBossFMovement
	waitmovement 0
	message TeamRocketBaseB2F_RocketBaseLanceShareFunText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	applymovement 2, TeamRocketBaseB2F_RocketBaseBossFFacesPlayerMovement
	waitmovement 0
	message TeamRocketBaseB2F_RocketBaseBossDontMeddleText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 1, TeamRocketBaseB2F_RocketBaseGruntBattlesLanceMovement
	waitmovement 0
	applymovement 2, TeamRocketBaseB2F_RocketBaseBossFBattlesPlayerMovement
	waitmovement 0
	setvar VAR_LAST_TALKED, 2
	trainerbattle_no_intro TRAINER_EXECUTIVE_F_2, TeamRocketBaseB2F_RocketBaseBossWinText
	removeobject 4
	setflag FLAG_TEAM_ROCKET_BASE_B2F_EXECUTIVE
	setflag FLAG_TEAM_ROCKET_BASE_B2F_GRUNT_WITH_EXECUTIVE
	setflag FLAG_TEAM_ROCKET_BASE_B2F_LANCE
	setflag FLAG_BEAT_ROCKET_EXECUTIVEF_2
	message TeamRocketBaseB2F_RocketBaseBossRetreatText
	waitmessage
	waitbuttonpress
	closemessage
	@ TODO: special FadeOutToBlack
	removeobject 1
	removeobject 2
	removeobject 11
	removeobject 12
	removeobject 13
	delay 30
	@ TODO: special FadeInFromBlack
	setvar VAR_SCENE_TEAM_ROCKET_BASE_B2F, SCENE_TEAMROCKETBASEB2F_ELECTRODES
	clearflag FLAG_TEAM_ROCKET_BASE_B2F_LANCE
	turnobject 3, DIR_SOUTH
	message TeamRocketBaseB2F_RocketBaseLancePostBattleText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 3, TeamRocketBaseB2F_RocketBaseLanceChecksPlayerMovement
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	message TeamRocketBaseB2F_RocketBaseLancePowerOffText
	waitmessage
	waitbuttonpress
	closemessage
	@ TODO: follow TEAMROCKETBASEB2F_LANCE, PLAYER (no follow in this engine yet)
	applymovement 3, TeamRocketBaseB2F_RocketBaseLanceApproachesMachineMovement
	waitmovement 0
	@ TODO: stopfollow (no follow in this engine yet)
	applymovement 3, TeamRocketBaseB2F_RocketBaseLancePacesMovement
	waitmovement 0
	message TeamRocketBaseB2F_RockerBaseLanceElectrodeFaintText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 3, TeamRocketBaseB2F_RocketBaseLanceApproachesElectrodesMovement
	waitmovement 0
	removeobject 3
	goto TeamRocketBaseB2F_RocketBaseCantLeaveScript

TeamRocketBaseB2F_RocketBaseExecutiveFHoldItText:
	.string "Hold it right\n"
	.string "there!$"

TeamRocketBaseB2F_RocketBasePlayerApproachesBossFMovement:
	walk_down
	walk_down
	walk_down
	face_right
	step_end

TeamRocketBaseB2F_RocketBaseBossFApproachesPlayerMovement:
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	face_down
	step_end

TeamRocketBaseB2F_RocketBaseGruntApproachesPlayerMovement:
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	step_end

TeamRocketBaseB2F_RocketBaseBossFThrashText:
	.string "We can't have a\n"
	.string "brat like you on\l"
	.string "the loose.\p"
	.string "It's harmful to\n"
	.string "TEAM ROCKET's\l"
	.string "pride, you see.\p"
	.string "However strong you\n"
	.string "may be, you can't\p"
	.string "take both of us at\n"
	.string "the same time.\p"
	.string "Sorry, baby. Now\n"
	.string "get ready to be\l"
	.string "thrashed.$"

TeamRocketBaseB2F_RocketBaseDragoniteAttacksMovement:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

TeamRocketBaseB2F_RocketBaseBossFHitMovement:
	lock_facing_direction
	@ set_sliding: no walking animation in Crystal; Emerald walks normally
	jump_2_right
	@ remove_sliding: no walking animation in Crystal; Emerald walks normally
	unlock_facing_direction
	step_end

TeamRocketBaseB2F_RocketBaseGruntProtectsBossFMovement:
	walk_fast_left
	walk_fast_up
	face_left
	step_end

TeamRocketBaseB2F_RocketBaseLanceApproachesBossFMovement:
	walk_right
	walk_right
	walk_right
	step_end

TeamRocketBaseB2F_RocketBaseLanceShareFunText:
	.string "Hey! Don't be so\n"
	.string "selfish. Spread\l"
	.string "the fun around.$"

TeamRocketBaseB2F_RocketBaseBossFFacesPlayerMovement:
	walk_slow_down
	face_left
	step_end

TeamRocketBaseB2F_RocketBaseBossDontMeddleText:
	.string "What? You had an\n"
	.string "accomplice?\p"
	.string "Where is your\n"
	.string "sense of honor?\p"
	.string "As the interim\n"
	.string "boss in place of\p"
	.string "GIOVANNI, I'll\n"
	.string "show you how wrong\p"
	.string "it is to meddle\n"
	.string "with TEAM ROCKET!$"

TeamRocketBaseB2F_RocketBaseGruntBattlesLanceMovement:
	walk_fast_left
	step_end

TeamRocketBaseB2F_RocketBaseBossFBattlesPlayerMovement:
	walk_fast_left
	step_end

TeamRocketBaseB2F_RocketBaseBossWinText:
	.string "Tch, you really\n"
	.string "are strong.\p"
	.string "It's too bad.\p"
	.string "If you were to\n"
	.string "join TEAM ROCKET,\p"
	.string "you could become\n"
	.string "an EXECUTIVE.$"

TeamRocketBaseB2F_RocketBaseBossRetreatText:
	.string "…This hideout is\n"
	.string "done for…\p"
	.string "But that's fine.\n"
	.string "The broadcast ex-\l"
	.string "periment was a\l"
	.string "total success.\p"
	.string "It doesn't matter\n"
	.string "what happens to\l"
	.string "this hideout now.\p"
	.string "We have much big-\n"
	.string "ger plans.\p"
	.string "You'll come to\n"
	.string "appreciate TEAM\p"
	.string "ROCKET's true\n"
	.string "power soon enough.\p"
	.string "Enjoy yourself\n"
	.string "while you can…\p"
	.string "Fufufufu…$"

TeamRocketBaseB2F_RocketBaseLancePostBattleText:
	.string "LANCE: That did\n"
	.string "it. We defeated\p"
	.string "all the ROCKETS\n"
	.string "here.\p"
	.string "But I'm concerned\n"
	.string "about the young\p"
	.string "guy I battled in\n"
	.string "the process…$"

TeamRocketBaseB2F_RocketBaseLanceChecksPlayerMovement:
	walk_right
	walk_right
	face_down
	step_end

TeamRocketBaseB2F_RocketBaseLancePowerOffText:
	.string "Sorry, {PLAYER}.\n"
	.string "I saw how well you\p"
	.string "were doing, so I\n"
	.string "just hung back.\p"
	.string "Now all there is\n"
	.string "left to do is to\p"
	.string "turn off that odd\n"
	.string "radio signal.$"

TeamRocketBaseB2F_RocketBaseLanceApproachesMachineMovement:
	walk_up
	walk_up
	walk_up
	step_end

TeamRocketBaseB2F_RocketBaseLancePacesMovement:
	delay_8
	walk_left
	walk_left
	face_up
	delay_8
	walk_right
	walk_right
	walk_right
	walk_right
	face_up
	delay_8
	walk_left
	walk_left
	face_down
	step_end

TeamRocketBaseB2F_RockerBaseLanceElectrodeFaintText:
	.string "It's this machine\n"
	.string "that's causing all\l"
	.string "the problems.\p"
	.string "I don't see a\n"
	.string "switch on it…\p"
	.string "We have no choice.\n"
	.string "We have to make\p"
	.string "all the ELECTRODE\n"
	.string "faint.\p"
	.string "That should stop\n"
	.string "this machine from\p"
	.string "transmitting that\n"
	.string "strange signal.\p"
	.string "It's no fault of\n"
	.string "the POKéMON, so it\p"
	.string "makes me feel\n"
	.string "guilty.\p"
	.string "{PLAYER}, let's\n"
	.string "split the job.$"

TeamRocketBaseB2F_RocketBaseLanceApproachesElectrodesMovement:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

TeamRocketBaseB2F_RocketBaseCantLeaveScript::
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB2F_RocketBasePlayerCantLeaveElectrodesMovement
	waitmovement 0
	releaseall
	end

TeamRocketBaseB2F_RocketBasePlayerCantLeaveElectrodesMovement:
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	face_up
	step_end

TeamRocketBaseB2F_RocketBaseBossFRight::
	lockall
	setobjectxyperm 2, 21, 16
	setobjectxyperm 1, 21, 16
	setobjectxyperm 4, 10, 13
	setobjectxyperm 3, 10, 13
	goto TeamRocketBaseB2F_RocketBaseBossFScript

TeamRocketBaseB2F_RocketBaseLancesSideScript::
	lockall
	message TeamRocketBaseB2F_RocketBaseLancesSideText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB2F_RocketBasePlayerCantGoRightMovement
	waitmovement 0
	releaseall
	end

TeamRocketBaseB2F_RocketBaseLancesSideText:
	.string "LANCE: Leave this\n"
	.string "side to me.$"

TeamRocketBaseB2F_RocketBasePlayerCantGoRightMovement:
	walk_left
	step_end

TeamRocketBaseB2FLockedDoor::
	lockall
	@ TODO: conditional_event EVENT_OPENED_DOOR_TO_ROCKET_HIDEOUT_TRANSMITTER, .Script
	goto TeamRocketBaseB2FLockedDoor_Script

TeamRocketBaseB2FLockedDoor_Script::
	goto_if_set FLAG_LEARNED_HAIL_GIOVANNI, TeamRocketBaseB2FLockedDoor_KnowsPassword
	message TeamRocketBaseB2F_RocketBaseDoorNoPasswordText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

TeamRocketBaseB2FLockedDoor_KnowsPassword::
	message TeamRocketBaseB2F_RocketBaseDoorKnowPasswordText
	waitmessage
	waitbuttonpress
	playse SE_DOOR
	setmetatile 14, 12, 642, FALSE
	setmetatile 15, 12, 642, FALSE
	setmetatile 14, 13, 642, FALSE
	setmetatile 15, 13, 642, FALSE
	special DrawWholeMapView
	closemessage
	setflag FLAG_OPENED_DOOR_TO_ROCKET_HIDEOUT_TRANSMITTER
	waitse
	releaseall
	end

TeamRocketBaseB2F_RocketBaseDoorNoPasswordText:
	.string "The door's closed…\p"
	.string "It needs a pass-\n"
	.string "word to open.$"

TeamRocketBaseB2F_RocketBaseDoorKnowPasswordText:
	.string "The door's closed…\p"
	.string "{PLAYER} entered\n"
	.string "the password.\p"
	.string "The door opened!$"

TeamRocketBaseB2FTransmitterScript::
	lockall
	goto_if_set FLAG_CLEARED_ROCKET_HIDEOUT, TeamRocketBaseB2FTransmitterScript_Deactivated
	message TeamRocketBaseB2F_RocketBaseB2FTransmitterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

TeamRocketBaseB2FTransmitterScript_Deactivated::
	message TeamRocketBaseB2F_RocketBaseB2FDeactivateTransmitterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

TeamRocketBaseB2F_RocketBaseB2FTransmitterText:
	.string "It's the radio\n"
	.string "transmitter that's\p"
	.string "sending the\n"
	.string "sinister signal.\p"
	.string "It's working at\n"
	.string "full capacity.$"

TeamRocketBaseB2F_RocketBaseB2FDeactivateTransmitterText:
	.string "The radio trans-\n"
	.string "mitter has finally\p"
	.string "stopped its evil\n"
	.string "broadcast.$"
