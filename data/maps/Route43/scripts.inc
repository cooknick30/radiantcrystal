Route43_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route43CheckIfRocketsScene_Callback
	.byte 0


Route43MaxEther::
	finditem ITEM_MAX_ETHER
	return


Route43Sign1::
	msgbox Route43Sign1_Text_0, MSGBOX_SIGN
	return


Route43Sign2::
	msgbox Route43Sign1_Text_0, MSGBOX_SIGN
	return


Route43TrainerTips::
	msgbox Route43TrainerTips_Text_0, MSGBOX_SIGN
	return


Route43CheckIfRocketsScene_Callback::
	goto_if_set FLAG_CLEARED_ROCKET_HIDEOUT, Route43CheckIfRocketsScene_NoRockets_Callback
	setvar VAR_SCENE_ROUTE_43_GATE, SCENE_ROUTE43GATE_ROCKET_SHAKEDOWN
	end

Route43CheckIfRocketsScene_NoRockets_Callback::
	setvar VAR_SCENE_ROUTE_43_GATE, SCENE_ROUTE43GATE_NOOP
	end

Route43_TrainerPokemaniacBen::
	trainerbattle_single TRAINER_POKEMANIAC_BEN, Route43_PokemaniacBenSeenText, Route43_PokemaniacBenBeatenText
	goto Route43_TrainerPokemaniacBen_Script

Route43_PokemaniacBenSeenText:
	.string "I love POKéMON!\p"
	.string "That's why I\n"
	.string "started--and why\p"
	.string "I'll keep on col-\n"
	.string "lecting POKéMON!$"

Route43_PokemaniacBenBeatenText:
	.string "How could you do\n"
	.string "this to me?$"

Route43_TrainerPokemaniacBen_Script::
	message Route43_PokemaniacBenAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route43_PokemaniacBenAfterBattleText:
	.string "What else do I\n"
	.string "like besides\l"
	.string "POKéMON?\p"
	.string "MARY on the radio.\n"
	.string "I bet she's cute!$"

Route43_TrainerPokemaniacBrent::
	trainerbattle_single TRAINER_POKEMANIAC_BRENT_1, Route43_PokemaniacBrentSeenText, Route43_PokemaniacBrentBeatenText
	goto Route43_TrainerPokemaniacBrent_Script

Route43_PokemaniacBrentSeenText:
	.string "Hey! Do you have\n"
	.string "any rare POKéMON?$"

Route43_PokemaniacBrentBeatenText:
	.string "Oh, my poor POKé-\n"
	.string "MON! Darlings!$"

Route43_TrainerPokemaniacBrent_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_POKEMANIAC_BRENT
	goto_if_set FLAG_ENGINE_BRENT_READY_FOR_REMATCH, Route43_TrainerPokemaniacBrent_WantsBattle
	@ TODO: checkcellnum PHONE_POKEMANIAC_BRENT
	goto_if_set FLAG_ENGINE_BRENT_READY_FOR_REMATCH, Route43_TrainerPokemaniacBrent_NumberAccepted
	goto_if_set FLAG_BRENT_ASKED_FOR_PHONE_NUMBER, Route43_TrainerPokemaniacBrent_AskedAlready
	message Route43_PokemaniacBrentAfterBattleText
	waitmessage
	waitbuttonpress
	setflag FLAG_BRENT_ASKED_FOR_PHONE_NUMBER
	call Route43_TrainerPokemaniacBrent_AskNumber1_Call
	goto Route43_TrainerPokemaniacBrent_AskForNumber

Route43_TrainerPokemaniacBrent_WantsBattle::
	call Route43_TrainerPokemaniacBrent_Rematch_Call
	@ TODO: readmem wBrentFightCount
	compare VAR_RESULT, 3
	goto_if_eq Route43_TrainerPokemaniacBrent_Fight3
	compare VAR_RESULT, 2
	goto_if_eq Route43_TrainerPokemaniacBrent_Fight2
	compare VAR_RESULT, 1
	goto_if_eq Route43_TrainerPokemaniacBrent_Fight1
	compare VAR_RESULT, 0
	goto_if_eq Route43_TrainerPokemaniacBrent_LoadFight0
	goto Route43_TrainerPokemaniacBrent_Fight3

