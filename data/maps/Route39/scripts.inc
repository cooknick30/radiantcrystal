Route39_MapScripts::
	.byte 0


Route39TrainerTips::
	msgbox Route39TrainerTips_Text_0, MSGBOX_SIGN
	return


MoomooFarmSign::
	msgbox MoomooFarmSign_Text_0, MSGBOX_SIGN
	return


Route39Sign::
	msgbox Route39Sign_Text_0, MSGBOX_SIGN
	return


Route39_TrainerSailorEugene::
	trainerbattle_single TRAINER_SAILOR_EUGENE, Route39_SailorEugeneSeenText, Route39_SailorEugeneBeatenText
	goto Route39_TrainerSailorEugene_Script

Route39_SailorEugeneSeenText:
	.string "I just got back to\n"
	.string "OLIVINE.\p"
	.string "So how about a\n"
	.string "POKéMON battle?$"

Route39_SailorEugeneBeatenText:
	.string "Awaaargh!$"

Route39_TrainerSailorEugene_Script::
	message Route39_SailorEugeneAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route39_SailorEugeneAfterBattleText:
	.string "My POKéMON were\n"
	.string "caught and raised\l"
	.string "overseas.\p"
	.string "They're my compan-\n"
	.string "ions on those long\l"
	.string "voyages.$"

Route39_TrainerPokefanmDerek::
	trainerbattle_single TRAINER_POKEFAN_M_DEREK_1, Route39_PokefanmDerekSeenText, Route39_PokefanmDerekBeatenText
	goto Route39_TrainerPokefanmDerek_Script

Route39_PokefanmDerekSeenText:
	.string "This is a good\n"
	.string "time to brag about\l"
	.string "my PIKACHU!$"

Route39_PokefanmDerekBeatenText:
	.string "I had no time to\n"
	.string "show off PIKACHU…$"

Route39_TrainerPokefanmDerek_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_POKEFANM_DEREK
	goto_if_set FLAG_ENGINE_DEREK_HAS_NUGGET, Route39_TrainerPokefanmDerek_HasNugget
	@ TODO: checkcellnum PHONE_POKEFANM_DEREK
	goto_if_set FLAG_ENGINE_DEREK_HAS_NUGGET, Route39_TrainerPokefanmDerek_NumberAccepted
	@ TODO: checkpoke PIKACHU
	goto_if_unset FLAG_ENGINE_DEREK_HAS_NUGGET, Route39_TrainerPokefanmDerek_WantsPikachu
	goto_if_set FLAG_DEREK_ASKED_FOR_PHONE_NUMBER, Route39_TrainerPokefanmDerek_AskedAlready
	message Route39_PokefanMDerekText_NotBragging
	waitmessage
	waitbuttonpress
	setflag FLAG_DEREK_ASKED_FOR_PHONE_NUMBER
	call Route39_TrainerPokefanmDerek_AskNumber1_Call
	goto Route39_TrainerPokefanmDerek_AskForNumber

Route39_TrainerPokefanmDerek_HasNugget::
	call Route39_TrainerPokefanmDerek_Gift_Call
	giveitem ITEM_NUGGET, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route39_TrainerPokefanmDerek_NoRoom
	clearflag FLAG_ENGINE_DEREK_HAS_NUGGET
	goto Route39_TrainerPokefanmDerek_NumberAccepted

Route39_TrainerPokefanmDerek_NumberAccepted::
	goto Crystal_Std_NumberAcceptedMScript

Route39_TrainerPokefanmDerek_WantsPikachu::
	message Route39_PokefanMDerekPikachuIsItText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route39_TrainerPokefanmDerek_AskedAlready::
	call Route39_TrainerPokefanmDerek_AskNumber2_Call
	goto Route39_TrainerPokefanmDerek_AskForNumber

Route39_PokefanMDerekText_NotBragging:
	.string "I'm not listening\n"
	.string "to your bragging!\p"
	.string "We POKé FANS have\n"
	.string "a policy of not\p"
	.string "listening to other\n"
	.string "people brag!$"

Route39_TrainerPokefanmDerek_AskNumber1_Call::
	goto Crystal_Std_AskNumber1MScript_Call

Route39_TrainerName_DEREK1:
	.string "DEREK$"

Route39_TrainerPokefanmDerek_AskForNumber::
	@ TODO: askforphonenumber PHONE_POKEFANM_DEREK
	compare VAR_RESULT, 1
	goto_if_eq Route39_TrainerPokefanmDerek_PhoneFull
	compare VAR_RESULT, 2
	goto_if_eq Route39_TrainerPokefanmDerek_NumberDeclined
	bufferstring 0, Route39_TrainerName_DEREK1
	call Route39_TrainerPokefanmDerek_RegisteredNumber_Call
	goto Route39_TrainerPokefanmDerek_NumberAccepted

Route39_TrainerPokefanmDerek_Gift_Call::
	goto Crystal_Std_GiftMScript_Call

Route39_TrainerPokefanmDerek_NoRoom::
	goto Route39_TrainerPokefanmDerek_PackFull

