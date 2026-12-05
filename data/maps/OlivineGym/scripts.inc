OlivineGym_MapScripts::
	.byte 0


OlivineGymJasmineScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_JASMINE, OlivineGymJasmineScript_FightDone
	message OlivineGym_Jasmine_SteelTypeIntro
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_JASMINE_JASMINE1, OlivineGym_Jasmine_BetterTrainer
	setflag FLAG_BEAT_JASMINE
	message OlivineGym_Text_ReceivedMineralBadge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	setflag FLAG_BADGE06_GET
	specialvar VAR_RESULT, Crystal_CountBadges
	call OlivineGymActivateRockets_Call
	goto OlivineGymJasmineScript_FightDone

OlivineGymJasmineScript_FightDone::
	goto_if_set FLAG_GOT_TM23_IRON_TAIL, OlivineGymJasmineScript_GotIronTail
	message OlivineGym_Jasmine_BadgeSpeech
	waitmessage
	waitbuttonpress
	giveitem ITEM_TM23_IRON_TAIL, 1
	compare VAR_RESULT, FALSE
	goto_if_eq OlivineGymJasmineScript_NoRoomForIronTail
	setflag FLAG_GOT_TM23_IRON_TAIL
	message OlivineGym_Jasmine_IronTailSpeech
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OlivineGym_Jasmine_SteelTypeIntro:
	.string "…Thank you for\n"
	.string "your help at the\l"
	.string "LIGHTHOUSE…\p"
	.string "But this is dif-\n"
	.string "ferent. Please\p"
	.string "allow me to intro-\n"
	.string "duce myself.\p"
	.string "I am JASMINE, a\n"
	.string "GYM LEADER. I use\l"
	.string "the steel-type.\p"
	.string "…Do you know about\n"
	.string "the steel-type?\p"
	.string "It's a type that\n"
	.string "was only recently\l"
	.string "discovered.\p"
	.string "…Um… May I begin?$"

OlivineGym_Jasmine_BetterTrainer:
	.string "…You are a better\n"
	.string "trainer than me,\p"
	.string "in both skill and\n"
	.string "kindness.\p"
	.string "In accordance with\n"
	.string "LEAGUE rules, I\p"
	.string "confer upon you\n"
	.string "this BADGE.$"

OlivineGym_Text_ReceivedMineralBadge:
	.string "{PLAYER} received\n"
	.string "MINERALBADGE.$"

OlivineGymActivateRockets_Call::
	compare VAR_RESULT, 7
	goto_if_eq OlivineGymActivateRockets_RadioTowerRockets_Call
	compare VAR_RESULT, 6
	goto_if_eq OlivineGymActivateRockets_GoldenrodRockets_Call
	return

OlivineGymJasmineScript_GotIronTail::
	message OlivineGym_Jasmine_GoodLuck
	waitmessage
	waitbuttonpress
	goto OlivineGymJasmineScript_NoRoomForIronTail

OlivineGym_Jasmine_BadgeSpeech:
	.string "MINERALBADGE\n"
	.string "raises POKéMON's\l"
	.string "DEFENSE.\p"
	.string "…Um… Please take\n"
	.string "this too…$"

OlivineGymJasmineScript_NoRoomForIronTail::
	closemessage
	releaseall
	end

OlivineGym_Jasmine_IronTailSpeech:
	.string "…You could use\n"
	.string "that TM to teach\l"
	.string "IRON TAIL.$"

OlivineGymActivateRockets_RadioTowerRockets_Call::
	goto Crystal_Std_RadioTowerRocketsScript_Call

OlivineGymActivateRockets_GoldenrodRockets_Call::
	goto Crystal_Std_GoldenrodRocketsScript_Call

OlivineGym_Jasmine_GoodLuck:
	.string "Um… I don't know\n"
	.string "how to say this,\l"
	.string "but good luck…$"

OlivineGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_JASMINE, OlivineGymGuideScript_OlivineGymGuideWinScript
	goto_if_unset FLAG_JASMINE_RETURNED_TO_GYM, OlivineGymGuideScript_OlivineGymGuidePreScript
	message OlivineGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OlivineGymGuideScript_OlivineGymGuideWinScript::
	message OlivineGymGuideWinText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OlivineGymGuideScript_OlivineGymGuidePreScript::
	message OlivineGymGuidePreText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OlivineGymGuideText:
	.string "JASMINE uses the\n"
	.string "newly discovered\l"
	.string "steel-type.\p"
	.string "I don't know very\n"
	.string "much about it.$"

OlivineGymGuideWinText:
	.string "That was awesome.\p"
	.string "The steel-type,\n"
	.string "huh?\p"
	.string "That was a close\n"
	.string "encounter of an\l"
	.string "unknown kind!$"

OlivineGymGuidePreText:
	.string "JASMINE, the GYM\n"
	.string "LEADER, is at the\l"
	.string "LIGHTHOUSE.\p"
	.string "She's been tending\n"
	.string "to a sick POKéMON.\p"
	.string "A strong trainer\n"
	.string "has to be compas-\l"
	.string "sionate.$"

OlivineGymStatue::
	lockall
	goto_if_set FLAG_BADGE06_GET, OlivineGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

OlivineGym_TrainerName_JASMINE1:
	.string "JASMINE$"

OlivineGymStatue_Beaten::
	bufferstring 1, OlivineGym_TrainerName_JASMINE1
	goto Crystal_Std_GymStatue2Script