Route43_TrainerPokemaniacBrent_NumberAccepted::
	goto Crystal_Std_NumberAcceptedMScript

Route43_TrainerPokemaniacBrent_AskedAlready::
	call Route43_TrainerPokemaniacBrent_AskNumber2_Call
	goto Route43_TrainerPokemaniacBrent_AskForNumber

Route43_PokemaniacBrentAfterBattleText:
	.string "I'd be happy just\n"
	.string "to own a single\l"
	.string "rare POKéMON.$"

Route43_TrainerPokemaniacBrent_AskNumber1_Call::
	goto Crystal_Std_AskNumber1MScript_Call

Route43_TrainerName_BRENT1:
	.string "BRENT$"

Route43_TrainerPokemaniacBrent_AskForNumber::
	@ TODO: askforphonenumber PHONE_POKEMANIAC_BRENT
	compare VAR_RESULT, 1
	goto_if_eq Route43_TrainerPokemaniacBrent_PhoneFull
	compare VAR_RESULT, 2
	goto_if_eq Route43_TrainerPokemaniacBrent_NumberDeclined
	bufferstring 0, Route43_TrainerName_BRENT1
	call Route43_TrainerPokemaniacBrent_RegisteredNumber_Call
	goto Route43_TrainerPokemaniacBrent_NumberAccepted

Route43_TrainerPokemaniacBrent_Rematch_Call::
	goto Crystal_Std_RematchMScript_Call

Route43_TrainerPokemaniacBrent_Fight3::
	goto_if_set FLAG_RESTORED_POWER_TO_KANTO, Route43_TrainerPokemaniacBrent_LoadFight3
	goto Route43_TrainerPokemaniacBrent_Fight2

Route43_TrainerPokemaniacBrent_Fight2::
	goto_if_set FLAG_BEAT_ELITE_FOUR, Route43_TrainerPokemaniacBrent_LoadFight2
	goto Route43_TrainerPokemaniacBrent_Fight1

Route43_TrainerPokemaniacBrent_Fight1::
	goto_if_set FLAG_CLEARED_ROCKET_HIDEOUT, Route43_TrainerPokemaniacBrent_LoadFight1
	goto Route43_TrainerPokemaniacBrent_LoadFight0

Route43_TrainerPokemaniacBrent_LoadFight0::
	trainerbattle_no_intro TRAINER_POKEMANIAC_BRENT_1, Crystal_Text_Empty
	@ TODO: loadmem wBrentFightCount, 1
	clearflag FLAG_ENGINE_BRENT_READY_FOR_REMATCH
	releaseall
	end

Route43_TrainerPokemaniacBrent_AskNumber2_Call::
	goto Crystal_Std_AskNumber2MScript_Call

Route43_TrainerPokemaniacBrent_PhoneFull::
	goto Crystal_Std_PhoneFullMScript

Route43_TrainerPokemaniacBrent_NumberDeclined::
	goto Crystal_Std_NumberDeclinedMScript

Route43_TrainerPokemaniacBrent_RegisteredNumber_Call::
	goto Crystal_Std_RegisteredNumberMScript_Call

Route43_TrainerPokemaniacBrent_LoadFight3::
	trainerbattle_no_intro TRAINER_POKEMANIAC_BRENT_4, Crystal_Text_Empty
	clearflag FLAG_ENGINE_BRENT_READY_FOR_REMATCH
	releaseall
	end

Route43_TrainerPokemaniacBrent_LoadFight2::
	trainerbattle_no_intro TRAINER_POKEMANIAC_BRENT_3, Crystal_Text_Empty
	@ TODO: loadmem wBrentFightCount, 3
	clearflag FLAG_ENGINE_BRENT_READY_FOR_REMATCH
	releaseall
	end

