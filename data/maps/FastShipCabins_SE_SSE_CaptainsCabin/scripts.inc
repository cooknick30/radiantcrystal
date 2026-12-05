FastShipCabins_SE_SSE_CaptainsCabin_MapScripts::
	.byte 0


FastShipCabins_SE_SSE_CaptainsCabin_SSAquaCaptain::
	lock
	faceplayer
	goto_if_set FLAG_FAST_SHIP_FIRST_TIME, FastShipCabins_SE_SSE_CaptainsCabin_SSAquaCaptain_LaterTrip
	message FastShipCabins_SE_SSE_CaptainsCabin_SSAquaCaptainExhaustingText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaCaptain_LaterTrip::
	message FastShipCabins_SE_SSE_CaptainsCabin_SSAquaCaptainHowDoYouLikeText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaCaptainExhaustingText:
	.string "Whew! Thanks for\n"
	.string "coming along.\p"
	.string "Keeping that lit-\n"
	.string "tle girl amused\l"
	.string "was exhausting.$"

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaCaptainHowDoYouLikeText:
	.string "How do you like\n"
	.string "S.S.AQUA's ride?\p"
	.string "She practically\n"
	.string "skates across the\l"
	.string "waves.$"

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGrandpa::
	lock
	faceplayer
	goto_if_set FLAG_GOT_METAL_COAT_FROM_GRANDPA_ON_SS_AQUA, FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGotMetalCoat
	goto_if_set FLAG_FAST_SHIP_CABINS_SE_SSE_CAPTAINS_CABIN_TWIN_2, FastShipCabins_SE_SSE_CaptainsCabin_SSAquaFoundGranddaughter
	message FastShipCabins_SE_SSE_CaptainsCabin_SSAquaCantFindGranddaughterText
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_SCENE_FAST_SHIP_1F, SCENE_FASTSHIP1F_NOOP
	releaseall
	end

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGotMetalCoat::
	message FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGrandpaTravellingText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaFoundGranddaughter::
	message FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGrandpaHaveThisText
	waitmessage
	waitbuttonpress
	giveitem ITEM_METAL_COAT, 1
	compare VAR_RESULT, FALSE
	goto_if_eq FastShipCabins_SE_SSE_CaptainsCabin_SSAquaFoundGranddaughter_NoRoom
	setflag FLAG_GOT_METAL_COAT_FROM_GRANDPA_ON_SS_AQUA
	goto FastShipCabins_SE_SSE_CaptainsCabin_SSAquaFoundGranddaughter_NoRoom

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaCantFindGranddaughterText:
	.string "Oh, hello…\p"
	.string "I still can't find\n"
	.string "my granddaughter.\p"
	.string "If she's on the\n"
	.string "ship, that's OK.\p"
	.string "She's an energetic\n"
	.string "child, so she may\p"
	.string "be bugging some-\n"
	.string "one. I'm worried…$"

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGrandpaTravellingText:
	.string "We're traveling\n"
	.string "around the world.$"

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGrandpaHaveThisText:
	.string "I know! I'd like\n"
	.string "you to have this!$"

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaFoundGranddaughter_NoRoom::
	closemessage
	releaseall
	end

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterAfter::
	lock
	faceplayer
	message FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterHadFunText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterHadFunText:
	.string "I had lots of fun\n"
	.string "playing!$"

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterBefore::
	lock
	turnobject 4, DIR_EAST
	message FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterCaptainPlayWithMeText
	waitmessage
	waitbuttonpress
	closemessage
	faceplayer
	message FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterHasToFindGrandpaText
	waitmessage
	waitbuttonpress
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject 4
	applymovement OBJ_EVENT_ID_PLAYER, FastShipCabins_SE_SSE_CaptainsCabin_SSAquaCaptainsCabinWarpsToGrandpasCabinMovement
	waitmovement 0
	setobjectxyperm 3, 3, 19
	clearflag FLAG_FAST_SHIP_CABINS_SE_SSE_CAPTAINS_CABIN_TWIN_1
	addobject 3
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	turnobject 3, DIR_NORTH
	fadescreen FADE_FROM_BLACK
	turnobject 2, DIR_SOUTH
	applymovement 2, Crystal_Movement_EmoteShock
	waitmovement 0
	applymovement 3, FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterEntersCabinMovement
	waitmovement 0
	turnobject 2, DIR_EAST
	checkplayergender
	compare VAR_RESULT, FALSE
	goto_if_ne FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterBefore_PlayerIsFemale
	message FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterWasPlayingMText
	waitmessage
	waitbuttonpress
	closemessage
	goto FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterBefore_cont

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterCaptainPlayWithMeText:
	.string "CAPTAIN, play with\n"
	.string "me, please?\p"
	.string "I'm bored! I want\n"
	.string "to play more!$"

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterHasToFindGrandpaText:
	.string "Hi! Will you play\n"
	.string "with me?\p"
	.string "…Oh!\p"
	.string "Grandpa's worried\n"
	.string "about me?\p"
	.string "I have to go!\p"
	.string "I have to go find\n"
	.string "Grandpa!$"

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaCaptainsCabinWarpsToGrandpasCabinMovement:
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterEntersCabinMovement:
	walk_up
	walk_up
	face_left
	step_end

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterBefore_PlayerIsFemale::
	message FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterWasPlayingFText
	waitmessage
	waitbuttonpress
	closemessage
	goto FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterBefore_cont

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterWasPlayingMText:
	.string "Grandpa, here I\n"
	.string "am! I was playing\p"
	.string "with the CAPTAIN\n"
	.string "and this guy!$"

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterBefore_cont::
	turnobject 4, DIR_SOUTH
	applymovement 2, FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGrandpaApproachesPlayerMovement
	waitmovement 0
	message FastShipCabins_SE_SSE_CaptainsCabin_SSAquaEntertainedGranddaughterText
	waitmessage
	waitbuttonpress
	setflag FLAG_VERMILION_PORT_SAILOR_AT_GANGWAY
	setvar VAR_SCENE_FAST_SHIP_1F, SCENE_FASTSHIP1F_NOOP
	goto FastShipCabins_SE_SSE_CaptainsCabin_SSAquaMetalCoatAndDocking

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterWasPlayingFText:
	.string "Grandpa, here I\n"
	.string "am! I was playing\p"
	.string "with the CAPTAIN\n"
	.string "and this big girl!$"

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGrandpaApproachesPlayerMovement:
	walk_down
	step_end

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaEntertainedGranddaughterText:
	.string "{PLAYER}, was it?\n"
	.string "I heard you enter-\l"
	.string "tained my grand-\l"
	.string "daughter.\p"
	.string "I want to thank\n"
	.string "you for that.$"

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaMetalCoatAndDocking::
	message FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGrandpaHaveThisText
	waitmessage
	waitbuttonpress
	giveitem ITEM_METAL_COAT, 1
	compare VAR_RESULT, FALSE
	goto_if_eq FastShipCabins_SE_SSE_CaptainsCabin_SSAquaMetalCoatAndDocking_NoRoom
	setflag FLAG_GOT_METAL_COAT_FROM_GRANDPA_ON_SS_AQUA
	goto FastShipCabins_SE_SSE_CaptainsCabin_SSAquaMetalCoatAndDocking_NoRoom

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaMetalCoatAndDocking_NoRoom::
	closemessage
	waitse
	playse SE_DING_DONG
	delay 60
	message FastShipCabins_SE_SSE_CaptainsCabin_SSAquaHasArrivedVermilionText
	waitmessage
	waitbuttonpress
	setflag FLAG_FAST_SHIP_HAS_ARRIVED
	setflag FLAG_FAST_SHIP_FOUND_GIRL
	closemessage
	releaseall
	end

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaHasArrivedVermilionText:
	.string "FAST SHIP S.S.AQUA\n"
	.string "has arrived in\l"
	.string "VERMILION CITY.$"

