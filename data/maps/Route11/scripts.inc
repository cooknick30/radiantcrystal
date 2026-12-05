Route11_MapScripts::
	.byte 0


Route11Sign::
	msgbox Route11Sign_Text_0, MSGBOX_SIGN
	return


Route11_TrainerYoungsterOwen::
	trainerbattle_single TRAINER_YOUNGSTER_OWEN, Route11_YoungsterOwenSeenText, Route11_YoungsterOwenBeatenText
	goto Route11_TrainerYoungsterOwen_Script

Route11_YoungsterOwenSeenText:
	.string "There's no cheat-\n"
	.string "ing in POKéMON.\p"
	.string "Let's keep it fair\n"
	.string "and square!$"

Route11_YoungsterOwenBeatenText:
	.string "Huh? How did this\n"
	.string "happen?$"

Route11_TrainerYoungsterOwen_Script::
	message Route11_YoungsterOwenAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route11_YoungsterOwenAfterBattleText:
	.string "I fought fair and\n"
	.string "square with honor.\p"
	.string "I don't regret\n"
	.string "this at all.$"

Route11_TrainerYoungsterJason::
	trainerbattle_single TRAINER_YOUNGSTER_JASON, Route11_YoungsterJasonSeenText, Route11_YoungsterJasonBeatenText
	goto Route11_TrainerYoungsterJason_Script

Route11_YoungsterJasonSeenText:
	.string "It itches and\n"
	.string "tickles a bit when\p"
	.string "I wear shorts in\n"
	.string "the grass.$"

Route11_YoungsterJasonBeatenText:
	.string "Aiyaaah!\n"
	.string "I got stomped!$"

Route11_TrainerYoungsterJason_Script::
	message Route11_YoungsterJasonAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route11_YoungsterJasonAfterBattleText:
	.string "I'm going to catch\n"
	.string "more POKéMON in\l"
	.string "the grass.$"

Route11_TrainerPsychicHerman::
	trainerbattle_single TRAINER_PSYCHIC_HERMAN, Route11_PsychicHermanSeenText, Route11_PsychicHermanBeatenText
	goto Route11_TrainerPsychicHerman_Script

Route11_PsychicHermanSeenText:
	.string "…$"

Route11_PsychicHermanBeatenText:
	.string "…$"

Route11_TrainerPsychicHerman_Script::
	message Route11_PsychicHermanAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route11_PsychicHermanAfterBattleText:
	.string "…\p"
	.string "I lost while I had\n"
	.string "my eyes closed…$"

Route11_TrainerPsychicFidel::
	trainerbattle_single TRAINER_PSYCHIC_FIDEL, Route11_PsychicFidelSeenText, Route11_PsychicFidelBeatenText
	goto Route11_TrainerPsychicFidel_Script

Route11_PsychicFidelSeenText:
	.string "I can see it…\p"
	.string "Everything to see\n"
	.string "about you…$"

Route11_PsychicFidelBeatenText:
	.string "I couldn't foresee\n"
	.string "your power…$"

Route11_TrainerPsychicFidel_Script::
	message Route11_PsychicFidelAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route11_PsychicFidelAfterBattleText:
	.string "Strength in con-\n"
	.string "viction…\p"
	.string "You're strong be-\n"
	.string "cause you believe\l"
	.string "in your POKéMON.$"

Route11Sign_Text_0:
	.string "ROUTE 11$"
