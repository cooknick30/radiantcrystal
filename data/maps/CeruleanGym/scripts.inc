CeruleanGym_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CeruleanGym_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

CeruleanGym_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_CERULEAN_GYM, SCENE_CERULEANGYM_GRUNT_RUNS_OUT, CeruleanGymGruntRunsOutScene
	.2byte 0


CeruleanGymGruntRunsOutScene::
	lockall
	goto CeruleanGymGruntRunsOutScript

CeruleanGymGruntRunsOutScript::
	applymovement 1, CeruleanGymGruntRunsDownMovement
	waitmovement 0
	playse SE_SELECT
	applymovement 1, CeruleanGymGruntRunsIntoYouMovement
	waitmovement 0
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	message CeruleanGymGruntIntroText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 1, Crystal_Movement_EmoteShock
	waitmovement 0
	applymovement 1, CeruleanGymGruntBacksAwayMovement
	waitmovement 0
	message CeruleanGymGruntBigMistakeText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 1, CeruleanGymGruntMovesCloseMovement
	waitmovement 0
	message CeruleanGymGruntByeText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 1, CeruleanGymGruntRunsOutMovement
	waitmovement 0
	playse SE_EXIT
	removeobject 1
	setflag FLAG_MET_ROCKET_GRUNT_AT_CERULEAN_GYM
	clearflag FLAG_ROUTE_24_ROCKET
	clearflag FLAG_ROUTE_25_MISTY_BOYFRIEND
	setvar VAR_SCENE_CERULEAN_GYM, SCENE_CERULEANGYM_NOOP
	setvar VAR_SCENE_ROUTE_25, SCENE_ROUTE25_MISTYS_DATE
	setvar VAR_SCENE_POWER_PLANT, SCENE_POWERPLANT_NOOP
	waitse
	fadedefaultbgm
	delay 30
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	delay 30
	releaseall
	end

CeruleanGymGruntRunsDownMovement:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

CeruleanGymGruntRunsIntoYouMovement:
	lock_facing_direction
	@ set_sliding: no walking animation in Crystal; Emerald walks normally
	jump_2_up
	@ remove_sliding: no walking animation in Crystal; Emerald walks normally
	unlock_facing_direction
	delay_8
	delay_8
	walk_down
	walk_down
	step_end

CeruleanGymGruntIntroText:
	.string "Oops! I so sorry!\n"
	.string "You not hurt,\l"
	.string "okay?\p"
	.string "I very busy.\n"
	.string "No time for talk-\l"
	.string "ing with you. Not\l"
	.string "good for me if\l"
	.string "seen by somebody.$"

CeruleanGymGruntBacksAwayMovement:
	lock_facing_direction
	walk_slow_up
	unlock_facing_direction
	step_end

CeruleanGymGruntBigMistakeText:
	.string "Oh no! You seen\n"
	.string "me already! I make\l"
	.string "big mistake!$"

CeruleanGymGruntMovesCloseMovement:
	walk_fast_down
	step_end

CeruleanGymGruntByeText:
	.string "Hey, you! Forget\n"
	.string "you see me, okay?\p"
	.string "You see, hear,\n"
	.string "know nothing,\p"
	.string "okay?\n"
	.string "Bye, kid! Nothing!\p"
	.string "Bye-bye a go-go!$"

CeruleanGymGruntRunsOutMovement:
	walk_fast_right
	walk_fast_down
	step_end

CeruleanGym_ObjectEvent::
	lock
	faceplayer
	message CeruleanGym_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeruleanGym_ObjectEventText:
	.string "Object event$"

CeruleanGymMistyScript::
	lock
	faceplayer
	goto_if_set FLAG_ENGINE_CASCADEBADGE, CeruleanGymMistyScript_FightDone
	message CeruleanGym_MistyIntroText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_MISTY, CeruleanGym_MistyWinLossText
	setflag FLAG_BEAT_MISTY
	settrainerflag TRAINER_SWIMMER_F_DIANA
	settrainerflag TRAINER_SWIMMER_F_BRIANA
	settrainerflag TRAINER_SWIMMER_M_PARKER
	message CeruleanGym_ReceivedCascadeBadgeText
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	setflag FLAG_ENGINE_CASCADEBADGE
	goto CeruleanGymMistyScript_FightDone

CeruleanGymMistyScript_FightDone::
	message CeruleanGym_MistyFightDoneText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeruleanGym_MistyIntroText:
	.string "MISTY: I was ex-\n"
	.string "pecting you, you\l"
	.string "pest!\p"
	.string "You may have a\n"
	.string "lot of JOHTO GYM\p"
	.string "BADGES, but you'd\n"
	.string "better not take me\l"
	.string "too lightly.\p"
	.string "My water-type\n"
	.string "POKéMON are tough!$"

CeruleanGym_MistyWinLossText:
	.string "MISTY: You really\n"
	.string "are good…\p"
	.string "I'll admit that\n"
	.string "you are skilled…\p"
	.string "Here you go. It's\n"
	.string "CASCADEBADGE.$"