Route39_PokefanMDerekPikachuIsItText:
	.string "PIKACHU is it!\n"
	.string "Don't you agree?$"

Route39_TrainerPokefanmDerek_AskNumber2_Call::
	goto Crystal_Std_AskNumber2MScript_Call

Route39_TrainerPokefanmDerek_PhoneFull::
	goto Crystal_Std_PhoneFullMScript

Route39_TrainerPokefanmDerek_NumberDeclined::
	goto Crystal_Std_NumberDeclinedMScript

Route39_TrainerPokefanmDerek_RegisteredNumber_Call::
	goto Crystal_Std_RegisteredNumberMScript_Call

Route39_TrainerPokefanmDerek_PackFull::
	goto Crystal_Std_PackFullMScript

Route39_TrainerPokefanfRuth::
	trainerbattle_single TRAINER_POKEFAN_F_RUTH, Route39_PokefanfRuthSeenText, Route39_PokefanfRuthBeatenText
	goto Route39_TrainerPokefanfRuth_Script

Route39_PokefanfRuthSeenText:
	.string "Such darling\n"
	.string "POKéMON.\p"
	.string "Let's show our\n"
	.string "POKéMON together\l"
	.string "at the same time.$"

Route39_PokefanfRuthBeatenText:
	.string "I don't mind\n"
	.string "losing.$"

Route39_TrainerPokefanfRuth_Script::
	message Route39_PokefanfRuthAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route39_PokefanfRuthAfterBattleText:
	.string "Do you know about\n"
	.string "baby POKéMON?\p"
	.string "I bet they're just\n"
	.string "adorable!$"

Route39Miltank::
	lock
	message Route39MiltankText
	waitmessage
	playmoncry SPECIES_MILTANK, 0
	waitbuttonpress
	closemessage
	releaseall
	end

Route39MiltankText:
	.string "MILTANK: Mooo!$"

Route39_TrainerPsychicNorman::
	trainerbattle_single TRAINER_PSYCHIC_NORMAN, Route39_PsychicNormanSeenText, Route39_PsychicNormanBeatenText
	goto Route39_TrainerPsychicNorman_Script

Route39_PsychicNormanSeenText:
	.string "Let me see what\n"
	.string "your POKéMON are\l"
	.string "capable of.$"

Route39_PsychicNormanBeatenText:
	.string "Ooh, your POKéMON\n"
	.string "have potential.$"

Route39_TrainerPsychicNorman_Script::
	message Route39_PsychicNormanAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route39_PsychicNormanAfterBattleText:
	.string "You know how POKé-\n"
	.string "MON have different\l"
	.string "abilities?\p"
	.string "People are like\n"
	.string "that too. Every-\l"
	.string "one has different\l"
	.string "potential.$"

Route39_TrainerPokefanfJaime::
	lock
	faceplayer
	specialvar VAR_RESULT, Crystal_GetTimeOfDay
	compare VAR_RESULT, TIME_NIGHT
	goto_if_ne Route39_TrainerPokefanfJaime_NotNight
	goto_if_set FLAG_BEAT_POKEFANF_JAIME, Route39_TrainerPokefanfJaime_Beaten
	message Route39_PokefanfJaimeSeenText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_POKEFAN_F_JAIME, Route39_PokefanfJaimeBeatenText
	setflag FLAG_BEAT_POKEFANF_JAIME
	closemessage
	releaseall
	end

Route39_TrainerPokefanfJaime_NotNight::
	message Route39_PokefanfJaimeHopeItGetsDarkText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route39_TrainerPokefanfJaime_Beaten::
	message Route39_PokefanfJaimeAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route39_PokefanfJaimeSeenText:
	.string "You came at just\n"
	.string "the right time.\p"
	.string "Let's battle.$"

Route39_PokefanfJaimeBeatenText:
	.string "Oh, how disap-\n"
	.string "pointing…$"

Route39_PokefanfJaimeHopeItGetsDarkText:
	.string "Ufufufu… I hope it\n"
	.string "gets dark soon.$"

Route39_PokefanfJaimeAfterBattleText:
	.string "I met my MEOWTH at\n"
	.string "night, right here\l"
	.string "on ROUTE 39.\p"
	.string "I'm not sure why,\n"
	.string "but it seems to\p"
	.string "like it when I\n"
	.string "train here.\p"
	.string "It seems to become\n"
	.string "friendlier by\p"
	.string "training here than\n"
	.string "anywhere else.$"

Route39TrainerTips_Text_0:
	.string "TRAINER TIPS\p"
	.string "Use HEADBUTT on\n"
	.string "trees to shake\l"
	.string "POKéMON out.\p"
	.string "Different kinds of\n"
	.string "POKéMON drop out\l"
	.string "of trees.\p"
	.string "Use HEADBUTT on\n"
	.string "any tree you see!$"

MoomooFarmSign_Text_0:
	.string "MOOMOO FARM\p"
	.string "Enjoy Our Fresh\n"
	.string "and Tasty Milk$"

Route39Sign_Text_0:
	.string "ROUTE 39\p"
	.string "OLIVINE CITY -\n"
	.string "ECRUTEAK CITY$"
