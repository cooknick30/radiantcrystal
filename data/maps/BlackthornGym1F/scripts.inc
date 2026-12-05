BlackthornGym1F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, BlackthornGym1FBouldersCallback_Callback
	.byte 0


BlackthornGym1FBouldersCallback_Callback::
	goto_if_unset FLAG_BOULDER_IN_BLACKTHORN_GYM_1, BlackthornGym1FBouldersCallback_skip1_Callback
	setmetatile 8, 2, 686, TRUE
	setmetatile 9, 2, 647, FALSE
	setmetatile 8, 3, 694, FALSE
	setmetatile 9, 3, 647, FALSE
	goto BlackthornGym1FBouldersCallback_skip1_Callback

BlackthornGym1FBouldersCallback_skip1_Callback::
	goto_if_unset FLAG_BOULDER_IN_BLACKTHORN_GYM_2, BlackthornGym1FBouldersCallback_skip2_Callback
	setmetatile 2, 4, 662, TRUE
	setmetatile 3, 4, 647, FALSE
	setmetatile 2, 5, 694, FALSE
	setmetatile 3, 5, 660, TRUE
	goto BlackthornGym1FBouldersCallback_skip2_Callback

BlackthornGym1FBouldersCallback_skip2_Callback::
	goto_if_unset FLAG_BOULDER_IN_BLACKTHORN_GYM_3, BlackthornGym1FBouldersCallback_skip3_Callback
	setmetatile 8, 6, 686, TRUE
	setmetatile 9, 6, 647, FALSE
	setmetatile 8, 7, 694, FALSE
	setmetatile 9, 7, 647, FALSE
	goto BlackthornGym1FBouldersCallback_skip3_Callback

BlackthornGym1FBouldersCallback_skip3_Callback::
	end

BlackthornGym1F_BlackthornGymClairScript::
	lock
	faceplayer
	goto_if_set FLAG_BADGE08_GET, BlackthornGym1F_BlackthornGymClairScript_AlreadyGotBadge
	goto_if_set FLAG_BEAT_CLAIR, BlackthornGym1F_BlackthornGymClairScript_FightDone
	message BlackthornGym1F_ClairIntroText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_CLAIR, BlackthornGym1F_ClairWinText
	setflag FLAG_BEAT_CLAIR
	message BlackthornGym1F_ClairText_GoToDragonsDen
	waitmessage
	waitbuttonpress
	closemessage
	settrainerflag TRAINER_COOLTRAINER_M_PAUL
	settrainerflag TRAINER_COOLTRAINER_M_CODY
	settrainerflag TRAINER_COOLTRAINER_M_MIKE
	settrainerflag TRAINER_COOLTRAINER_F_FRAN
	settrainerflag TRAINER_COOLTRAINER_F_LOLA
	clearflag FLAG_MAHOGANY_MART_OWNERS
	setflag FLAG_BLACKTHORN_CITY_GRAMPS_BLOCKS_DRAGONS_DEN
	clearflag FLAG_BLACKTHORN_CITY_GRAMPS_NOT_BLOCKING_DRAGONS_DEN
	releaseall
	end

BlackthornGym1F_BlackthornGymClairScript_AlreadyGotBadge::
	goto_if_set FLAG_GOT_TM24_DRAGONBREATH, BlackthornGym1F_BlackthornGymClairScript_GotTM24
	message BlackthornGym1F_BlackthornGymClairText_YouKeptMeWaiting
	waitmessage
	waitbuttonpress
	@ TODO: giveitem TM_DRAGONBREATH
	setvar VAR_RESULT, FALSE
	compare VAR_RESULT, FALSE
	goto_if_eq BlackthornGym1F_BlackthornGymClairScript_BagFull
	@ TODO: getitemname STRING_BUFFER_3, TM_DRAGONBREATH
	message BlackthornGym1F_BlackthornGymText_ReceivedTM24
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	setflag FLAG_GOT_TM24_DRAGONBREATH
	message BlackthornGym1F_BlackthornGymClairText_DescribeTM24
	waitmessage
	waitbuttonpress
	goto BlackthornGym1F_BlackthornGymClairScript_GotTM24

