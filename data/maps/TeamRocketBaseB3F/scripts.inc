TeamRocketBaseB3F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, TeamRocketBaseB3FCheckGiovanniDoorCallback_Callback
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TeamRocketBaseB3F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

TeamRocketBaseB3F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_TEAM_ROCKET_BASE_B3F, SCENE_TEAMROCKETBASEB3F_LANCE_GETS_PASSWORD, TeamRocketBaseB3FLanceGetsPasswordScene
	.2byte 0


TeamRocketBaseB3FRocketScript::
	msgbox TeamRocketBaseB3FRocketScript_Text_0, MSGBOX_NPC
	return


TeamRocketBaseB3FProtein::
	finditem ITEM_PROTEIN
	return


TeamRocketBaseB3FXSpecial::
	finditem ITEM_X_SPECIAL
	return


TeamRocketBaseB3FFullHeal::
	finditem ITEM_FULL_HEAL
	return


TeamRocketBaseB3FIceHeal::
	finditem ITEM_ICE_HEAL
	return


TeamRocketBaseB3FUltraBall::
	finditem ITEM_ULTRA_BALL
	return


TeamRocketBaseB3FLanceGetsPasswordScene::
	lockall
	goto TeamRocketBaseB3F_LanceGetPasswordScript

TeamRocketBaseB3F_LanceGetPasswordScript::
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	delay 10
	turnobject 3, DIR_EAST
	delay 40
	applymovement 1, TeamRocketBaseB3F_RocketBaseLanceApproachesPlayerMovement
	waitmovement 0
	message TeamRocketBaseB3F_LanceGetPasswordText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 1, TeamRocketBaseB3F_RocketBaseLanceLeavesMovement
	waitmovement 0
	removeobject 1
	setvar VAR_SCENE_TEAM_ROCKET_BASE_B3F, SCENE_TEAMROCKETBASEB3F_RIVAL_ENCOUNTER
	releaseall
	end

TeamRocketBaseB3F_RocketBaseLanceApproachesPlayerMovement:
	walk_right
	step_end

TeamRocketBaseB3F_LanceGetPasswordText:
	.string "LANCE: It takes\n"
	.string "two passwords to\p"
	.string "get into the\n"
	.string "boss's quarters.\p"
	.string "Those passwords\n"
	.string "are known only to\l"
	.string "a few ROCKETS.\p"
	.string "That ROCKET there\n"
	.string "very graciously\l"
	.string "told me so.\p"
	.string "{PLAYER}, let's go\n"
	.string "get the passwords.$"

TeamRocketBaseB3F_RocketBaseLanceLeavesMovement:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

TeamRocketBaseB3FCheckGiovanniDoorCallback_Callback::
	goto_if_set FLAG_OPENED_DOOR_TO_GIOVANNIS_OFFICE, TeamRocketBaseB3FCheckGiovanniDoorCallback_OpenSesame_Callback
	end

TeamRocketBaseB3FCheckGiovanniDoorCallback_OpenSesame_Callback::
	setmetatile 10, 8, 642, FALSE
	setmetatile 11, 8, 642, FALSE
	setmetatile 10, 9, 642, FALSE
	setmetatile 11, 9, 642, FALSE
	end

TeamRocketBaseB3F_ObjectEvent::
	lock
	faceplayer
	message TeamRocketBaseB3F_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

TeamRocketBaseB3F_ObjectEventText:
	.string "Object event$"

TeamRocketBaseB3F_RocketBaseMurkrow::
	lock
	message TeamRocketBaseB3F_RocketBaseMurkrowText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_LEARNED_HAIL_GIOVANNI
	releaseall
	end

TeamRocketBaseB3F_RocketBaseMurkrowText:
	.string "MURKROW: The\n"
	.string "password is…\p"
	.string "HAIL GIOVANNI.$"

TeamRocketBaseB3F_SlowpokeTailGrunt::
	trainerbattle_single TRAINER_GRUNT_F_5, TeamRocketBaseB3F_GruntF5SeenText, TeamRocketBaseB3F_GruntF5BeatenText
	goto TeamRocketBaseB3F_GruntF5Script