CeruleanGym_ReceivedCascadeBadgeText:
	.string "{PLAYER} received\n"
	.string "CASCADEBADGE.$"

CeruleanGym_MistyFightDoneText:
	.string "MISTY: Are there\n"
	.string "many strong train-\l"
	.string "ers in JOHTO? Like\l"
	.string "you, I mean.\p"
	.string "I'm going to\n"
	.string "travel one day, so\p"
	.string "I can battle some\n"
	.string "skilled trainers.$"

CeruleanGym_TrainerSwimmerfDiana::
	trainerbattle_single TRAINER_SWIMMER_F_DIANA, CeruleanGym_SwimmerfDianaSeenText, CeruleanGym_SwimmerfDianaBeatenText
	goto CeruleanGym_TrainerSwimmerfDiana_Script

CeruleanGym_SwimmerfDianaSeenText:
	.string "Sorry about being\n"
	.string "away. Let's get on\l"
	.string "with it!$"

CeruleanGym_SwimmerfDianaBeatenText:
	.string "I give up! You're\n"
	.string "the winner!$"

CeruleanGym_TrainerSwimmerfDiana_Script::
	message CeruleanGym_SwimmerfDianaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeruleanGym_SwimmerfDianaAfterBattleText:
	.string "I'll be swimming\n"
	.string "quietly.$"

CeruleanGym_TrainerSwimmerfBriana::
	trainerbattle_single TRAINER_SWIMMER_F_BRIANA, CeruleanGym_SwimmerfBrianaSeenText, CeruleanGym_SwimmerfBrianaBeatenText
	goto CeruleanGym_TrainerSwimmerfBriana_Script

CeruleanGym_SwimmerfBrianaSeenText:
	.string "Don't let my ele-\n"
	.string "gant swimming un-\l"
	.string "nerve you.$"

CeruleanGym_SwimmerfBrianaBeatenText:
	.string "Ooh, you calmly\n"
	.string "disposed of me…$"

CeruleanGym_TrainerSwimmerfBriana_Script::
	message CeruleanGym_SwimmerfBrianaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeruleanGym_SwimmerfBrianaAfterBattleText:
	.string "Don't be too smug\n"
	.string "about beating me.\p"
	.string "MISTY will destroy\n"
	.string "you if you get\l"
	.string "complacent.$"

CeruleanGym_TrainerSwimmermParker::
	trainerbattle_single TRAINER_SWIMMER_M_PARKER, CeruleanGym_SwimmermParkerSeenText, CeruleanGym_SwimmermParkerBeatenText
	goto CeruleanGym_TrainerSwimmermParker_Script

CeruleanGym_SwimmermParkerSeenText:
	.string "Glub…\p"
	.string "I'm first! Come\n"
	.string "and get me!$"

CeruleanGym_SwimmermParkerBeatenText:
	.string "This can't be…$"

CeruleanGym_TrainerSwimmermParker_Script::
	message CeruleanGym_SwimmermParkerAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeruleanGym_SwimmermParkerAfterBattleText:
	.string "MISTY has gotten\n"
	.string "much better in the\l"
	.string "past few years.\p"
	.string "Don't let your\n"
	.string "guard down, or\l"
	.string "you'll be crushed!$"

CeruleanGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_MISTY, CeruleanGymGuideScript_CeruleanGymGuideWinScript
	message CeruleanGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeruleanGymGuideScript_CeruleanGymGuideWinScript::
	message CeruleanGymGuideWinText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeruleanGymGuideText:
	.string "Yo! CHAMP in\n"
	.string "making!\p"
	.string "Since MISTY was\n"
	.string "away, I went out\p"
	.string "for some fun too.\n"
	.string "He-he-he.$"

CeruleanGymGuideWinText:
	.string "Hoo, you showed me\n"
	.string "how tough you are.\p"
	.string "As always, that\n"
	.string "was one heck of a\l"
	.string "great battle!$"

CeruleanGymHiddenMachinePart::
	lockall
	@ TODO: hiddenitem MACHINE_PART, EVENT_FOUND_MACHINE_PART_IN_CERULEAN_GYM

CeruleanGymStatue1::
	lockall
	goto_if_unset FLAG_TRAINERS_IN_CERULEAN_GYM, CeruleanGymStatue
	message CeruleanGymNote1Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeruleanGymStatue::
	goto_if_set FLAG_ENGINE_CASCADEBADGE, CeruleanGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

CeruleanGymNote1Text:
	.string "Sorry, I'll be out\n"
	.string "for a while.\l"
	.string "MISTY, GYM LEADER$"

CeruleanGym_TrainerName_MISTY1:
	.string "MISTY$"

CeruleanGymStatue_Beaten::
	bufferstring 1, CeruleanGym_TrainerName_MISTY1
	goto Crystal_Std_GymStatue2Script

CeruleanGymStatue2::
	lockall
	goto_if_unset FLAG_TRAINERS_IN_CERULEAN_GYM, CeruleanGymStatue
	message CeruleanGymNote2Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeruleanGymNote2Text:
	.string "Since MISTY's out,\n"
	.string "we'll be away too.\l"
	.string "GYM TRAINERS$"
