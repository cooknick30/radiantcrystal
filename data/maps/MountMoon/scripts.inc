MountMoon_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MountMoon_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

MountMoon_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_MOUNT_MOON, SCENE_MOUNTMOON_RIVAL_BATTLE, MountMoonRivalEncounterScene
	.2byte 0


MountMoonRivalEncounterScene::
	lockall
	goto MountMoonRivalBattleScript

MountMoonRivalBattleScript::
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	fadeoutbgm 0
	delay 30
	applymovement 1, MountMoonRivalMovementBefore
	waitmovement 0
	playbgm MUS_ENCOUNTER_RIVAL, FALSE
	message MountMoonRivalTextBefore
	waitmessage
	waitbuttonpress
	closemessage
	compare VAR_STARTER_MON, 1
	goto_if_eq MountMoonRivalBattleScript_Totodile
	compare VAR_STARTER_MON, 0
	goto_if_eq MountMoonRivalBattleScript_Chikorita
	setvar VAR_LAST_TALKED, 1
	trainerbattle_wintext TRAINER_RIVAL2_1_TOTODILE, 0, MountMoonRivalTextWin, MountMoonRivalTextLoss
	goto MountMoonRivalBattleScript_FinishBattle

MountMoonRivalMovementBefore:
	walk_left
	walk_left
	walk_left
	step_end

MountMoonRivalTextBefore:
	.string "…… …… ……\p"
	.string "It's been a while,\n"
	.string "{PLAYER}.\p"
	.string "…Since I lost to\n"
	.string "you, I thought\p"
	.string "about what I was\n"
	.string "lacking with my\l"
	.string "POKéMON…\p"
	.string "And we came up\n"
	.string "with an answer.\p"
	.string "{PLAYER}, now we'll\n"
	.string "show you!$"

MountMoonRivalBattleScript_Totodile::
	setvar VAR_LAST_TALKED, 1
	trainerbattle_wintext TRAINER_RIVAL2_1_CHIKORITA, 0, MountMoonRivalTextWin, MountMoonRivalTextLoss
	goto MountMoonRivalBattleScript_FinishBattle

MountMoonRivalBattleScript_Chikorita::
	setvar VAR_LAST_TALKED, 1
	trainerbattle_wintext TRAINER_RIVAL2_1_CYNDAQUIL, 0, MountMoonRivalTextWin, MountMoonRivalTextLoss
	goto MountMoonRivalBattleScript_FinishBattle

MountMoonRivalTextWin:
	.string "…… …… ……\p"
	.string "I thought I raised\n"
	.string "my POKéMON to be\p"
	.string "the best they\n"
	.string "could be…\p"
	.string "…But it still \n"
	.string "wasn't enough…$"

MountMoonRivalTextLoss:
	.string "…… …… ……\p"
	.string "I've repaid my\n"
	.string "debt to you.\p"
	.string "With my POKéMON,\n"
	.string "I'm going to beat\p"
	.string "the CHAMPION and\n"
	.string "become the world's\l"
	.string "greatest trainer.$"

MountMoonRivalBattleScript_FinishBattle::
	playbgm MUS_RIVAL_EXIT, FALSE
	message MountMoonRivalTextAfter
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 1, MountMoonRivalMovementAfter
	waitmovement 0
	removeobject 1
	setvar VAR_SCENE_MOUNT_MOON, SCENE_MOUNTMOON_NOOP
	setflag FLAG_BEAT_RIVAL_IN_MT_MOON
	fadedefaultbgm
	releaseall
	end

MountMoonRivalTextAfter:
	.string "…… …… ……\p"
	.string "…You won, fair\n"
	.string "and square.\p"
	.string "I admit it. But\n"
	.string "this isn't the\l"
	.string "end.\p"
	.string "I'm going to be\n"
	.string "the greatest POKé-\l"
	.string "MON trainer ever.\p"
	.string "Because these guys\n"
	.string "are behind me.\p"
	.string "…Listen, {PLAYER}.\p"
	.string "One of these days\n"
	.string "I'm going to prove\p"
	.string "how good I am by\n"
	.string "beating you.$"

MountMoonRivalMovementAfter:
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MountMoon_ObjectEvent::
	lock
	faceplayer
	message MountMoon_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

MountMoon_ObjectEventText:
	.string "Object event$"