Route43_TrainerPokemaniacBrent_LoadFight1::
	trainerbattle_no_intro TRAINER_POKEMANIAC_BRENT_2, Crystal_Text_Empty
	@ TODO: loadmem wBrentFightCount, 2
	clearflag FLAG_ENGINE_BRENT_READY_FOR_REMATCH
	releaseall
	end

Route43_TrainerPokemaniacRon::
	trainerbattle_single TRAINER_POKEMANIAC_RON, Route43_PokemaniacRonSeenText, Route43_PokemaniacRonBeatenText
	goto Route43_TrainerPokemaniacRon_Script

Route43_PokemaniacRonSeenText:
	.string "Would you get\n"
	.string "this?\p"
	.string "Some {RIVAL} guy\n"
	.string "made fun of my\l"
	.string "POKéMON!\p"
	.string "Darn it! My POKé-\n"
	.string "MON's great!$"

Route43_PokemaniacRonBeatenText:
	.string "My NIDOKING did\n"
	.string "pretty right on!$"

Route43_TrainerPokemaniacRon_Script::
	message Route43_PokemaniacRonAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route43_PokemaniacRonAfterBattleText:
	.string "It's okay for\n"
	.string "people to like\p"
	.string "different types\n"
	.string "of POKéMON.\p"
	.string "POKéMON isn't just\n"
	.string "about having the\l"
	.string "most powerful one.$"

Route43_TrainerFisherMarvin::
	trainerbattle_single TRAINER_FISHER_MARVIN, Route43_FisherMarvinSeenText, Route43_FisherMarvinBeatenText
	goto Route43_TrainerFisherMarvin_Script

Route43_FisherMarvinSeenText:
	.string "I'm in a slump.\p"
	.string "Maybe it's the\n"
	.string "gear I'm using.\p"
	.string "Let's battle for a\n"
	.string "change of pace!$"

Route43_FisherMarvinBeatenText:
	.string "I lost, but I feel\n"
	.string "better anyway.$"

Route43_TrainerFisherMarvin_Script::
	message Route43_FisherMarvinAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route43_FisherMarvinAfterBattleText:
	.string "KURT's LURE BALL\n"
	.string "is the best for\p"
	.string "catching hooked\n"
	.string "POKéMON.\p"
	.string "It's much more\n"
	.string "effective than a\l"
	.string "ULTRA BALL.$"

Route43_TrainerPicnickerTiffany::
	trainerbattle_single TRAINER_PICNICKER_TIFFANY_3, Route43_PicnickerTiffanySeenText, Route43_PicnickerTiffanyBeatenText
	goto Route43_TrainerPicnickerTiffany_Script

Route43_PicnickerTiffanySeenText:
	.string "Are you going to\n"
	.string "LAKE OF RAGE too?\p"
	.string "Let's play for a \n"
	.string "little while!$"

Route43_PicnickerTiffanyBeatenText:
	.string "I played too much!$"

Route43_TrainerPicnickerTiffany_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_PICNICKER_TIFFANY
	goto_if_set FLAG_ENGINE_TIFFANY_READY_FOR_REMATCH, Route43_TrainerPicnickerTiffany_WantsBattle
	goto_if_set FLAG_ENGINE_TIFFANY_HAS_PINK_BOW, Route43_TrainerPicnickerTiffany_HasPinkBow
	@ TODO: checkcellnum PHONE_PICNICKER_TIFFANY
	goto_if_set FLAG_ENGINE_TIFFANY_HAS_PINK_BOW, Route43_TrainerPicnickerTiffany_NumberAccepted
	@ TODO: checkpoke CLEFAIRY
	goto_if_unset FLAG_ENGINE_TIFFANY_HAS_PINK_BOW, Route43_TrainerPicnickerTiffany_NoClefairy
	goto_if_set FLAG_TIFFANY_ASKED_FOR_PHONE_NUMBER, Route43_TrainerPicnickerTiffany_AskedAlready
	message Route43_PicnickerTiffanyWantsPicnicText
	waitmessage
	waitbuttonpress
	setflag FLAG_TIFFANY_ASKED_FOR_PHONE_NUMBER
	call Route43_TrainerPicnickerTiffany_AskNumber1_Call
	goto Route43_TrainerPicnickerTiffany_AskForNumber