FastShipCabins_SE_SSE_CaptainsCabin_TrainerPokefanmColin::
	trainerbattle_single TRAINER_POKEFAN_M_COLIN, FastShipCabins_SE_SSE_CaptainsCabin_PokefanmColinSeenText, FastShipCabins_SE_SSE_CaptainsCabin_PokefanmColinBeatenText
	goto FastShipCabins_SE_SSE_CaptainsCabin_TrainerPokefanmColin_Script

FastShipCabins_SE_SSE_CaptainsCabin_PokefanmColinSeenText:
	.string "Hey, kid! Want to\n"
	.string "battle with me?$"

FastShipCabins_SE_SSE_CaptainsCabin_PokefanmColinBeatenText:
	.string "You're strong!$"

FastShipCabins_SE_SSE_CaptainsCabin_TrainerPokefanmColin_Script::
	message FastShipCabins_SE_SSE_CaptainsCabin_PokefanmColinAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipCabins_SE_SSE_CaptainsCabin_PokefanmColinAfterBattleText:
	.string "You're traveling\n"
	.string "all alone?\p"
	.string "Isn't your mom\n"
	.string "worried?$"

FastShipCabins_SE_SSE_CaptainsCabin_TrainerTwinsMegandpeg1::
	trainerbattle_single TRAINER_TWINS_MEGANDPEG_1, FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg1SeenText, FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg1BeatenText
	goto FastShipCabins_SE_SSE_CaptainsCabin_TrainerTwinsMegandpeg1_Script

FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg1SeenText:
	.string "You think I'm a\n"
	.string "baby?\l"
	.string "That's not fair!$"

FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg1BeatenText:
	.string "Oh! We lost!$"

FastShipCabins_SE_SSE_CaptainsCabin_TrainerTwinsMegandpeg1_Script::
	message FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg1AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg1AfterBattleText:
	.string "Baby is a rude\n"
	.string "name to call us\l"
	.string "girls!$"

FastShipCabins_SE_SSE_CaptainsCabin_TrainerTwinsMegandpeg2::
	trainerbattle_single TRAINER_TWINS_MEGANDPEG_2, FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg2SeenText, FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg2BeatenText
	goto FastShipCabins_SE_SSE_CaptainsCabin_TrainerTwinsMegandpeg2_Script

FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg2SeenText:
	.string "I'm not a baby!\p"
	.string "That's not nice to\n"
	.string "say to a lady!$"

FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg2BeatenText:
	.string "Oh! We lost!$"

FastShipCabins_SE_SSE_CaptainsCabin_TrainerTwinsMegandpeg2_Script::
	message FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg2AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg2AfterBattleText:
	.string "Sometimes, kids\n"
	.string "are smarter than\l"
	.string "grown-ups!$"

FastShipCabins_SE_SSE_CaptainsCabin_TrainerPsychicRodney::
	trainerbattle_single TRAINER_PSYCHIC_RODNEY, FastShipCabins_SE_SSE_CaptainsCabin_PsychicRodneySeenText, FastShipCabins_SE_SSE_CaptainsCabin_PsychicRodneyBeatenText
	goto FastShipCabins_SE_SSE_CaptainsCabin_TrainerPsychicRodney_Script

FastShipCabins_SE_SSE_CaptainsCabin_PsychicRodneySeenText:
	.string "Ssh! My brain is\n"
	.string "picking up radio\l"
	.string "signals!$"

FastShipCabins_SE_SSE_CaptainsCabin_PsychicRodneyBeatenText:
	.string "…I hear some-\n"
	.string "thing!$"

FastShipCabins_SE_SSE_CaptainsCabin_TrainerPsychicRodney_Script::
	message FastShipCabins_SE_SSE_CaptainsCabin_PsychicRodneyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipCabins_SE_SSE_CaptainsCabin_PsychicRodneyAfterBattleText:
	.string "I get it. You can\n"
	.string "hear JOHTO's radio\l"
	.string "on the FAST SHIP.$"

