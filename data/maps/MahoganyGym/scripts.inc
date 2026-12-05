MahoganyGym_MapScripts::
	.byte 0


MahoganyGymPryceScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_PRYCE, MahoganyGymPryceScript_FightDone
	message MahoganyGym_PryceText_Intro
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_PRYCE, MahoganyGym_PryceText_Impressed
	setflag FLAG_BEAT_PRYCE
	message MahoganyGym_Text_ReceivedGlacierBadge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	setflag FLAG_BADGE07_GET
	specialvar VAR_RESULT, Crystal_CountBadges
	call MahoganyGymActivateRockets_Call
	goto MahoganyGymPryceScript_FightDone

MahoganyGymPryceScript_FightDone::
	goto_if_set FLAG_GOT_TM16_ICY_WIND, MahoganyGym_PryceScript_Defeat
	settrainerflag TRAINER_SKIER_ROXANNE
	settrainerflag TRAINER_SKIER_CLARISSA
	settrainerflag TRAINER_BOARDER_RONALD
	settrainerflag TRAINER_BOARDER_BRAD
	settrainerflag TRAINER_BOARDER_DOUGLAS
	message MahoganyGym_PryceText_GlacierBadgeSpeech
	waitmessage
	waitbuttonpress
	@ TODO: verbosegiveitem TM_ICY_WIND
	setvar VAR_RESULT, FALSE
	compare VAR_RESULT, FALSE
	goto_if_eq MahoganyGym_NoRoomForIcyWind
	setflag FLAG_GOT_TM16_ICY_WIND
	message MahoganyGym_PryceText_IcyWindSpeech
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

MahoganyGym_PryceText_Intro:
	.string "POKéMON have many\n"
	.string "experiences in\p"
	.string "their lives, just \n"
	.string "like we do. \p"
	.string "I, too, have seen\n"
	.string "and suffered much\l"
	.string "in my life.\p"
	.string "Since I am your\n"
	.string "elder, let me show\l"
	.string "you what I mean.\p"
	.string "I have been with\n"
	.string "POKéMON since\p"
	.string "before you were\n"
	.string "born.\p"
	.string "I do not lose\n"
	.string "easily.\p"
	.string "I, PRYCE--the\n"
	.string "winter trainer--\p"
	.string "shall demonstrate\n"
	.string "my power!$"

MahoganyGym_PryceText_Impressed:
	.string "Ah, I am impressed\n"
	.string "by your prowess.\p"
	.string "With your strong\n"
	.string "will, I know you\p"
	.string "will overcome all\n"
	.string "life's obstacles.\p"
	.string "You are worthy of\n"
	.string "this BADGE!$"

MahoganyGym_Text_ReceivedGlacierBadge:
	.string "{PLAYER} received\n"
	.string "GLACIERBADGE.$"

MahoganyGymActivateRockets_Call::
	compare VAR_RESULT, 7
	goto_if_eq MahoganyGymActivateRockets_RadioTowerRockets_Call
	compare VAR_RESULT, 6
	goto_if_eq MahoganyGymActivateRockets_GoldenrodRockets_Call
	return

MahoganyGym_PryceScript_Defeat::
	message MahoganyGym_PryceText_CherishYourPokemon
	waitmessage
	waitbuttonpress
	goto MahoganyGym_NoRoomForIcyWind

MahoganyGym_PryceText_GlacierBadgeSpeech:
	.string "That BADGE will\n"
	.string "raise the SPECIAL\l"
	.string "stats of POKéMON.\p"
	.string "It also lets your\n"
	.string "POKéMON use WHIRL-\l"
	.string "POOL to get across\l"
	.string "real whirlpools.\p"
	.string "And this… This is\n"
	.string "a gift from me!$"

MahoganyGym_NoRoomForIcyWind::
	closemessage
	releaseall
	end

MahoganyGym_PryceText_IcyWindSpeech:
	.string "That TM contains\n"
	.string "ICY WIND.\p"
	.string "It inflicts damage\n"
	.string "and lowers speed.\p"
	.string "It demonstrates\n"
	.string "the harshness of\l"
	.string "winter.$"

MahoganyGymActivateRockets_RadioTowerRockets_Call::
	goto Crystal_Std_RadioTowerRocketsScript_Call

MahoganyGymActivateRockets_GoldenrodRockets_Call::
	goto Crystal_Std_GoldenrodRocketsScript_Call

MahoganyGym_PryceText_CherishYourPokemon:
	.string "When the ice and\n"
	.string "snow melt, spring\l"
	.string "arrives.\p"
	.string "You and your POKé-\n"
	.string "MON will be to-\p"
	.string "gether for many\n"
	.string "years to come.\p"
	.string "Cherish your time\n"
	.string "together!$"

MahoganyGym_TrainerSkierRoxanne::
	trainerbattle_single TRAINER_SKIER_ROXANNE, MahoganyGym_SkierRoxanneSeenText, MahoganyGym_SkierRoxanneBeatenText
	goto MahoganyGym_TrainerSkierRoxanne_Script

MahoganyGym_SkierRoxanneSeenText:
	.string "To get to PRYCE,\n"
	.string "our GYM LEADER,\p"
	.string "you need to think\n"
	.string "before you skate.$"

