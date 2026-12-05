CianwoodGym_MapScripts::
	.byte 0


CianwoodGymChuckScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_CHUCK, CianwoodGymChuckScript_FightDone
	message CianwoodGym_ChuckIntroText1
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 1, DIR_EAST
	message CianwoodGym_ChuckIntroText2
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 6, CianwoodGymMovement_ChuckChucksBoulder
	waitmovement 0
	playse SE_M_STRENGTH
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 20
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	removeobject 6
	delay 60
	faceplayer
	message CianwoodGym_ChuckIntroText3
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_CHUCK, CianwoodGym_ChuckLossText
	setflag FLAG_BEAT_CHUCK
	message CianwoodGym_GetStormBadgeText
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	setflag FLAG_BADGE05_GET
	specialvar VAR_RESULT, Crystal_CountBadges
	call CianwoodGymActivateRockets_Call
	goto CianwoodGymChuckScript_FightDone

CianwoodGymChuckScript_FightDone::
	goto_if_set FLAG_GOT_TM01_DYNAMICPUNCH, CianwoodGymChuckScript_AlreadyGotTM
	settrainerflag TRAINER_BLACKBELT_YOSHI
	settrainerflag TRAINER_BLACKBELT_LAO
	settrainerflag TRAINER_BLACKBELT_NOB
	settrainerflag TRAINER_BLACKBELT_LUNG
	message CianwoodGym_ChuckExplainBadgeText
	waitmessage
	waitbuttonpress
	@ TODO: verbosegiveitem TM_DYNAMICPUNCH
	setvar VAR_RESULT, FALSE
	compare VAR_RESULT, FALSE
	goto_if_eq CianwoodGymChuckScript_BagFull
	setflag FLAG_GOT_TM01_DYNAMICPUNCH
	message CianwoodGym_ChuckExplainTMText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CianwoodGym_ChuckIntroText1:
	.string "WAHAHAH!\p"
	.string "So you've come\n"
	.string "this far!\p"
	.string "Let me tell you,\n"
	.string "I'm tough!\p"
	.string "My POKéMON will\n"
	.string "crush stones and\l"
	.string "shatter bones!\p"
	.string "Watch this!$"

CianwoodGym_ChuckIntroText2:
	.string "CHUCK: Urggh!\n"
	.string "…\p"
	.string "Oooarrgh!$"

CianwoodGymMovement_ChuckChucksBoulder:
	@ set_sliding: no walking animation in Crystal; Emerald walks normally
	walk_fast_left
	walk_fast_up
	jump_2_right
	@ remove_sliding: no walking animation in Crystal; Emerald walks normally
	step_end

CianwoodGym_ChuckIntroText3:
	.string "There! Scared now,\n"
	.string "are you?\p"
	.string "What?\n"
	.string "It has nothing to\p"
	.string "do with POKéMON?\n"
	.string "That's true!\p"
	.string "Come on. We shall\n"
	.string "do battle!$"

CianwoodGym_ChuckLossText:
	.string "Wha? Huh?\n"
	.string "I lost?\p"
	.string "How about that!\n"
	.string "You're worthy of\l"
	.string "STORMBADGE!$"

CianwoodGym_GetStormBadgeText:
	.string "{PLAYER} received\n"
	.string "STORMBADGE.$"

CianwoodGymActivateRockets_Call::
	compare VAR_RESULT, 7
	goto_if_eq CianwoodGymActivateRockets_RadioTowerRockets_Call
	compare VAR_RESULT, 6
	goto_if_eq CianwoodGymActivateRockets_GoldenrodRockets_Call
	return

CianwoodGymChuckScript_AlreadyGotTM::
	message CianwoodGym_ChuckAfterText
	waitmessage
	waitbuttonpress
	goto CianwoodGymChuckScript_BagFull

CianwoodGym_ChuckExplainBadgeText:
	.string "STORMBADGE makes\n"
	.string "all POKéMON up to\p"
	.string "L70 obey, even\n"
	.string "traded ones.\p"
	.string "It also lets your\n"
	.string "POKéMON use FLY\p"
	.string "when you're not in\n"
	.string "a battle.\p"
	.string "Here, take this\n"
	.string "too!$"

CianwoodGymChuckScript_BagFull::
	closemessage
	releaseall
	end

CianwoodGym_ChuckExplainTMText:
	.string "That is DYNAMIC-\n"
	.string "PUNCH.\p"
	.string "It doesn't always\n"
	.string "hit, but when it\p"
	.string "does, it causes\n"
	.string "confusion!$"

