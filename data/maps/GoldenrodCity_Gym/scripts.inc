GoldenrodCity_Gym_MapScripts::
	.byte 0


GoldenrodGymWhitneyScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_WHITNEY, GoldenrodGymWhitneyScript_FightDone
	message GoldenrodGym_WhitneyBeforeText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_WHITNEY, GoldenrodGym_WhitneyShouldntBeSoSeriousText
	setflag FLAG_BEAT_WHITNEY
	setflag FLAG_MADE_WHITNEY_CRY
	setvar VAR_SCENE_GOLDENROD_GYM, SCENE_GOLDENRODGYM_WHITNEY_STOPS_CRYING
	settrainerflag TRAINER_VICTORIA
	settrainerflag TRAINER_SAMANTHA
	settrainerflag TRAINER_CARRIE
	settrainerflag TRAINER_BRIDGET
	goto GoldenrodGymWhitneyScript_FightDone

GoldenrodGymWhitneyScript_FightDone::
	goto_if_unset FLAG_MADE_WHITNEY_CRY, GoldenrodGymWhitneyScript_StoppedCrying
	message GoldenrodGym_WhitneyYouMeanieText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodGym_WhitneyBeforeText:
	.string "Hi! I'm WHITNEY!\p"
	.string "Everyone was into\n"
	.string "POKéMON, so I got\l"
	.string "into it too!\p"
	.string "POKéMON are\n"
	.string "super-cute!\p"
	.string "You want to bat-\n"
	.string "tle? I'm warning\l"
	.string "you--I'm good!$"

GoldenrodGym_WhitneyShouldntBeSoSeriousText:
	.string "Sob…\p"
	.string "…Waaaaaaah!\n"
	.string "You're mean!\p"
	.string "You shouldn't be\n"
	.string "so serious! You…\l"
	.string "you child, you!$"

GoldenrodGymWhitneyScript_StoppedCrying::
	goto_if_set FLAG_GOT_TM45_ATTRACT, GoldenrodGymWhitneyScript_GotAttract
	goto_if_set FLAG_BADGE03_GET, GoldenrodGymWhitneyScript_GotPlainBadge
	message GoldenrodGym_WhitneyWhatDoYouWantText
	waitmessage
	waitbuttonpress
	waitse
	message GoldenrodGym_PlayerReceivedPlainBadgeText
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	setflag FLAG_BADGE03_GET
	specialvar VAR_RESULT, Crystal_CountBadges
	call GoldenrodGymActivateRockets_Call
	goto GoldenrodGymWhitneyScript_GotPlainBadge

GoldenrodGym_WhitneyYouMeanieText:
	.string "Waaaaah!\p"
	.string "Waaaaah!\p"
	.string "…Snivel, hic…\n"
	.string "…You meanie!$"

GoldenrodGymWhitneyScript_GotAttract::
	message GoldenrodGym_WhitneyGoodCryText
	waitmessage
	waitbuttonpress
	goto GoldenrodGymWhitneyScript_NoRoomForAttract

GoldenrodGymWhitneyScript_GotPlainBadge::
	message GoldenrodGym_WhitneyPlainBadgeText
	waitmessage
	waitbuttonpress
	giveitem ITEM_TM45_ATTRACT, 1
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodGymWhitneyScript_NoRoomForAttract
	setflag FLAG_GOT_TM45_ATTRACT
	message GoldenrodGym_WhitneyAttractText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodGym_WhitneyWhatDoYouWantText:
	.string "…Sniff…\p"
	.string "What? What do you\n"
	.string "want? A BADGE?\p"
	.string "Oh, right.\n"
	.string "I forgot. Here's\l"
	.string "PLAINBADGE.$"

GoldenrodGym_PlayerReceivedPlainBadgeText:
	.string "{PLAYER} received\n"
	.string "PLAINBADGE.$"

GoldenrodGymActivateRockets_Call::
	compare VAR_RESULT, 7
	goto_if_eq GoldenrodGymActivateRockets_RadioTowerRockets_Call
	compare VAR_RESULT, 6
	goto_if_eq GoldenrodGymActivateRockets_GoldenrodRockets_Call
	return

GoldenrodGym_WhitneyGoodCryText:
	.string "Ah, that was a\n"
	.string "good cry!\p"
	.string "Come for a visit\n"
	.string "again! Bye-bye!$"

GoldenrodGymWhitneyScript_NoRoomForAttract::
	closemessage
	releaseall
	end

GoldenrodGym_WhitneyPlainBadgeText:
	.string "PLAINBADGE lets\n"
	.string "your POKéMON use\p"
	.string "STRENGTH outside\n"
	.string "of battle.\p"
	.string "It also boosts\n"
	.string "your POKéMON's\l"
	.string "SPEED.\p"
	.string "Oh, you can have\n"
	.string "this too!$"

GoldenrodGym_WhitneyAttractText:
	.string "It's ATTRACT!\n"
	.string "It makes full use\p"
	.string "of a POKéMON's\n"
	.string "charm.\p"
	.string "Isn't it just per-\n"
	.string "fect for a cutie\l"
	.string "like me?$"

GoldenrodGymActivateRockets_RadioTowerRockets_Call::
	goto Crystal_Std_RadioTowerRocketsScript_Call

GoldenrodGymActivateRockets_GoldenrodRockets_Call::
	goto Crystal_Std_GoldenrodRocketsScript_Call

GoldenrodGym_TrainerLassCarrie::
	trainerbattle_single TRAINER_CARRIE, GoldenrodGym_LassCarrieSeenText, GoldenrodGym_LassCarrieBeatenText
	goto GoldenrodGym_TrainerLassCarrie_Script