TeamRocketBaseB3F_GruntF5SeenText:
	.string "Do I know the\n"
	.string "password?\p"
	.string "Maybe.\p"
	.string "But no weakling's\n"
	.string "going to get it!$"

TeamRocketBaseB3F_GruntF5BeatenText:
	.string "All right. Stop.\n"
	.string "I'll tell you.$"

TeamRocketBaseB3F_GruntF5Script::
	message TeamRocketBaseB3F_GruntF5AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_LEARNED_SLOWPOKETAIL
	releaseall
	end

TeamRocketBaseB3F_GruntF5AfterBattleText:
	.string "The password to\n"
	.string "the boss's room is\p"
	.string "SLOWPOKETAIL.\p"
	.string "But it's useless\n"
	.string "unless you have\l"
	.string "two passwords.$"

TeamRocketBaseB3F_RaticateTailGrunt::
	trainerbattle_single TRAINER_GRUNT_M_28, TeamRocketBaseB3F_GruntM28SeenText, TeamRocketBaseB3F_GruntM28BeatenText
	goto TeamRocketBaseB3F_GruntM28Script

TeamRocketBaseB3F_GruntM28SeenText:
	.string "Hyuck-hyuck-hyuck!\p"
	.string "You're challenging\n"
	.string "me to a battle?\p"
	.string "Hah! You're nuts,\n"
	.string "but you have guts!\p"
	.string "I like that!\p"
	.string "If you can beat\n"
	.string "me, I'll tell you\p"
	.string "a password to the\n"
	.string "boss's room!$"

TeamRocketBaseB3F_GruntM28BeatenText:
	.string "Hyuck-hyuck-hyuck!\n"
	.string "You're good!$"

TeamRocketBaseB3F_GruntM28Script::
	message TeamRocketBaseB3F_GruntM28AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_LEARNED_RATICATE_TAIL
	releaseall
	end

TeamRocketBaseB3F_GruntM28AfterBattleText:
	.string "Hyuck-hyuck-hyuck!\p"
	.string "The password to\n"
	.string "the boss's room…\p"
	.string "Uh…, I think it is\n"
	.string "RATICATE TAIL.$"

TeamRocketBaseB3F_TrainerScientistRoss::
	trainerbattle_single TRAINER_SCIENTIST_ROSS, TeamRocketBaseB3F_ScientistRossSeenText, TeamRocketBaseB3F_ScientistRossBeatenText
	goto TeamRocketBaseB3F_TrainerScientistRoss_Script

TeamRocketBaseB3F_ScientistRossSeenText:
	.string "I used to work for\n"
	.string "SILPH, but now I\p"
	.string "run research for\n"
	.string "TEAM ROCKET.\p"
	.string "A meddlesome child\n"
	.string "like you needs to\l"
	.string "be punished.$"

TeamRocketBaseB3F_ScientistRossBeatenText:
	.string "A mere tactical\n"
	.string "error cost me…$"

TeamRocketBaseB3F_TrainerScientistRoss_Script::
	message TeamRocketBaseB3F_ScientistRossAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

TeamRocketBaseB3F_ScientistRossAfterBattleText:
	.string "A radio signal\n"
	.string "that drives POKé-\l"
	.string "MON mad…\p"
	.string "My experiment is a\n"
	.string "complete success.\p"
	.string "My promotion is\n"
	.string "assured. This loss\p"
	.string "means absolutely\n"
	.string "nothing.$"

TeamRocketBaseB3F_TrainerScientistMitch::
	trainerbattle_single TRAINER_SCIENTIST_MITCH, TeamRocketBaseB3F_ScientistMitchSeenText, TeamRocketBaseB3F_ScientistMitchBeatenText
	goto TeamRocketBaseB3F_TrainerScientistMitch_Script

TeamRocketBaseB3F_ScientistMitchSeenText:
	.string "I don't care that\n"
	.string "POKéMON are hurt\l"
	.string "by our experiment.$"

TeamRocketBaseB3F_ScientistMitchBeatenText:
	.string "Thinking is my\n"
	.string "strong suit, not\l"
	.string "battling.$"

