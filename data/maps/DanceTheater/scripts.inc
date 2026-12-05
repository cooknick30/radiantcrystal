DanceTheater_MapScripts::
	.byte 0


DanceTheaterCooltrainerMScript::
	msgbox DanceTheaterCooltrainerMScript_Text_0, MSGBOX_NPC
	return


DanceTheaterGrannyScript::
	msgbox DanceTheaterGrannyScript_Text_0, MSGBOX_NPC
	return


DanceTheaterFancyPanel::
	msgbox DanceTheaterFancyPanel_Text_0, MSGBOX_SIGN
	return


DanceTheater_TrainerKimonoGirlNaoko::
	trainerbattle_single TRAINER_KIMONO_GIRL_NAOKO, DanceTheater_KimonoGirlNaokoSeenText, DanceTheater_KimonoGirlNaokoBeatenText
	goto DanceTheater_TrainerKimonoGirlNaoko_Script

DanceTheater_KimonoGirlNaokoSeenText:
	.string "You have lovely\n"
	.string "POKéMON. May I see\l"
	.string "them in battle?$"

DanceTheater_KimonoGirlNaokoBeatenText:
	.string "Oh, you are very\n"
	.string "strong.$"

DanceTheater_TrainerKimonoGirlNaoko_Script::
	message DanceTheater_KimonoGirlNaokoAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

DanceTheater_KimonoGirlNaokoAfterBattleText:
	.string "I enjoyed that\n"
	.string "bout. I would like\l"
	.string "to see you again.$"

DanceTheater_TrainerKimonoGirlSayo::
	trainerbattle_single TRAINER_KIMONO_GIRL_SAYO, DanceTheater_KimonoGirlSayoSeenText, DanceTheater_KimonoGirlSayoBeatenText
	goto DanceTheater_TrainerKimonoGirlSayo_Script

DanceTheater_KimonoGirlSayoSeenText:
	.string "I always dance\n"
	.string "with my POKéMON.\p"
	.string "Of course, I also\n"
	.string "train them.$"

DanceTheater_KimonoGirlSayoBeatenText:
	.string "Oh, so close!\n"
	.string "I almost had you.$"

DanceTheater_TrainerKimonoGirlSayo_Script::
	message DanceTheater_KimonoGirlSayoAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

DanceTheater_KimonoGirlSayoAfterBattleText:
	.string "Rhythm is impor-\n"
	.string "tant for both\p"
	.string "dancing and POKé-\n"
	.string "MON.$"

DanceTheater_TrainerKimonoGirlZuki::
	trainerbattle_single TRAINER_KIMONO_GIRL_ZUKI, DanceTheater_KimonoGirlZukiSeenText, DanceTheater_KimonoGirlZukiBeatenText
	goto DanceTheater_TrainerKimonoGirlZuki_Script

DanceTheater_KimonoGirlZukiSeenText:
	.string "Isn't my barrette\n"
	.string "pretty?\p"
	.string "Oh. A POKéMON\n"
	.string "battle?$"

DanceTheater_KimonoGirlZukiBeatenText:
	.string "I don't have any\n"
	.string "POKéMON left…$"

DanceTheater_TrainerKimonoGirlZuki_Script::
	message DanceTheater_KimonoGirlZukiAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

DanceTheater_KimonoGirlZukiAfterBattleText:
	.string "I put a different\n"
	.string "flower in my bar-\l"
	.string "rette every month.$"

DanceTheater_TrainerKimonoGirlKuni::
	trainerbattle_single TRAINER_KIMONO_GIRL_KUNI, DanceTheater_KimonoGirlKuniSeenText, DanceTheater_KimonoGirlKuniBeatenText
	goto DanceTheater_TrainerKimonoGirlKuni_Script

DanceTheater_KimonoGirlKuniSeenText:
	.string "Oh, you're a cute\n"
	.string "trainer. Would you\l"
	.string "like to battle?$"

DanceTheater_KimonoGirlKuniBeatenText:
	.string "You're stronger\n"
	.string "than you look.$"

DanceTheater_TrainerKimonoGirlKuni_Script::
	message DanceTheater_KimonoGirlKuniAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

DanceTheater_KimonoGirlKuniAfterBattleText:
	.string "I trained a lot,\n"
	.string "so I thought I was\p"
	.string "a capable trainer.\n"
	.string "I guess I'm not.$"

DanceTheater_TrainerKimonoGirlMiki::
	trainerbattle_single TRAINER_KIMONO_GIRL_MIKI, DanceTheater_KimonoGirlMikiSeenText, DanceTheater_KimonoGirlMikiBeatenText
	goto DanceTheater_TrainerKimonoGirlMiki_Script

DanceTheater_KimonoGirlMikiSeenText:
	.string "Do you like my\n"
	.string "dancing? I'm good\l"
	.string "at POKéMON too.$"

DanceTheater_KimonoGirlMikiBeatenText:
	.string "Ooh, you're good\n"
	.string "at POKéMON too.$"

DanceTheater_TrainerKimonoGirlMiki_Script::
	message DanceTheater_KimonoGirlMikiAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