FastShipCabins_SE_SSE_CaptainsCabin_TrainerPokefanmJeremy::
	trainerbattle_single TRAINER_POKEFAN_M_JEREMY, FastShipCabins_SE_SSE_CaptainsCabin_PokefanmJeremySeenText, FastShipCabins_SE_SSE_CaptainsCabin_PokefanmJeremyBeatenText
	goto FastShipCabins_SE_SSE_CaptainsCabin_TrainerPokefanmJeremy_Script

FastShipCabins_SE_SSE_CaptainsCabin_PokefanmJeremySeenText:
	.string "What do you think?\n"
	.string "My POKéMON are\l"
	.string "beautiful, yes?$"

FastShipCabins_SE_SSE_CaptainsCabin_PokefanmJeremyBeatenText:
	.string "Oh, no! My beauti-\n"
	.string "ful POKéMON!$"

FastShipCabins_SE_SSE_CaptainsCabin_TrainerPokefanmJeremy_Script::
	message FastShipCabins_SE_SSE_CaptainsCabin_PokefanmJeremyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipCabins_SE_SSE_CaptainsCabin_PokefanmJeremyAfterBattleText:
	.string "I must go to the\n"
	.string "POKéMON SALON and\l"
	.string "fix them up nice!$"

FastShipCabins_SE_SSE_CaptainsCabin_TrainerPokefanfGeorgia::
	trainerbattle_single TRAINER_POKEFAN_F_GEORGIA, FastShipCabins_SE_SSE_CaptainsCabin_PokefanfGeorgiaSeenText, FastShipCabins_SE_SSE_CaptainsCabin_PokefanfGeorgiaBeatenText
	goto FastShipCabins_SE_SSE_CaptainsCabin_TrainerPokefanfGeorgia_Script

FastShipCabins_SE_SSE_CaptainsCabin_PokefanfGeorgiaSeenText:
	.string "I'm going to shop\n"
	.string "at the DEPT.STORE\l"
	.string "and then…$"

FastShipCabins_SE_SSE_CaptainsCabin_PokefanfGeorgiaBeatenText:
	.string "What was I going\n"
	.string "to do?$"

FastShipCabins_SE_SSE_CaptainsCabin_TrainerPokefanfGeorgia_Script::
	message FastShipCabins_SE_SSE_CaptainsCabin_PokefanfGeorgiaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipCabins_SE_SSE_CaptainsCabin_PokefanfGeorgiaAfterBattleText:
	.string "Oh, yes! I have to\n"
	.string "get my POKéMON out\l"
	.string "of DAY-CARE!$"

FastShipCabins_SE_SSE_CaptainsCabin_TrainerSupernerdShawn::
	trainerbattle_single TRAINER_SUPER_NERD_SHAWN, FastShipCabins_SE_SSE_CaptainsCabin_SupernerdShawnSeenText, FastShipCabins_SE_SSE_CaptainsCabin_SupernerdShawnBeatenText
	goto FastShipCabins_SE_SSE_CaptainsCabin_TrainerSupernerdShawn_Script

FastShipCabins_SE_SSE_CaptainsCabin_SupernerdShawnSeenText:
	.string "What kinds of POKé\n"
	.string "BALLS do you have\l"
	.string "with you?$"

FastShipCabins_SE_SSE_CaptainsCabin_SupernerdShawnBeatenText:
	.string "Wait! Stop! Don't!\n"
	.string "Please!$"

FastShipCabins_SE_SSE_CaptainsCabin_TrainerSupernerdShawn_Script::
	message FastShipCabins_SE_SSE_CaptainsCabin_SupernerdShawnAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FastShipCabins_SE_SSE_CaptainsCabin_SupernerdShawnAfterBattleText:
	.string "You should use the\n"
	.string "right BALLS to fit\l"
	.string "the situation.$"

FastShipCabins_SE_SSE_CaptainsCabin_FastShipCaptainsCabinTrashcan::
	lockall
	goto Crystal_Std_TrashCanScript
