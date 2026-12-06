DragonsDenB1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, DragonsDenB1FCheckRivalCallback_Callback
	.byte 0


DragonsDenB1FCalcium::
	finditem ITEM_CALCIUM
	return


DragonsDenB1FMaxElixer::
	finditem ITEM_MAX_ELIXIR
	return


DragonShrineSignpost::
	msgbox DragonsDenB1F_Text_DragonShrineSignpostText, MSGBOX_SIGN
	return


DragonsDenB1FCheckRivalCallback_Callback::
	goto_if_set FLAG_BEAT_RIVAL_IN_MT_MOON, DragonsDenB1FCheckRivalCallback_CheckDay_Callback
	setflag FLAG_RIVAL_DRAGONS_DEN
	end

DragonsDenB1FCheckRivalCallback_CheckDay_Callback::
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 2
	goto_if_eq DragonsDenB1FCheckRivalCallback_AppearRival_Callback
	compare VAR_RESULT, 4
	goto_if_eq DragonsDenB1FCheckRivalCallback_AppearRival_Callback
	setflag FLAG_RIVAL_DRAGONS_DEN
	end

DragonsDenB1FCheckRivalCallback_AppearRival_Callback::
	clearflag FLAG_RIVAL_DRAGONS_DEN
	end

DragonsDenB1FDragonFangScript::
	lock
	additem ITEM_DRAGON_FANG, 1
	compare VAR_RESULT, FALSE
	goto_if_eq DragonsDenB1FDragonFangScript_BagFull
	removeobject 1
	bufferitemname 0, ITEM_DRAGON_FANG
	message DragonsDenB1F_Text_FoundDragonFang
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	setvar VAR_0x8000, ITEM_DRAGON_FANG
	call Crystal_EventScript_ItemNotify
	closemessage
	releaseall
	end

DragonsDenB1FDragonFangScript_BagFull::
	bufferitemname 0, ITEM_DRAGON_FANG
	message DragonsDenB1F_Text_FoundDragonFang
	waitmessage
	waitbuttonpress
	message DragonsDenB1F_Text_NoRoomForDragonFang
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



DragonsDenB1F_ObjectEvent::
	lock
	faceplayer
	message DragonsDenB1F_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


DragonsDenB1FRivalScript::
	lock
	playbgm MUS_ENCOUNTER_RIVAL, FALSE
	faceplayer
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, DragonsDenB1FRivalScript_RivalTalkAgain
	message DragonsDenB1F_RivalText_Training1
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1
	fadedefaultbgm
	releaseall
	end

DragonsDenB1FRivalScript_RivalTalkAgain::
	message DragonsDenB1F_RivalText_Training2
	waitmessage
	waitbuttonpress
	closemessage
	fadedefaultbgm
	releaseall
	end



DragonsDenB1F_TrainerCooltrainermDarin::
	trainerbattle_single TRAINER_COOLTRAINER_M_DARIN, DragonsDenB1F_CooltrainermDarinSeenText, DragonsDenB1F_CooltrainermDarinBeatenText
	goto DragonsDenB1F_TrainerCooltrainermDarin_Script



DragonsDenB1F_TrainerCooltrainermDarin_Script::
	message DragonsDenB1F_CooltrainermDarinAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


DragonsDenB1F_TrainerCooltrainerfCara::
	trainerbattle_single TRAINER_COOLTRAINER_F_CARA, DragonsDenB1F_CooltrainerfCaraSeenText, DragonsDenB1F_CooltrainerfCaraBeatenText
	goto DragonsDenB1F_TrainerCooltrainerfCara_Script



DragonsDenB1F_TrainerCooltrainerfCara_Script::
	message DragonsDenB1F_CooltrainerfCaraAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


DragonsDenB1F_TrainerTwinsLeaandpia1::
	trainerbattle_single TRAINER_TWINS_LEAANDPIA_1, DragonsDenB1F_TwinsLeaandpia1SeenText, DragonsDenB1F_TwinsLeaandpia1BeatenText
	goto DragonsDenB1F_TrainerTwinsLeaandpia1_Script



DragonsDenB1F_TrainerTwinsLeaandpia1_Script::
	message DragonsDenB1F_TwinsLeaandpia1AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


DragonsDenB1F_TrainerTwinsLeaandpia2::
	trainerbattle_single TRAINER_TWINS_LEAANDPIA_1, DragonsDenB1F_TwinsLeaandpia2SeenText, DragonsDenB1F_TwinsLeaandpia2BeatenText
	goto DragonsDenB1F_TrainerTwinsLeaandpia2_Script



DragonsDenB1F_TrainerTwinsLeaandpia2_Script::
	message DragonsDenB1F_TwinsLeaandpia2AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


DragonsDenB1F_ClairScene::
	lockall
	clearflag FLAG_DRAGONS_DEN_CLAIR
	addobject 2
	message DragonsDenB1F_ClairText_Wait
	waitmessage
	delay 60
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	@ TODO: playmusic MUSIC_CLAIR
	applymovement 2, DragonsDenB1F_MovementDragonsDen_ClairWalksToYou
	waitmovement 0
	message DragonsDenB1F_ClairText_GiveDragonbreathDragonDen
	waitmessage
	waitbuttonpress
	additem ITEM_TM24_DRAGONBREATH, 1
	compare VAR_RESULT, FALSE
	goto_if_eq DragonsDenB1F_ClairScene_BagFull
	bufferitemname 0, ITEM_TM24_DRAGONBREATH
	message DragonsDenB1F_Text_ReceivedTM24
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	setvar VAR_0x8000, ITEM_TM24_DRAGONBREATH
	call Crystal_EventScript_ItemNotify
	setflag FLAG_GOT_TM24_DRAGONBREATH
	message DragonsDenB1F_ClairText_DescribeDragonbreathDragonDen
	waitmessage
	waitbuttonpress
	message DragonsDenB1F_ClairText_WhatsTheMatterDragonDen
	waitmessage
	waitbuttonpress
	closemessage
	goto DragonsDenB1F_ClairScene_FinishClair


DragonsDenB1F_MovementDragonsDen_ClairWalksToYou:
	walk_slow_right
	walk_slow_right
	walk_slow_right
	walk_slow_right
	step_end


DragonsDenB1F_ClairScene_BagFull::
	message DragonsDenB1F_ClairText_NoRoom
	waitmessage
	waitbuttonpress
	closemessage
	goto DragonsDenB1F_ClairScene_FinishClair




DragonsDenB1F_ClairScene_FinishClair::
	applymovement 2, DragonsDenB1F_MovementDragonsDen_ClairWalksAway
	waitmovement 0
	fadeoutbgm 0
	delay 60
	fadedefaultbgm
	removeobject 2
	setvar VAR_SCENE_DRAGONS_DEN_B1F, SCENE_DRAGONSDENB1F_NOOP
	releaseall
	end


DragonsDenB1F_MovementDragonsDen_ClairWalksAway:
	walk_slow_left
	walk_slow_left
	walk_slow_left
	walk_slow_left
	step_end