TeamRocketBaseB3F_TrainerScientistMitch_Script::
	message TeamRocketBaseB3F_ScientistMitchAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

TeamRocketBaseB3F_ScientistMitchAfterBattleText:
	.string "If we turn up the\n"
	.string "power of our radio\p"
	.string "signal for broad-\n"
	.string "cast nationwide…\p"
	.string "The very thought\n"
	.string "excites me!$"

TeamRocketBaseB3F_RocketBaseBossLeft::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB3F_RocketBasePlayerApproachesBossLeftMovement
	waitmovement 0
	goto TeamRocketBaseB3F_RocketBaseBoss

TeamRocketBaseB3F_RocketBasePlayerApproachesBossLeftMovement:
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	face_up
	step_end

TeamRocketBaseB3F_RocketBaseBoss::
	delay 60
	applymovement 2, Crystal_Movement_EmoteShock
	waitmovement 0
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	turnobject 2, DIR_SOUTH
	message TeamRocketBaseB3F_ExecutiveM4BeforeText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 2, TeamRocketBaseB3F_RocketBaseBossApproachesPlayerMovement
	waitmovement 0
	setvar VAR_LAST_TALKED, 2
	trainerbattle_no_intro TRAINER_EXECUTIVE_M_4, TeamRocketBaseB3F_ExecutiveM4BeatenText
	setflag FLAG_BEAT_ROCKET_EXECUTIVEM_4
	message TeamRocketBaseB3F_ExecutiveM4AfterText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 2, TeamRocketBaseB3F_RocketBaseBossHitsTableMovement
	waitmovement 0
	playse SE_SELECT
	applymovement 2, TeamRocketBaseB3F_RocketBaseBossLeavesMovement
	waitmovement 0
	removeobject 2
	setvar VAR_SCENE_TEAM_ROCKET_BASE_B3F, SCENE_TEAMROCKETBASEB3F_NOOP
	releaseall
	end

TeamRocketBaseB3F_ExecutiveM4BeforeText:
	.string "What? Who are you?\n"
	.string "This is the office\p"
	.string "of our leader,\n"
	.string "GIOVANNI.\p"
	.string "Since disbanding\n"
	.string "TEAM ROCKET three\p"
	.string "years ago, he has\n"
	.string "been in training.\p"
	.string "But we're certain\n"
	.string "he will be back\p"
	.string "some day to assume\n"
	.string "command again.\p"
	.string "That's why we're\n"
	.string "standing guard.\p"
	.string "I won't let any-\n"
	.string "one disturb this\l"
	.string "place!$"

TeamRocketBaseB3F_RocketBaseBossApproachesPlayerMovement:
	walk_down
	step_end

TeamRocketBaseB3F_ExecutiveM4BeatenText:
	.string "I… I couldn't do a\n"
	.string "thing…\p"
	.string "GIOVANNI, please\n"
	.string "forgive me…$"

TeamRocketBaseB3F_ExecutiveM4AfterText:
	.string "No, I can't let\n"
	.string "this affect me.\p"
	.string "I have to inform\n"
	.string "the others…$"

TeamRocketBaseB3F_RocketBaseBossHitsTableMovement:
	walk_fast_right
	walk_fast_right
	step_end

TeamRocketBaseB3F_RocketBaseBossLeavesMovement:
	lock_facing_direction
	jump_2_left
	unlock_facing_direction
	delay_8
	delay_8
	walk_slow_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	step_end

TeamRocketBaseB3F_RocketBaseBossRight::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB3F_RocketBasePlayerApproachesBossRightMovement
	waitmovement 0
	goto TeamRocketBaseB3F_RocketBaseBoss

TeamRocketBaseB3F_RocketBasePlayerApproachesBossRightMovement:
	walk_up
	walk_up
	walk_left
	walk_up
	walk_left
	walk_left
	face_up
	step_end