DanceTheater_KimonoGirlMikiAfterBattleText:
	.string "I can keep dancing\n"
	.string "because there are\p"
	.string "people who enjoy\n"
	.string "what I do.\p"
	.string "My POKéMON keep my\n"
	.string "spirits up too.$"

DanceTheaterSurfGuy::
	lock
	faceplayer
	message DanceTheater_SurfGuyNeverLeftAScratchText
	waitmessage
	waitbuttonpress
	goto_if_set FLAG_GOT_HM03_SURF, DanceTheater_SurfGuyAlreadyGaveSurf
	goto_if_not_defeated TRAINER_KIMONO_GIRL_NAOKO, DanceTheaterSurfGuy_KimonoGirlsUndefeated
	goto_if_not_defeated TRAINER_KIMONO_GIRL_SAYO, DanceTheaterSurfGuy_KimonoGirlsUndefeated
	goto_if_not_defeated TRAINER_KIMONO_GIRL_ZUKI, DanceTheaterSurfGuy_KimonoGirlsUndefeated
	goto_if_not_defeated TRAINER_KIMONO_GIRL_KUNI, DanceTheaterSurfGuy_KimonoGirlsUndefeated
	goto_if_not_defeated TRAINER_KIMONO_GIRL_MIKI, DanceTheaterSurfGuy_KimonoGirlsUndefeated
	goto DanceTheaterSurfGuy_GetSurf

DanceTheater_SurfGuyNeverLeftAScratchText:
	.string "Not only are the\n"
	.string "KIMONO GIRLS great\p"
	.string "dancers, they're\n"
	.string "also skilled at\l"
	.string "POKéMON.\p"
	.string "I always challenge\n"
	.string "them, but I've\p"
	.string "never even left a\n"
	.string "scratch…$"

DanceTheater_SurfGuyAlreadyGaveSurf::
	message DanceTheater_SurfGuyElegantKimonoGirlsText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

DanceTheaterSurfGuy_KimonoGirlsUndefeated::
	checkplayergender
	compare VAR_RESULT, FALSE
	goto_if_ne DanceTheaterSurfGuy_PlayerIsFemale
	message DanceTheater_SurfGuyLadGiftText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

DanceTheaterSurfGuy_GetSurf::
	message DanceTheater_SurfGuyLikeADanceText
	waitmessage
	waitbuttonpress
	giveitem ITEM_HM03_SURF, 1
	setflag FLAG_GOT_HM03_SURF
	message DanceTheater_SurfGuySurfExplanationText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

DanceTheater_SurfGuyElegantKimonoGirlsText:
	.string "I wish my POKéMON\n"
	.string "were as elegant as\l"
	.string "the KIMONO GIRLS…$"

DanceTheaterSurfGuy_PlayerIsFemale::
	message DanceTheater_SurfGuyLassieGiftText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

DanceTheater_SurfGuyLadGiftText:
	.string "Lad! If you can\n"
	.string "defeat all the\p"
	.string "KIMONO GIRLS, I'll\n"
	.string "give you a gift.$"

DanceTheater_SurfGuyLikeADanceText:
	.string "The way you bat-\n"
	.string "tled, it was like\l"
	.string "watching a dance.\p"
	.string "It was a rare\n"
	.string "treat to see!\p"
	.string "I want you to have\n"
	.string "this. Don't worry\l"
	.string "--take it!$"

DanceTheater_SurfGuySurfExplanationText:
	.string "That's SURF.\p"
	.string "It's a move that\n"
	.string "lets POKéMON swim\l"
	.string "across water.$"

DanceTheater_SurfGuyLassieGiftText:
	.string "Lassie, if you can\n"
	.string "defeat all the\p"
	.string "KIMONO GIRLS, I'll\n"
	.string "give you a gift.$"

DanceTheaterRhydon::
	lock
	message DanceTheater_RhydonText
	waitmessage
	playmoncry SPECIES_RHYDON, 0
	waitbuttonpress
	closemessage
	releaseall
	end

DanceTheater_RhydonText:
	.string "RHYDON: Gugooh\n"
	.string "gugogooh!$"

DanceTheaterCooltrainerMScript_Text_0:
	.string "That man's always\n"
	.string "with his RHYDON.\p"
	.string "Says he wants a\n"
	.string "POKéMON that can\l"
	.string "SURF and dance.\p"
	.string "Is he trying to\n"
	.string "make a synchro-\l"
	.string "nized swimming\l"
	.string "POKéMON?$"

DanceTheaterGrannyScript_Text_0:
	.string "The KIMONO GIRLS\n"
	.string "are so beautiful…\p"
	.string "But they have to\n"
	.string "go through rigor-\l"
	.string "ous training.\p"
	.string "And they have to\n"
	.string "learn to follow\p"
	.string "customs before ap-\n"
	.string "pearing in public.\p"
	.string "But if you love\n"
	.string "something, any-\l"
	.string "thing is possible.$"

DanceTheaterFancyPanel_Text_0:
	.string "It's a fancy panel\n"
	.string "that's decorated\l"
	.string "with flowers.$"
