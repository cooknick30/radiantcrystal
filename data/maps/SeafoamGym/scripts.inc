SeafoamGym_MapScripts::
	.byte 0


SeafoamGymBlaineScript::
	lock
	faceplayer
	goto_if_set FLAG_ENGINE_VOLCANOBADGE, SeafoamGymBlaineScript_FightDone
	message SeafoamGym_BlaineIntroText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_BLAINE, SeafoamGym_BlaineWinLossText
	goto_if_set FLAG_ENGINE_VOLCANOBADGE, SeafoamGymBlaineScript_ReturnAfterBattle
	clearflag FLAG_SEAFOAM_GYM_GYM_GUIDE
	addobject 2
	goto SeafoamGymBlaineScript_ReturnAfterBattle

SeafoamGymBlaineScript_FightDone::
	message SeafoamGym_BlaineFightDoneText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SeafoamGym_BlaineIntroText:
	.string "BLAINE: Waaah!\p"
	.string "My GYM in CINNABAR\n"
	.string "burned down.\p"
	.string "My fire-breathing\n"
	.string "POKéMON and I are\p"
	.string "homeless because\n"
	.string "of the volcano.\p"
	.string "Waaah!\p"
	.string "But I'm back in\n"
	.string "business as a GYM\p"
	.string "LEADER here in\n"
	.string "this cave.\p"
	.string "If you can beat\n"
	.string "me, I'll give you\l"
	.string "a BADGE.\p"
	.string "Ha! You'd better\n"
	.string "have BURN HEAL!$"

SeafoamGym_BlaineWinLossText:
	.string "BLAINE: Awesome.\n"
	.string "I've burned out…\p"
	.string "You've earned\n"
	.string "VOLCANOBADGE!$"

SeafoamGymBlaineScript_ReturnAfterBattle::
	setflag FLAG_BEAT_BLAINE
	message SeafoamGym_ReceivedVolcanoBadgeText
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	setflag FLAG_ENGINE_VOLCANOBADGE
	message SeafoamGym_BlaineAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SeafoamGym_BlaineFightDoneText:
	.string "BLAINE: My fire\n"
	.string "POKéMON will be\p"
	.string "even stronger.\n"
	.string "Just you watch!$"

SeafoamGym_ReceivedVolcanoBadgeText:
	.string "{PLAYER} received\n"
	.string "VOLCANOBADGE.$"

SeafoamGym_BlaineAfterBattleText:
	.string "BLAINE: I did lose\n"
	.string "this time, but I'm\p"
	.string "going to win the\n"
	.string "next time.\p"
	.string "When I rebuild my\n"
	.string "CINNABAR GYM,\p"
	.string "we'll have to have\n"
	.string "a rematch.$"

SeafoamGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_TALKED_TO_SEAFOAM_GYM_GUIDE_ONCE, SeafoamGymGuideScript_TalkedToSeafoamGymGuideScript
	message SeafoamGymGuideWinText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_TALKED_TO_SEAFOAM_GYM_GUIDE_ONCE
	releaseall
	end

SeafoamGymGuideScript_TalkedToSeafoamGymGuideScript::
	message SeafoamGymGuideWinText2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SeafoamGymGuideWinText:
	.string "Yo!\p"
	.string "… Huh? It's over\n"
	.string "already?\p"
	.string "Sorry, sorry!\p"
	.string "CINNABAR GYM was\n"
	.string "gone, so I didn't\p"
	.string "know where to find\n"
	.string "you.\p"
	.string "But, hey, you're\n"
	.string "plenty strong even\p"
	.string "without my advice.\n"
	.string "I knew you'd win!$"

SeafoamGymGuideWinText2:
	.string "A POKéMON GYM can\n"
	.string "be anywhere as\p"
	.string "long as the GYM\n"
	.string "LEADER is there.\p"
	.string "There's no need\n"
	.string "for a building.$"
