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
	msgbox DragonShrineSignpost_Text_0, MSGBOX_SIGN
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

DragonsDenB1F_Text_FoundDragonFang:
	.string "{PLAYER} found\n"
	.string "{STR_VAR_1}!$"

DragonsDenB1F_Text_NoRoomForDragonFang:
	.string "But {PLAYER} can't\n"
	.string "carry any more\l"
	.string "items.$"

DragonsDenB1F_ObjectEvent::
	lock
	faceplayer
	message DragonsDenB1F_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

DragonsDenB1F_ObjectEventText:
	.string "Object event$"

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

DragonsDenB1F_RivalText_Training1:
	.string "…\n"
	.string "What? {PLAYER}?\p"
	.string "…No, I won't\n"
	.string "battle you now…\p"
	.string "My POKéMON aren't\n"
	.string "ready to beat you.\p"
	.string "I can't push them\n"
	.string "too hard now.\p"
	.string "I have to be dis-\n"
	.string "ciplined to become\p"
	.string "the greatest POKé-\n"
	.string "MON trainer…$"

DragonsDenB1F_RivalText_Training2:
	.string "…\p"
	.string "Whew…\p"
	.string "Learn to stay out\n"
	.string "of my way…$"

DragonsDenB1F_TrainerCooltrainermDarin::
	trainerbattle_single TRAINER_COOLTRAINER_M_DARIN, DragonsDenB1F_CooltrainermDarinSeenText, DragonsDenB1F_CooltrainermDarinBeatenText
	goto DragonsDenB1F_TrainerCooltrainermDarin_Script

DragonsDenB1F_CooltrainermDarinSeenText:
	.string "You! How dare you\n"
	.string "enter uninvited!$"

DragonsDenB1F_CooltrainermDarinBeatenText:
	.string "S-strong!$"

DragonsDenB1F_TrainerCooltrainermDarin_Script::
	message DragonsDenB1F_CooltrainermDarinAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

DragonsDenB1F_CooltrainermDarinAfterBattleText:
	.string "The SHRINE ahead\n"
	.string "is home to the\p"
	.string "MASTER of our\n"
	.string "dragon-user clan.\p"
	.string "You're not allowed\n"
	.string "to just go in!$"

DragonsDenB1F_TrainerCooltrainerfCara::
	trainerbattle_single TRAINER_COOLTRAINER_F_CARA, DragonsDenB1F_CooltrainerfCaraSeenText, DragonsDenB1F_CooltrainerfCaraBeatenText
	goto DragonsDenB1F_TrainerCooltrainerfCara_Script

DragonsDenB1F_CooltrainerfCaraSeenText:
	.string "You shouldn't be\n"
	.string "in here!$"

DragonsDenB1F_CooltrainerfCaraBeatenText:
	.string "Oh yikes, I lost!$"

DragonsDenB1F_TrainerCooltrainerfCara_Script::
	message DragonsDenB1F_CooltrainerfCaraAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

DragonsDenB1F_CooltrainerfCaraAfterBattleText:
	.string "Soon I'm going to\n"
	.string "get permission\p"
	.string "from our MASTER to\n"
	.string "use dragons.\p"
	.string "When I do, I'm\n"
	.string "going to become an\p"
	.string "admirable dragon\n"
	.string "trainer and gain\p"
	.string "our MASTER's\n"
	.string "approval.$"

DragonsDenB1F_TrainerTwinsLeaandpia1::
	trainerbattle_single TRAINER_TWINS_LEAANDPIA_1, DragonsDenB1F_TwinsLeaandpia1SeenText, DragonsDenB1F_TwinsLeaandpia1BeatenText
	goto DragonsDenB1F_TrainerTwinsLeaandpia1_Script

DragonsDenB1F_TwinsLeaandpia1SeenText:
	.string "It's a stranger we\n"
	.string "don't know.$"

DragonsDenB1F_TwinsLeaandpia1BeatenText:
	.string "Ouchies.$"

DragonsDenB1F_TrainerTwinsLeaandpia1_Script::
	message DragonsDenB1F_TwinsLeaandpia1AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

DragonsDenB1F_TwinsLeaandpia1AfterBattleText:
	.string "It was like having\n"
	.string "to battle LANCE.$"