MahoganyGym_SkierRoxanneBeatenText:
	.string "I wouldn't lose to\n"
	.string "you in skiing!$"

MahoganyGym_TrainerSkierRoxanne_Script::
	message MahoganyGym_SkierRoxanneAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

MahoganyGym_SkierRoxanneAfterBattleText:
	.string "If you don't skate\n"
	.string "with precision,\p"
	.string "you won't get far\n"
	.string "in this GYM.$"

MahoganyGym_TrainerBoarderRonald::
	trainerbattle_single TRAINER_BOARDER_RONALD, MahoganyGym_BoarderRonaldSeenText, MahoganyGym_BoarderRonaldBeatenText
	goto MahoganyGym_TrainerBoarderRonald_Script

MahoganyGym_BoarderRonaldSeenText:
	.string "I'll freeze your\n"
	.string "POKéMON, so you\l"
	.string "can't do a thing!$"

MahoganyGym_BoarderRonaldBeatenText:
	.string "Darn. I couldn't\n"
	.string "do a thing.$"

MahoganyGym_TrainerBoarderRonald_Script::
	message MahoganyGym_BoarderRonaldAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

MahoganyGym_BoarderRonaldAfterBattleText:
	.string "I think there's a\n"
	.string "move a POKéMON\p"
	.string "can use while it's\n"
	.string "frozen.$"

MahoganyGym_TrainerSkierClarissa::
	trainerbattle_single TRAINER_SKIER_CLARISSA, MahoganyGym_SkierClarissaSeenText, MahoganyGym_SkierClarissaBeatenText
	goto MahoganyGym_TrainerSkierClarissa_Script

MahoganyGym_SkierClarissaSeenText:
	.string "Check out my\n"
	.string "parallel turn!$"

MahoganyGym_SkierClarissaBeatenText:
	.string "No! You made me\n"
	.string "wipe out!$"

MahoganyGym_TrainerSkierClarissa_Script::
	message MahoganyGym_SkierClarissaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

MahoganyGym_SkierClarissaAfterBattleText:
	.string "I shouldn't have\n"
	.string "been bragging\l"
	.string "about my skiing…$"

MahoganyGym_TrainerBoarderBrad::
	trainerbattle_single TRAINER_BOARDER_BRAD, MahoganyGym_BoarderBradSeenText, MahoganyGym_BoarderBradBeatenText
	goto MahoganyGym_TrainerBoarderBrad_Script

MahoganyGym_BoarderBradSeenText:
	.string "This GYM has a\n"
	.string "slippery floor.\p"
	.string "It's fun, isn't\n"
	.string "it?\p"
	.string "But hey--we're\n"
	.string "not playing games\l"
	.string "here!$"

MahoganyGym_BoarderBradBeatenText:
	.string "Do you see how\n"
	.string "serious we are?$"

MahoganyGym_TrainerBoarderBrad_Script::
	message MahoganyGym_BoarderBradAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

MahoganyGym_BoarderBradAfterBattleText:
	.string "This GYM is great.\n"
	.string "I love boarding\l"
	.string "with my POKéMON!$"

MahoganyGym_TrainerBoarderDouglas::
	trainerbattle_single TRAINER_BOARDER_DOUGLAS, MahoganyGym_BoarderDouglasSeenText, MahoganyGym_BoarderDouglasBeatenText
	goto MahoganyGym_TrainerBoarderDouglas_Script

MahoganyGym_BoarderDouglasSeenText:
	.string "I know PRYCE's\n"
	.string "secret.$"

MahoganyGym_BoarderDouglasBeatenText:
	.string "OK. I'll tell you\n"
	.string "PRYCE's secret.$"

MahoganyGym_TrainerBoarderDouglas_Script::
	message MahoganyGym_BoarderDouglasAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

MahoganyGym_BoarderDouglasAfterBattleText:
	.string "The secret behind\n"
	.string "PRYCE's power…\p"
	.string "He meditates under\n"
	.string "a waterfall daily\p"
	.string "to strengthen his\n"
	.string "mind and body.$"

MahoganyGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_PRYCE, MahoganyGymGuideScript_MahoganyGymGuideWinScript
	message MahoganyGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

MahoganyGymGuideScript_MahoganyGymGuideWinScript::
	message MahoganyGymGuideWinText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

MahoganyGymGuideText:
	.string "PRYCE is a veteran\n"
	.string "who has trained\p"
	.string "POKéMON for some\n"
	.string "50 years.\p"
	.string "He's said to be\n"
	.string "good at freezing\p"
	.string "opponents with\n"
	.string "ice-type moves.\p"
	.string "That means you\n"
	.string "should melt him\p"
	.string "with your burning\n"
	.string "ambition!$"

MahoganyGymGuideWinText:
	.string "PRYCE is some-\n"
	.string "thing, but you're\l"
	.string "something else!\p"
	.string "That was a hot\n"
	.string "battle that\p"
	.string "bridged the gen-\n"
	.string "eration gap!$"

MahoganyGymStatue::
	lockall
	goto_if_set FLAG_BADGE07_GET, MahoganyGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

MahoganyGym_TrainerName_PRYCE1:
	.string "PRYCE$"

MahoganyGymStatue_Beaten::
	bufferstring 1, MahoganyGym_TrainerName_PRYCE1
	goto Crystal_Std_GymStatue2Script
