SaffronGym_MapScripts::
	.byte 0


SaffronGymSabrinaScript::
	lock
	faceplayer
	goto_if_set FLAG_ENGINE_MARSHBADGE, SaffronGymSabrinaScript_FightDone
	message SaffronGym_SabrinaIntroText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_SABRINA, SaffronGym_SabrinaWinLossText
	setflag FLAG_BEAT_SABRINA
	settrainerflag TRAINER_MEDIUM_REBECCA
	settrainerflag TRAINER_MEDIUM_DORIS
	settrainerflag TRAINER_PSYCHIC_FRANKLIN
	settrainerflag TRAINER_PSYCHIC_JARED
	message SaffronGym_ReceivedMarshBadgeText
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	setflag FLAG_ENGINE_MARSHBADGE
	message SaffronGym_SabrinaMarshBadgeText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronGymSabrinaScript_FightDone::
	message SaffronGym_SabrinaFightDoneText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronGym_SabrinaIntroText:
	.string "SABRINA: I knew\n"
	.string "you were coming…\p"
	.string "Three years ago I\n"
	.string "had a vision of\l"
	.string "your arrival.\p"
	.string "You're after my\n"
	.string "BADGE.\p"
	.string "I don't enjoy bat-\n"
	.string "tling, but it's my\p"
	.string "duty as a LEADER\n"
	.string "to confer BADGES\p"
	.string "on anyone who has\n"
	.string "proven him- or\l"
	.string "herself worthy.\p"
	.string "Since you wish it,\n"
	.string "I will show you my\l"
	.string "psychic powers!$"

SaffronGym_SabrinaWinLossText:
	.string "SABRINA: Your\n"
	.string "power…\p"
	.string "It far exceeds\n"
	.string "what I foresaw…\p"
	.string "Maybe it isn't\n"
	.string "possible to fully\p"
	.string "predict what the\n"
	.string "future holds…\p"
	.string "OK, you win. You\n"
	.string "earned yourself\l"
	.string "MARSHBADGE.$"

SaffronGym_ReceivedMarshBadgeText:
	.string "{PLAYER} received\n"
	.string "MARSHBADGE.$"

SaffronGym_SabrinaMarshBadgeText:
	.string "SABRINA: MARSH-\n"
	.string "BADGE draws out\p"
	.string "your subliminal\n"
	.string "powers…\p"
	.string "Although I failed\n"
	.string "to accurately pre-\l"
	.string "dict your power,\l"
	.string "this much I know\l"
	.string "to be true.\p"
	.string "You will become a\n"
	.string "celebrated and\l"
	.string "beloved CHAMPION!$"

SaffronGym_SabrinaFightDoneText:
	.string "SABRINA: Your love\n"
	.string "for your POKéMON\p"
	.string "overwhelmed my\n"
	.string "psychic power…\p"
	.string "The power of love,\n"
	.string "I think, is also a\p"
	.string "kind of psychic\n"
	.string "power…$"

SaffronGym_TrainerMediumRebecca::
	trainerbattle_single TRAINER_MEDIUM_REBECCA, SaffronGym_MediumRebeccaSeenText, SaffronGym_MediumRebeccaBeatenText
	goto SaffronGym_TrainerMediumRebecca_Script

SaffronGym_MediumRebeccaSeenText:
	.string "The power of all\n"
	.string "those you defeated\l"
	.string "comes to me!$"

SaffronGym_MediumRebeccaBeatenText:
	.string "Strong…\n"
	.string "Far too strong…$"

SaffronGym_TrainerMediumRebecca_Script::
	message SaffronGym_MediumRebeccaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronGym_MediumRebeccaAfterBattleText:
	.string "What is the source\n"
	.string "of your power?$"

SaffronGym_TrainerPsychicFranklin::
	trainerbattle_single TRAINER_PSYCHIC_FRANKLIN, SaffronGym_PsychicFranklinSeenText, SaffronGym_PsychicFranklinBeatenText
	goto SaffronGym_TrainerPsychicFranklin_Script

SaffronGym_PsychicFranklinSeenText:
	.string "Psychic power is\n"
	.string "the power of your\l"
	.string "soul.$"

SaffronGym_PsychicFranklinBeatenText:
	.string "Your soul has more\n"
	.string "power than mine!$"

SaffronGym_TrainerPsychicFranklin_Script::
	message SaffronGym_PsychicFranklinAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronGym_PsychicFranklinAfterBattleText:
	.string "You made your soul\n"
	.string "stronger, not just\l"
	.string "your abilities.$"

SaffronGym_TrainerMediumDoris::
	trainerbattle_single TRAINER_MEDIUM_DORIS, SaffronGym_MediumDorisSeenText, SaffronGym_MediumDorisBeatenText
	goto SaffronGym_TrainerMediumDoris_Script

SaffronGym_MediumDorisSeenText:
	.string "Fufufufu…\n"
	.string "I see it clearly.\p"
	.string "I can see into\n"
	.string "your soul!$"

SaffronGym_MediumDorisBeatenText:
	.string "Though I read you,\n"
	.string "I still lost…$"

SaffronGym_TrainerMediumDoris_Script::
	message SaffronGym_MediumDorisAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronGym_MediumDorisAfterBattleText:
	.string "Darn! I forgot\n"
	.string "that I predicted I\l"
	.string "would lose to you.$"

SaffronGym_TrainerPsychicJared::
	trainerbattle_single TRAINER_PSYCHIC_JARED, SaffronGym_PsychicJaredSeenText, SaffronGym_PsychicJaredBeatenText
	goto SaffronGym_TrainerPsychicJared_Script

SaffronGym_PsychicJaredSeenText:
	.string "The FIGHTING DOJO\n"
	.string "next door was once\l"
	.string "this city's GYM.$"

SaffronGym_PsychicJaredBeatenText:
	.string "I was no match…$"

SaffronGym_TrainerPsychicJared_Script::
	message SaffronGym_PsychicJaredAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronGym_PsychicJaredAfterBattleText:
	.string "KARATE KING, the\n"
	.string "master of the\p"
	.string "FIGHTING DOJO, was\n"
	.string "just destroyed by\l"
	.string "SABRINA.$"

SaffronGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_SABRINA, SaffronGymGuideScript_SaffronGymGuideWinScript
	message SaffronGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronGymGuideScript_SaffronGymGuideWinScript::
	message SaffronGymGuideWinText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronGymGuideText:
	.string "Yo, CHAMP in\n"
	.string "making!\p"
	.string "A trainer as\n"
	.string "skilled as you\p"
	.string "doesn't need to be\n"
	.string "told how to deal\p"
	.string "with psychic-type\n"
	.string "POKéMON, right?\p"
	.string "I expect great\n"
	.string "things from you!\p"
	.string "Good luck!$"

SaffronGymGuideWinText:
	.string "That was another\n"
	.string "fantastic battle!$"

SaffronGymStatue::
	lockall
	goto_if_set FLAG_ENGINE_MARSHBADGE, SaffronGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

SaffronGym_TrainerName_SABRINA1:
	.string "SABRINA$"

SaffronGymStatue_Beaten::
	bufferstring 1, SaffronGym_TrainerName_SABRINA1
	goto Crystal_Std_GymStatue2Script