Route43_TrainerPicnickerTiffany_WantsBattle::
	call Route43_TrainerPicnickerTiffany_Rematch_Call
	@ TODO: readmem wTiffanyFightCount
	compare VAR_RESULT, 3
	goto_if_eq Route43_TrainerPicnickerTiffany_Fight3
	compare VAR_RESULT, 2
	goto_if_eq Route43_TrainerPicnickerTiffany_Fight2
	compare VAR_RESULT, 1
	goto_if_eq Route43_TrainerPicnickerTiffany_Fight1
	compare VAR_RESULT, 0
	goto_if_eq Route43_TrainerPicnickerTiffany_LoadFight0
	goto Route43_TrainerPicnickerTiffany_Fight3

Route43_TrainerPicnickerTiffany_HasPinkBow::
	call Route43_TrainerPicnickerTiffany_Gift_Call
	giveitem ITEM_PINK_BOW, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route43_TrainerPicnickerTiffany_NoRoom
	clearflag FLAG_ENGINE_TIFFANY_HAS_PINK_BOW
	setflag FLAG_TIFFANY_GAVE_PINK_BOW
	goto Route43_TrainerPicnickerTiffany_NumberAccepted

Route43_TrainerPicnickerTiffany_NumberAccepted::
	goto Crystal_Std_NumberAcceptedFScript

Route43_TrainerPicnickerTiffany_NoClefairy::
	message Route43_PicnickerTiffanyClefairyText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route43_TrainerPicnickerTiffany_AskedAlready::
	call Route43_TrainerPicnickerTiffany_AskNumber2_Call
	goto Route43_TrainerPicnickerTiffany_AskForNumber

Route43_PicnickerTiffanyWantsPicnicText:
	.string "I'm having a pic-\n"
	.string "nic with POKéMON.\p"
	.string "Won't you join us?$"

Route43_TrainerPicnickerTiffany_AskNumber1_Call::
	goto Crystal_Std_AskNumber1FScript_Call

Route43_TrainerName_TIFFANY3:
	.string "TIFFANY$"

Route43_TrainerPicnickerTiffany_AskForNumber::
	@ TODO: askforphonenumber PHONE_PICNICKER_TIFFANY
	compare VAR_RESULT, 1
	goto_if_eq Route43_TrainerPicnickerTiffany_PhoneFull
	compare VAR_RESULT, 2
	goto_if_eq Route43_TrainerPicnickerTiffany_NumberDeclined
	bufferstring 0, Route43_TrainerName_TIFFANY3
	call Route43_TrainerPicnickerTiffany_RegisteredNumber_Call
	goto Route43_TrainerPicnickerTiffany_NumberAccepted

Route43_TrainerPicnickerTiffany_Rematch_Call::
	goto Crystal_Std_RematchFScript_Call

Route43_TrainerPicnickerTiffany_Fight3::
	goto_if_set FLAG_RESTORED_POWER_TO_KANTO, Route43_TrainerPicnickerTiffany_LoadFight3
	goto Route43_TrainerPicnickerTiffany_Fight2

Route43_TrainerPicnickerTiffany_Fight2::
	goto_if_set FLAG_BEAT_ELITE_FOUR, Route43_TrainerPicnickerTiffany_LoadFight2
	goto Route43_TrainerPicnickerTiffany_Fight1

Route43_TrainerPicnickerTiffany_Fight1::
	goto_if_set FLAG_CLEARED_RADIO_TOWER, Route43_TrainerPicnickerTiffany_LoadFight1
	goto Route43_TrainerPicnickerTiffany_LoadFight0