DragonsDenB1F_TrainerTwinsLeaandpia2::
	trainerbattle_single TRAINER_TWINS_LEAANDPIA_1, DragonsDenB1F_TwinsLeaandpia2SeenText, DragonsDenB1F_TwinsLeaandpia2BeatenText
	goto DragonsDenB1F_TrainerTwinsLeaandpia2_Script

DragonsDenB1F_TwinsLeaandpia2SeenText:
	.string "Who are you?$"

DragonsDenB1F_TwinsLeaandpia2BeatenText:
	.string "Meanie.$"

DragonsDenB1F_TrainerTwinsLeaandpia2_Script::
	message DragonsDenB1F_TwinsLeaandpia2AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

DragonsDenB1F_TwinsLeaandpia2AfterBattleText:
	.string "We'll tell on you.\p"
	.string "MASTER will be\n"
	.string "angry with you.$"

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
	@ TODO: giveitem TM_DRAGONBREATH
	setvar VAR_RESULT, FALSE
	compare VAR_RESULT, FALSE
	goto_if_eq DragonsDenB1F_ClairScene_BagFull
	@ TODO: getitemname STRING_BUFFER_3, TM_DRAGONBREATH
	message DragonsDenB1F_Text_ReceivedTM24
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	setflag FLAG_GOT_TM24_DRAGONBREATH
	message DragonsDenB1F_ClairText_DescribeDragonbreathDragonDen
	waitmessage
	waitbuttonpress
	message DragonsDenB1F_ClairText_WhatsTheMatterDragonDen
	waitmessage
	waitbuttonpress
	closemessage
	goto DragonsDenB1F_ClairScene_FinishClair

DragonsDenB1F_ClairText_Wait:
	.string "Wait!$"

DragonsDenB1F_MovementDragonsDen_ClairWalksToYou:
	walk_slow_right
	walk_slow_right
	walk_slow_right
	walk_slow_right
	step_end

DragonsDenB1F_ClairText_GiveDragonbreathDragonDen:
	.string "CLAIR: I'm sorry\n"
	.string "about this.\p"
	.string "Here, take this as\n"
	.string "my apology.$"

DragonsDenB1F_ClairScene_BagFull::
	message DragonsDenB1F_ClairText_NoRoom
	waitmessage
	waitbuttonpress
	closemessage
	goto DragonsDenB1F_ClairScene_FinishClair

DragonsDenB1F_Text_ReceivedTM24:
	.string "{PLAYER} received\n"
	.string "TM24.$"

DragonsDenB1F_ClairText_DescribeDragonbreathDragonDen:
	.string "That contains\n"
	.string "DRAGONBREATH.\p"
	.string "No, it doesn't\n"
	.string "have anything to\l"
	.string "do with my breath.\p"
	.string "If you don't want\n"
	.string "it, you don't have\l"
	.string "to take it.$"

DragonsDenB1F_ClairText_WhatsTheMatterDragonDen:
	.string "CLAIR: What's the\n"
	.string "matter? Aren't you\p"
	.string "going on to the\n"
	.string "POKéMON LEAGUE?\p"
	.string "Do you know how to\n"
	.string "get there?\p"
	.string "From here, go to\n"
	.string "NEW BARK TOWN.\p"
	.string "Then SURF east to\n"
	.string "POKéMON LEAGUE.\p"
	.string "The route there is\n"
	.string "very tough.\p"
	.string "Don't you dare\n"
	.string "lose at the POKé-\l"
	.string "MON LEAGUE!\p"
	.string "If you do, I'll\n"
	.string "feel even worse\p"
	.string "about having lost\n"
	.string "to you!\p"
	.string "Give it everything\n"
	.string "you've got.$"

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

DragonsDenB1F_ClairText_NoRoom:
	.string "Oh? You don't have\n"
	.string "any room for this.\p"
	.string "I'm going back to\n"
	.string "the GYM, so make\p"
	.string "room, then come\n"
	.string "see me there.$"

DragonsDenB1F_MovementDragonsDen_ClairWalksAway:
	walk_slow_left
	walk_slow_left
	walk_slow_left
	walk_slow_left
	step_end

DragonShrineSignpost_Text_0:
	.string "DRAGON SHRINE\p"
	.string "A shrine honoring\n"
	.string "the dragon POKéMON\p"
	.string "said to have lived\n"
	.string "in DRAGON'S DEN.$"