BlackthornGym1F_BlackthornGymClairScript_FightDone::
	message BlackthornGym1F_ClairText_TooMuchToExpect
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BlackthornGym1F_ClairIntroText:
	.string "I am CLAIR.\p"
	.string "The world's best\n"
	.string "dragon master.\p"
	.string "I can hold my own\n"
	.string "against even the\p"
	.string "POKéMON LEAGUE's\n"
	.string "ELITE FOUR.\p"
	.string "Do you still want\n"
	.string "to take me on?\p"
	.string "…Fine.\n"
	.string "Let's do it!\p"
	.string "As a GYM LEADER,\n"
	.string "I will use my full\p"
	.string "power against any\n"
	.string "opponent!$"

BlackthornGym1F_ClairWinText:
	.string "I lost?\p"
	.string "I don't believe\n"
	.string "it. There must be\l"
	.string "some mistake…$"

BlackthornGym1F_ClairText_GoToDragonsDen:
	.string "I won't admit\n"
	.string "this.\p"
	.string "I may have lost,\n"
	.string "but you're still\p"
	.string "not ready for the\n"
	.string "POKéMON LEAGUE.\p"
	.string "I know. You should\n"
	.string "take the dragon\l"
	.string "user challenge.\p"
	.string "Behind this GYM is\n"
	.string "a place called\l"
	.string "DRAGON'S DEN.\p"
	.string "There is a small\n"
	.string "shrine at its\p"
	.string "center.\n"
	.string "Go there.\p"
	.string "If you can prove\n"
	.string "that you've lost\p"
	.string "your lazy ideals,\n"
	.string "I will recognize\p"
	.string "you as a trainer\n"
	.string "worthy of a GYM\l"
	.string "BADGE!$"

BlackthornGym1F_BlackthornGymClairScript_GotTM24::
	message BlackthornGym1F_BlackthornGymClairText_League
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BlackthornGym1F_BlackthornGymClairText_YouKeptMeWaiting:
	.string "You've kept me\n"
	.string "waiting!\p"
	.string "Here! Take this!$"

BlackthornGym1F_BlackthornGymClairScript_BagFull::
	message BlackthornGym1F_BlackthornGymClairText_BagFull
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BlackthornGym1F_BlackthornGymText_ReceivedTM24:
	.string "{PLAYER} received\n"
	.string "TM24.$"

BlackthornGym1F_BlackthornGymClairText_DescribeTM24:
	.string "That contains\n"
	.string "DRAGONBREATH.\p"
	.string "No, it doesn't\n"
	.string "have anything to\l"
	.string "do with my breath.\p"
	.string "If you don't want\n"
	.string "it, you don't have\l"
	.string "to take it.$"

BlackthornGym1F_ClairText_TooMuchToExpect:
	.string "What's the matter?\p"
	.string "Is it too much to\n"
	.string "expect of you?$"

BlackthornGym1F_BlackthornGymClairText_League:
	.string "What's the matter?\p"
	.string "Aren't you headed\n"
	.string "to the POKéMON\l"
	.string "LEAGUE?\p"
	.string "Don't you know\n"
	.string "where it is?\p"
	.string "From here, go to\n"
	.string "NEW BARK TOWN.\p"
	.string "Then SURF east.\n"
	.string "The route there is\l"
	.string "very tough.\p"
	.string "Don't you dare\n"
	.string "lose at the POKé-\l"
	.string "MON LEAGUE!\p"
	.string "If you do, I'll\n"
	.string "feel even worse\p"
	.string "about having lost\n"
	.string "to you!\p"
	.string "Give it every-\n"
	.string "thing you've got.$"

BlackthornGym1F_BlackthornGymClairText_BagFull:
	.string "What is this? You\n"
	.string "don't have room?$"

BlackthornGym1F_TrainerCooltrainermMike::
	trainerbattle_single TRAINER_COOLTRAINER_M_MIKE, BlackthornGym1F_CooltrainermMikeSeenText, BlackthornGym1F_CooltrainermMikeBeatenText
	goto BlackthornGym1F_TrainerCooltrainermMike_Script

BlackthornGym1F_CooltrainermMikeSeenText:
	.string "My chance of\n"
	.string "losing? Not even\l"
	.string "one percent!$"

BlackthornGym1F_CooltrainermMikeBeatenText:
	.string "That's odd.$"