TeamRocketBaseB3F_RocketBaseRival::
	lockall
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	fadeoutbgm 0
	clearflag FLAG_RIVAL_TEAM_ROCKET_BASE
	addobject 9
	applymovement 9, TeamRocketBaseB3F_RocketBaseRivalEnterMovement
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	playbgm MUS_ENCOUNTER_RIVAL, FALSE
	message TeamRocketBaseB3F_RocketBaseRivalText
	waitmessage
	waitbuttonpress
	closemessage
	playse SE_SELECT
	applymovement OBJ_EVENT_ID_PLAYER, TeamRocketBaseB3F_RocketBaseRivalShovesPlayerMovement
	waitmovement 0
	applymovement 9, TeamRocketBaseB3F_RocketBaseRivalLeavesMovement
	waitmovement 0
	removeobject 9
	setvar VAR_SCENE_TEAM_ROCKET_BASE_B3F, SCENE_TEAMROCKETBASEB3F_ROCKET_BOSS
	fadedefaultbgm
	releaseall
	end

TeamRocketBaseB3F_RocketBaseRivalEnterMovement:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	step_end

TeamRocketBaseB3F_RocketBaseRivalText:
	.string "…\p"
	.string "Didn't I tell you\n"
	.string "that I was going\p"
	.string "to destroy TEAM\n"
	.string "ROCKET?\p"
	.string "…Tell me, who was\n"
	.string "the guy in the\p"
	.string "cape who used\n"
	.string "dragon POKéMON?\p"
	.string "My POKéMON were no\n"
	.string "match at all.\p"
	.string "I don't care that\n"
	.string "I lost. I can beat\p"
	.string "him by getting\n"
	.string "stronger POKéMON.\p"
	.string "It's what he said\n"
	.string "that bothers me…\p"
	.string "He told me that\n"
	.string "I don't love and\p"
	.string "trust my POKéMON\n"
	.string "enough.\p"
	.string "I'm furious that I\n"
	.string "lost to a bleeding\l"
	.string "heart like him.\p"
	.string "…Humph! I don't\n"
	.string "have the time for\l"
	.string "the likes of you!$"

TeamRocketBaseB3F_RocketBaseRivalShovesPlayerMovement:
	lock_facing_direction
	walk_fast_right
	unlock_facing_direction
	step_end

TeamRocketBaseB3F_RocketBaseRivalLeavesMovement:
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

TeamRocketBaseB3FLockedDoor::
	lockall
	@ TODO: conditional_event EVENT_OPENED_DOOR_TO_GIOVANNIS_OFFICE, .Script
	goto TeamRocketBaseB3FLockedDoor_Script

TeamRocketBaseB3FLockedDoor_Script::
	goto_if_unset FLAG_LEARNED_SLOWPOKETAIL, TeamRocketBaseB3FLockedDoor_NeedsPassword
	goto_if_unset FLAG_LEARNED_RATICATE_TAIL, TeamRocketBaseB3FLockedDoor_NeedsPassword
	goto TeamRocketBaseB3FLockedDoor_OpenSesame

TeamRocketBaseB3FLockedDoor_NeedsPassword::
	message TeamRocketBaseB3FLockedDoorNeedsPasswordText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

TeamRocketBaseB3FLockedDoor_OpenSesame::
	message TeamRocketBaseB3FLockedDoorOpenSesameText
	waitmessage
	waitbuttonpress
	playse SE_DOOR
	setmetatile 10, 8, 642, FALSE
	setmetatile 11, 8, 642, FALSE
	setmetatile 10, 9, 642, FALSE
	setmetatile 11, 9, 642, FALSE
	special DrawWholeMapView
	closemessage
	setflag FLAG_OPENED_DOOR_TO_GIOVANNIS_OFFICE
	waitse
	releaseall
	end

TeamRocketBaseB3FLockedDoorNeedsPasswordText:
	.string "The door's closed…\p"
	.string "It needs two\n"
	.string "passwords to open.$"

TeamRocketBaseB3FLockedDoorOpenSesameText:
	.string "The door's closed…\p"
	.string "{PLAYER} entered\n"
	.string "the two passwords.\p"
	.string "The door opened!$"

TeamRocketBaseB3FOathScript::
	lockall
	goto Crystal_Std_TeamRocketOathScript

TeamRocketBaseB3FRocketScript_Text_0:
	.string "Urrggh… The guy\n"
	.string "in the cape is\l"
	.string "incredibly tough…$"