Route43_TrainerPicnickerTiffany_LoadFight0::
	trainerbattle_no_intro TRAINER_PICNICKER_TIFFANY_3, Crystal_Text_Empty
	@ TODO: loadmem wTiffanyFightCount, 1
	clearflag FLAG_ENGINE_TIFFANY_READY_FOR_REMATCH
	releaseall
	end

Route43_TrainerPicnickerTiffany_Gift_Call::
	goto Crystal_Std_GiftFScript_Call

Route43_TrainerPicnickerTiffany_NoRoom::
	goto Route43_TrainerPicnickerTiffany_PackFull

Route43_PicnickerTiffanyClefairyText:
	.string "Isn't my CLEFAIRY\n"
	.string "just the most\l"
	.string "adorable thing?$"

Route43_TrainerPicnickerTiffany_AskNumber2_Call::
	goto Crystal_Std_AskNumber2FScript_Call

Route43_TrainerPicnickerTiffany_PhoneFull::
	goto Crystal_Std_PhoneFullFScript

Route43_TrainerPicnickerTiffany_NumberDeclined::
	goto Crystal_Std_NumberDeclinedFScript

Route43_TrainerPicnickerTiffany_RegisteredNumber_Call::
	goto Crystal_Std_RegisteredNumberFScript_Call

Route43_TrainerPicnickerTiffany_LoadFight3::
	trainerbattle_no_intro TRAINER_PICNICKER_TIFFANY_4, Crystal_Text_Empty
	clearflag FLAG_ENGINE_TIFFANY_READY_FOR_REMATCH
	releaseall
	end

Route43_TrainerPicnickerTiffany_LoadFight2::
	trainerbattle_no_intro TRAINER_PICNICKER_TIFFANY_2, Crystal_Text_Empty
	@ TODO: loadmem wTiffanyFightCount, 3
	clearflag FLAG_ENGINE_TIFFANY_READY_FOR_REMATCH
	releaseall
	end

Route43_TrainerPicnickerTiffany_LoadFight1::
	trainerbattle_no_intro TRAINER_PICNICKER_TIFFANY_1, Crystal_Text_Empty
	@ TODO: loadmem wTiffanyFightCount, 2
	clearflag FLAG_ENGINE_TIFFANY_READY_FOR_REMATCH
	releaseall
	end

Route43_TrainerPicnickerTiffany_PackFull::
	goto Crystal_Std_PackFullFScript

Route43_TrainerCamperSpencer::
	trainerbattle_single TRAINER_CAMPER_SPENCER, Route43_CamperSpencerSeenText, Route43_CamperSpencerBeatenText
	goto Route43_TrainerCamperSpencer_Script

Route43_CamperSpencerSeenText:
	.string "I can do so much\n"
	.string "with my POKéMON--\l"
	.string "it's super-fun!$"

Route43_CamperSpencerBeatenText:
	.string "Losing isn't fun\n"
	.string "at all…$"

Route43_TrainerCamperSpencer_Script::
	message Route43_CamperSpencerAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route43_CamperSpencerAfterBattleText:
	.string "What is going on\n"
	.string "at LAKE OF RAGE?\p"
	.string "We were planning\n"
	.string "to camp there.$"

Route43Sign1_Text_0:
	.string "ROUTE 43\p"
	.string "LAKE OF RAGE -\n"
	.string "MAHOGANY TOWN$"

Route43TrainerTips_Text_0:
	.string "TRAINER TIPS\p"
	.string "All POKéMON have\n"
	.string "pros and cons\p"
	.string "depending on their\n"
	.string "types.\p"
	.string "If their types\n"
	.string "differ, a higher-\p"
	.string "level POKéMON may\n"
	.string "lose in battle.\p"
	.string "Learn which types\n"
	.string "are strong and\p"
	.string "weak against your\n"
	.string "POKéMON's type.$"