BlackthornGym1F_TrainerCooltrainermMike_Script::
	message BlackthornGym1F_CooltrainermMikeAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BlackthornGym1F_CooltrainermMikeAfterBattleText:
	.string "I know my short-\n"
	.string "comings now.\p"
	.string "Thanks for showing\n"
	.string "me!$"

BlackthornGym1F_TrainerCooltrainermPaul::
	trainerbattle_single TRAINER_COOLTRAINER_M_PAUL, BlackthornGym1F_CooltrainermPaulSeenText, BlackthornGym1F_CooltrainermPaulBeatenText
	goto BlackthornGym1F_TrainerCooltrainermPaul_Script

BlackthornGym1F_CooltrainermPaulSeenText:
	.string "Your first battle\n"
	.string "against dragons?\p"
	.string "I'll show you how\n"
	.string "tough they are!$"

BlackthornGym1F_CooltrainermPaulBeatenText:
	.string "My dragon POKéMON\n"
	.string "lost?$"

BlackthornGym1F_TrainerCooltrainermPaul_Script::
	message BlackthornGym1F_CooltrainermPaulAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BlackthornGym1F_CooltrainermPaulAfterBattleText:
	.string "LANCE told you\n"
	.string "that he'd like to\p"
	.string "see you again?\n"
	.string "Not a chance!$"

BlackthornGym1F_TrainerCooltrainerfLola::
	trainerbattle_single TRAINER_COOLTRAINER_F_LOLA, BlackthornGym1F_CooltrainerfLolaSeenText, BlackthornGym1F_CooltrainerfLolaBeatenText
	goto BlackthornGym1F_TrainerCooltrainerfLola_Script

BlackthornGym1F_CooltrainerfLolaSeenText:
	.string "Dragons are sacred\n"
	.string "POKéMON.\p"
	.string "They are full of\n"
	.string "life energy.\p"
	.string "If you're not\n"
	.string "serious, you won't\p"
	.string "be able to beat\n"
	.string "them.$"

BlackthornGym1F_CooltrainerfLolaBeatenText:
	.string "Way to go!$"

BlackthornGym1F_TrainerCooltrainerfLola_Script::
	message BlackthornGym1F_CooltrainerfLolaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BlackthornGym1F_CooltrainerfLolaAfterBattleText:
	.string "Dragons are weak\n"
	.string "against dragon-\l"
	.string "type moves.$"

BlackthornGym1F_BlackthornGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_CLAIR, BlackthornGym1F_BlackthornGymGuideScript_BlackthornGymGuideWinScript
	message BlackthornGym1F_BlackthornGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BlackthornGym1F_BlackthornGymGuideScript_BlackthornGymGuideWinScript::
	message BlackthornGym1F_BlackthornGymGuideWinText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BlackthornGym1F_BlackthornGymGuideText:
	.string "Yo! CHAMP in\n"
	.string "making!\p"
	.string "It's been a long\n"
	.string "journey, but we\p"
	.string "are almost done!\n"
	.string "Count on me!\p"
	.string "CLAIR uses the\n"
	.string "mythical and sac-\l"
	.string "red dragon-type\l"
	.string "POKéMON.\p"
	.string "You can't damage\n"
	.string "them very easily.\p"
	.string "But you know,\n"
	.string "they're supposed\p"
	.string "to be weak against\n"
	.string "ice-type moves.$"

BlackthornGym1F_BlackthornGymGuideWinText:
	.string "You were great to\n"
	.string "beat CLAIR!\p"
	.string "All that's left is\n"
	.string "the POKéMON LEAGUE\l"
	.string "challenge.\p"
	.string "You're on the way\n"
	.string "to becoming the\l"
	.string "POKéMON CHAMPION!$"

BlackthornGym1F_BlackthornGymStatue::
	lockall
	goto_if_set FLAG_BADGE08_GET, BlackthornGym1F_BlackthornGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

BlackthornGym1F_TrainerName_CLAIR1:
	.string "CLAIR$"

BlackthornGym1F_BlackthornGymStatue_Beaten::
	bufferstring 1, BlackthornGym1F_TrainerName_CLAIR1
	goto Crystal_Std_GymStatue2Script