GoldenrodGym_LassCarrieSeenText:
	.string "Don't let my\n"
	.string "POKéMON's cute\p"
	.string "looks fool you.\n"
	.string "They can whip you!$"

GoldenrodGym_LassCarrieBeatenText:
	.string "Darn… I thought\n"
	.string "you were weak…$"

GoldenrodGym_TrainerLassCarrie_Script::
	message GoldenrodGym_LassCarrieAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodGym_LassCarrieAfterBattleText:
	.string "Do my POKéMON\n"
	.string "think I'm cute?$"

GoldenrodGym_TrainerLassBridget::
	trainerbattle_single TRAINER_BRIDGET, GoldenrodGym_LassBridgetSeenText, GoldenrodGym_LassBridgetBeatenText
	goto GoldenrodGym_TrainerLassBridget_Script

GoldenrodGym_LassBridgetSeenText:
	.string "I like cute POKé-\n"
	.string "MON better than\l"
	.string "strong POKéMON.\p"
	.string "But I have strong\n"
	.string "and cute POKéMON!$"

GoldenrodGym_LassBridgetBeatenText:
	.string "Oh, no, no, no!$"

GoldenrodGym_TrainerLassBridget_Script::
	message GoldenrodGym_LassBridgetAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodGym_LassBridgetAfterBattleText:
	.string "I'm trying to beat\n"
	.string "WHITNEY, but…\l"
	.string "It's depressing.\p"
	.string "I'm okay! If I\n"
	.string "lose, I'll just\p"
	.string "try harder next\n"
	.string "time!$"

GoldenrodGym_TrainerBeautyVictoria::
	trainerbattle_single TRAINER_VICTORIA, GoldenrodGym_BeautyVictoriaSeenText, GoldenrodGym_BeautyVictoriaBeatenText
	goto GoldenrodGym_TrainerBeautyVictoria_Script

GoldenrodGym_BeautyVictoriaSeenText:
	.string "Oh, you are a cute\n"
	.string "little trainer! \p"
	.string "I like you, but I\n"
	.string "won't hold back!$"

GoldenrodGym_BeautyVictoriaBeatenText:
	.string "Let's see… Oops,\n"
	.string "it's over?$"

GoldenrodGym_TrainerBeautyVictoria_Script::
	message GoldenrodGym_BeautyVictoriaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodGym_BeautyVictoriaAfterBattleText:
	.string "Wow, you must be\n"
	.string "good to beat me!\l"
	.string "Keep it up!$"

GoldenrodGym_TrainerBeautySamantha::
	trainerbattle_single TRAINER_SAMANTHA, GoldenrodGym_BeautySamanthaSeenText, GoldenrodGym_BeautySamanthaBeatenText
	goto GoldenrodGym_TrainerBeautySamantha_Script

GoldenrodGym_BeautySamanthaSeenText:
	.string "Give it your best\n"
	.string "shot, or I'll take\l"
	.string "you down!$"

GoldenrodGym_BeautySamanthaBeatenText:
	.string "No! Oh, MEOWTH,\n"
	.string "I'm so sorry!$"

GoldenrodGym_TrainerBeautySamantha_Script::
	message GoldenrodGym_BeautySamanthaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodGym_BeautySamanthaAfterBattleText:
	.string "I taught MEOWTH\n"
	.string "moves for taking\l"
	.string "on any type…$"

GoldenrodGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_WHITNEY, GoldenrodGymGuideScript_GoldenrodGymGuideWinScript
	message GoldenrodGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodGymGuideScript_GoldenrodGymGuideWinScript::
	message GoldenrodGymGuideWinText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodGymGuideText:
	.string "Yo! CHAMP in\n"
	.string "making!\p"
	.string "This GYM is home\n"
	.string "to normal-type\l"
	.string "POKéMON trainers.\p"
	.string "I recommend you\n"
	.string "use fighting-type\l"
	.string "POKéMON.$"

GoldenrodGymGuideWinText:
	.string "You won? Great! I\n"
	.string "was busy admiring\l"
	.string "the ladies here.$"

GoldenrodGym_WhitneyCriesScript::
	lockall
	applymovement 3, Crystal_Movement_EmoteShock
	waitmovement 0
	applymovement 3, GoldenrodGym_BridgetWalksUpMovement
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	message GoldenrodGym_BridgetWhitneyCriesText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 3, GoldenrodGym_BridgetWalksAwayMovement
	waitmovement 0
	setvar VAR_SCENE_GOLDENROD_GYM, SCENE_GOLDENRODGYM_NOOP
	clearflag FLAG_MADE_WHITNEY_CRY
	releaseall
	end

GoldenrodGym_BridgetWalksUpMovement:
	walk_left
	face_up
	step_end

GoldenrodGym_BridgetWhitneyCriesText:
	.string "Oh, no. You made\n"
	.string "WHITNEY cry.\p"
	.string "It's OK. She'll\n"
	.string "stop soon. She\p"
	.string "always cries when\n"
	.string "she loses.$"

GoldenrodGym_BridgetWalksAwayMovement:
	walk_right
	face_left
	step_end

GoldenrodGymStatue::
	lockall
	goto_if_set FLAG_BADGE03_GET, GoldenrodGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

GoldenrodGym_TrainerName_WHITNEY1:
	.string "WHITNEY$"

GoldenrodGymStatue_Beaten::
	bufferstring 1, GoldenrodGym_TrainerName_WHITNEY1
	goto Crystal_Std_GymStatue2Script
