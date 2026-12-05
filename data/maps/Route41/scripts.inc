Route41_MapScripts::
	.byte 0


Route41_TrainerSwimmermCharlie::
	trainerbattle_single TRAINER_SWIMMER_M_CHARLIE, Route41_SwimmermCharlieSeenText, Route41_SwimmermCharlieBeatenText
	goto Route41_TrainerSwimmermCharlie_Script

Route41_SwimmermCharlieSeenText:
	.string "The water's warm\n"
	.string "here. I'm loose\l"
	.string "and limber.\p"
	.string "Sure, I'll take\n"
	.string "you on!$"

Route41_SwimmermCharlieBeatenText:
	.string "Yikes! I've got\n"
	.string "prune skin!$"

Route41_TrainerSwimmermCharlie_Script::
	message Route41_SwimmermCharlieAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route41_SwimmermCharlieAfterBattleText:
	.string "Isn't it relaxing\n"
	.string "just floating like\l"
	.string "this?$"

Route41_TrainerSwimmermGeorge::
	trainerbattle_single TRAINER_SWIMMER_M_GEORGE, Route41_SwimmermGeorgeSeenText, Route41_SwimmermGeorgeBeatenText
	goto Route41_TrainerSwimmermGeorge_Script

Route41_SwimmermGeorgeSeenText:
	.string "I'm a bit tired.\n"
	.string "If I win, lend me\l"
	.string "your POKéMON.$"

Route41_SwimmermGeorgeBeatenText:
	.string "Pant, pant…$"

Route41_TrainerSwimmermGeorge_Script::
	message Route41_SwimmermGeorgeAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route41_SwimmermGeorgeAfterBattleText:
	.string "It's so far to\n"
	.string "CIANWOOD.\p"
	.string "But it's no easy\n"
	.string "return trip to\l"
	.string "OLIVINE either.\p"
	.string "What should I do?$"

Route41_TrainerSwimmermBerke::
	trainerbattle_single TRAINER_SWIMMER_M_BERKE, Route41_SwimmermBerkeSeenText, Route41_SwimmermBerkeBeatenText
	goto Route41_TrainerSwimmermBerke_Script

Route41_SwimmermBerkeSeenText:
	.string "See those islands\n"
	.string "that are blocked\l"
	.string "by whirlpools?\p"
	.string "There just has to\n"
	.string "be a secret!$"

Route41_SwimmermBerkeBeatenText:
	.string "What's the secret\n"
	.string "to your strength?$"

Route41_TrainerSwimmermBerke_Script::
	message Route41_SwimmermBerkeAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route41_SwimmermBerkeAfterBattleText:
	.string "It was a dark and\n"
	.string "stormy night…\p"
	.string "I saw this giant\n"
	.string "POKéMON flying\l"
	.string "from the islands.\p"
	.string "It was scattering\n"
	.string "feathers from its\l"
	.string "silver wings.$"

Route41_TrainerSwimmermKirk::
	trainerbattle_single TRAINER_SWIMMER_M_KIRK, Route41_SwimmermKirkSeenText, Route41_SwimmermKirkBeatenText
	goto Route41_TrainerSwimmermKirk_Script

Route41_SwimmermKirkSeenText:
	.string "The waves are wild\n"
	.string "here.\p"
	.string "They tire you out\n"
	.string "while you swim.$"

Route41_SwimmermKirkBeatenText:
	.string "I'm beat!$"

Route41_TrainerSwimmermKirk_Script::
	message Route41_SwimmermKirkAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route41_SwimmermKirkAfterBattleText:
	.string "The currents keep\n"
	.string "me from reaching\l"
	.string "that island.$"

Route41_TrainerSwimmermMathew::
	trainerbattle_single TRAINER_SWIMMER_M_MATHEW, Route41_SwimmermMathewSeenText, Route41_SwimmermMathewBeatenText
	goto Route41_TrainerSwimmermMathew_Script

Route41_SwimmermMathewSeenText:
	.string "Are you seeking\n"
	.string "the secrets of\l"
	.string "WHIRL ISLANDS?$"

Route41_SwimmermMathewBeatenText:
	.string "Ooh, you've got\n"
	.string "great endurance!$"

Route41_TrainerSwimmermMathew_Script::
	message Route41_SwimmermMathewAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route41_SwimmermMathewAfterBattleText:
	.string "A secret about\n"
	.string "WHIRL ISLANDS…\p"
	.string "It's pitch-black\n"
	.string "inside!$"