CianwoodGymActivateRockets_RadioTowerRockets_Call::
	goto Crystal_Std_RadioTowerRocketsScript_Call

CianwoodGymActivateRockets_GoldenrodRockets_Call::
	goto Crystal_Std_GoldenrodRocketsScript_Call

CianwoodGym_ChuckAfterText:
	.string "WAHAHAH! I enjoyed\n"
	.string "battling you!\p"
	.string "But a loss is a\n"
	.string "loss!\p"
	.string "From now on, I'm\n"
	.string "going to train 24\l"
	.string "hours a day!$"

CianwoodGym_TrainerBlackbeltYoshi::
	trainerbattle_single TRAINER_BLACKBELT_YOSHI, CianwoodGym_BlackbeltYoshiSeenText, CianwoodGym_BlackbeltYoshiBeatenText
	goto CianwoodGym_TrainerBlackbeltYoshi_Script

CianwoodGym_BlackbeltYoshiSeenText:
	.string "My POKéMON and I\n"
	.string "are bound togeth-\l"
	.string "er by friendship.\p"
	.string "Our bond will\n"
	.string "never be broken!$"

CianwoodGym_BlackbeltYoshiBeatenText:
	.string "This isn't real!$"

CianwoodGym_TrainerBlackbeltYoshi_Script::
	message CianwoodGym_BlackbeltYoshiAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CianwoodGym_BlackbeltYoshiAfterText:
	.string "You seem to have a\n"
	.string "strong bond with\l"
	.string "your POKéMON too!$"

CianwoodGym_TrainerBlackbeltLao::
	trainerbattle_single TRAINER_BLACKBELT_LAO, CianwoodGym_BlackbeltLaoSeenText, CianwoodGym_BlackbeltLaoBeatenText
	goto CianwoodGym_TrainerBlackbeltLao_Script

CianwoodGym_BlackbeltLaoSeenText:
	.string "We martial artists\n"
	.string "fear nothing!$"

CianwoodGym_BlackbeltLaoBeatenText:
	.string "That's shocking!$"

CianwoodGym_TrainerBlackbeltLao_Script::
	message CianwoodGym_BlackbeltLaoAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CianwoodGym_BlackbeltLaoAfterText:
	.string "Fighting POKéMON\n"
	.string "are afraid of psy-\l"
	.string "chics…$"

CianwoodGym_TrainerBlackbeltNob::
	trainerbattle_single TRAINER_BLACKBELT_NOB, CianwoodGym_BlackbeltNobSeenText, CianwoodGym_BlackbeltNobBeatenText
	goto CianwoodGym_TrainerBlackbeltNob_Script

CianwoodGym_BlackbeltNobSeenText:
	.string "Words are useless.\n"
	.string "Let your fists do\l"
	.string "the talking!$"

CianwoodGym_BlackbeltNobBeatenText:
	.string "…$"

CianwoodGym_TrainerBlackbeltNob_Script::
	message CianwoodGym_BlackbeltNobAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CianwoodGym_BlackbeltNobAfterText:
	.string "I lost! \n"
	.string "I'm speechless!$"

CianwoodGym_TrainerBlackbeltLung::
	trainerbattle_single TRAINER_BLACKBELT_LUNG, CianwoodGym_BlackbeltLungSeenText, CianwoodGym_BlackbeltLungBeatenText
	goto CianwoodGym_TrainerBlackbeltLung_Script

CianwoodGym_BlackbeltLungSeenText:
	.string "My raging fists\n"
	.string "will shatter your\l"
	.string "POKéMON!$"

CianwoodGym_BlackbeltLungBeatenText:
	.string "I got shattered!$"

CianwoodGym_TrainerBlackbeltLung_Script::
	message CianwoodGym_BlackbeltLungAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CianwoodGym_BlackbeltLungAfterText:
	.string "My POKéMON lost…\n"
	.string "My… my pride is\l"
	.string "shattered…$"

CianwoodGymBoulder::
	lock
	goto Crystal_Std_StrengthBoulderScript

CianwoodGymStatue::
	lockall
	goto_if_set FLAG_BADGE05_GET, CianwoodGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

CianwoodGym_TrainerName_CHUCK1:
	.string "CHUCK$"

CianwoodGymStatue_Beaten::
	bufferstring 1, CianwoodGym_TrainerName_CHUCK1
	goto Crystal_Std_GymStatue2Script