Route41_TrainerSwimmerfKaylee::
	trainerbattle_single TRAINER_SWIMMER_F_KAYLEE, Route41_SwimmerfKayleeSeenText, Route41_SwimmerfKayleeBeatenText
	goto Route41_TrainerSwimmerfKaylee_Script

Route41_SwimmerfKayleeSeenText:
	.string "I'm on my way to\n"
	.string "WHIRL ISLANDS.\p"
	.string "I'm going explor-\n"
	.string "ing with friends.$"

Route41_SwimmerfKayleeBeatenText:
	.string "Is that how you do\n"
	.string "it?$"

Route41_TrainerSwimmerfKaylee_Script::
	message Route41_SwimmerfKayleeAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route41_SwimmerfKayleeAfterBattleText:
	.string "There's supposed\n"
	.string "to be a big POKé-\l"
	.string "MON deep beneath\l"
	.string "WHIRL ISLANDS.\p"
	.string "I wonder what it\n"
	.string "could be?$"

Route41_TrainerSwimmerfSusie::
	trainerbattle_single TRAINER_SWIMMER_F_SUSIE, Route41_SwimmerfSusieSeenText, Route41_SwimmerfSusieBeatenText
	goto Route41_TrainerSwimmerfSusie_Script

Route41_SwimmerfSusieSeenText:
	.string "You look so ele-\n"
	.string "gant, riding your\l"
	.string "POKéMON.$"

Route41_SwimmerfSusieBeatenText:
	.string "I'm crushed…$"

Route41_TrainerSwimmerfSusie_Script::
	message Route41_SwimmerfSusieAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route41_SwimmerfSusieAfterBattleText:
	.string "Wasn't there a hit\n"
	.string "song about a boy\l"
	.string "riding a LAPRAS?$"

Route41_TrainerSwimmerfDenise::
	trainerbattle_single TRAINER_SWIMMER_F_DENISE, Route41_SwimmerfDeniseSeenText, Route41_SwimmerfDeniseBeatenText
	goto Route41_TrainerSwimmerfDenise_Script

Route41_SwimmerfDeniseSeenText:
	.string "The weather is so\n"
	.string "beautiful, I'm in\l"
	.string "a daze!$"

Route41_SwimmerfDeniseBeatenText:
	.string "Ohhh!$"

Route41_TrainerSwimmerfDenise_Script::
	message Route41_SwimmerfDeniseAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route41_SwimmerfDeniseAfterBattleText:
	.string "A sunburn is the\n"
	.string "worst for skin.\p"
	.string "But I don't use a\n"
	.string "sunblock.\p"
	.string "I won't pollute\n"
	.string "the water.$"

Route41_TrainerSwimmerfKara::
	trainerbattle_single TRAINER_SWIMMER_F_KARA, Route41_SwimmerfKaraSeenText, Route41_SwimmerfKaraBeatenText
	goto Route41_TrainerSwimmerfKara_Script

Route41_SwimmerfKaraSeenText:
	.string "If you need to\n"
	.string "rest, just tread\l"
	.string "water.\p"
	.string "You'll get your\n"
	.string "wind back, so you\p"
	.string "can keep on going\n"
	.string "strong.$"

Route41_SwimmerfKaraBeatenText:
	.string "Oh! You have more\n"
	.string "energy than I do.$"

Route41_TrainerSwimmerfKara_Script::
	message Route41_SwimmerfKaraAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route41_SwimmerfKaraAfterBattleText:
	.string "I heard roars from\n"
	.string "deep inside the\l"
	.string "ISLANDS.$"

Route41_TrainerSwimmerfWendy::
	trainerbattle_single TRAINER_SWIMMER_F_WENDY, Route41_SwimmerfWendySeenText, Route41_SwimmerfWendyBeatenText
	goto Route41_TrainerSwimmerfWendy_Script

Route41_SwimmerfWendySeenText:
	.string "At night, STARYU\n"
	.string "gather near the\l"
	.string "water's surface.$"

Route41_SwimmerfWendyBeatenText:
	.string "Oh, dear…$"

Route41_TrainerSwimmerfWendy_Script::
	message Route41_SwimmerfWendyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route41_SwimmerfWendyAfterBattleText:
	.string "The clusters of\n"
	.string "STARYU light up\l"
	.string "at the same time.\p"
	.string "It's so beautiful,\n"
	.string "it's scary.$"
