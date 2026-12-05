Route40_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route40MonicaCallback_Callback
	.byte 0


Route40Lass1Script::
	msgbox Route40Lass1Script_Text_0, MSGBOX_NPC
	return


Route40Lass2Script::
	msgbox Route40Lass2Script_Text_0, MSGBOX_NPC
	return


Route40StandingYoungsterScript::
	msgbox Route40StandingYoungsterScript_Text_0, MSGBOX_NPC
	return


Route40Sign::
	msgbox Route40Sign_Text_0, MSGBOX_SIGN
	return


Route40MonicaCallback_Callback::
	clearflag FLAG_BATTLE_TOWER_OPEN_CIVILIANS
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 1
	goto_if_eq Route40MonicaCallback_MonicaAppears_Callback
	setflag FLAG_ROUTE_40_MONICA_OF_MONDAY
	end

Route40MonicaCallback_MonicaAppears_Callback::
	clearflag FLAG_ROUTE_40_MONICA_OF_MONDAY
	end

Route40_TrainerSwimmermSimon::
	trainerbattle_single TRAINER_SWIMMER_M_SIMON, Route40_SwimmermSimonSeenText, Route40_SwimmermSimonBeatenText
	goto Route40_TrainerSwimmermSimon_Script

Route40_SwimmermSimonSeenText:
	.string "You have to warm\n"
	.string "up before going\l"
	.string "into the water.\p"
	.string "That's basic.$"

Route40_SwimmermSimonBeatenText:
	.string "OK! Uncle! I give!$"

Route40_TrainerSwimmermSimon_Script::
	message Route40_SwimmermSimonAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route40_SwimmermSimonAfterBattleText:
	.string "CIANWOOD CITY is\n"
	.string "a good distance\l"
	.string "away from here.$"

Route40_TrainerSwimmermRandall::
	trainerbattle_single TRAINER_SWIMMER_M_RANDALL, Route40_SwimmermRandallSeenText, Route40_SwimmermRandallBeatenText
	goto Route40_TrainerSwimmermRandall_Script

Route40_SwimmermRandallSeenText:
	.string "Hey, you're young\n"
	.string "and fit!\p"
	.string "Don't ride your\n"
	.string "POKéMON! Swim!$"

Route40_SwimmermRandallBeatenText:
	.string "Uh-oh. I lost…$"

Route40_TrainerSwimmermRandall_Script::
	message Route40_SwimmermRandallAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route40_SwimmermRandallAfterBattleText:
	.string "Swimming exercises\n"
	.string "your entire body.\l"
	.string "It's healthy.$"

Route40_TrainerSwimmerfElaine::
	trainerbattle_single TRAINER_SWIMMER_F_ELAINE, Route40_SwimmerfElaineSeenText, Route40_SwimmerfElaineBeatenText
	goto Route40_TrainerSwimmerfElaine_Script

Route40_SwimmerfElaineSeenText:
	.string "Are you going to\n"
	.string "CIANWOOD?\p"
	.string "How about a quick\n"
	.string "battle first?$"

Route40_SwimmerfElaineBeatenText:
	.string "I lost that one!$"

Route40_TrainerSwimmerfElaine_Script::
	message Route40_SwimmerfElaineAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route40_SwimmerfElaineAfterBattleText:
	.string "I'd say I'm a bet-\n"
	.string "ter swimmer than\l"
	.string "you. Yeah!$"

Route40_TrainerSwimmerfPaula::
	trainerbattle_single TRAINER_SWIMMER_F_PAULA, Route40_SwimmerfPaulaSeenText, Route40_SwimmerfPaulaBeatenText
	goto Route40_TrainerSwimmerfPaula_Script

Route40_SwimmerfPaulaSeenText:
	.string "No inner tube for\n"
	.string "me.\p"
	.string "I'm hanging on to\n"
	.string "a sea POKéMON!$"

Route40_SwimmerfPaulaBeatenText:
	.string "Ooh, I'm feeling\n"
	.string "dizzy!$"

Route40_TrainerSwimmerfPaula_Script::
	message Route40_SwimmerfPaulaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route40_SwimmerfPaulaAfterBattleText:
	.string "While I float like\n"
	.string "this, the waves\l"
	.string "carry me along.$"

Route40Rock::
	lock
	goto Crystal_Std_SmashRockScript

Route40_MonicaScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_SHARP_BEAK_FROM_MONICA, Route40_MonicaScript_Monday
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 1
	goto_if_ne Route40_MonicaScript_NotMonday
	goto_if_set FLAG_MET_MONICA_OF_MONDAY, Route40_MonicaScript_MetMonica
	message Route40_MeetMonicaText
	waitmessage
	waitbuttonpress
	setflag FLAG_MET_MONICA_OF_MONDAY
	goto Route40_MonicaScript_MetMonica

Route40_MonicaScript_Monday::
	message Route40_MonicaMondayText
	waitmessage
	waitbuttonpress
	goto Route40_MonicaScript_done

Route40_MonicaScript_NotMonday::
	message Route40_MonicaNotMondayText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route40_MonicaScript_MetMonica::
	message Route40_MonicaGivesGiftText
	waitmessage
	waitbuttonpress
	giveitem ITEM_SHARP_BEAK, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route40_MonicaScript_done
	setflag FLAG_GOT_SHARP_BEAK_FROM_MONICA
	message Route40_MonicaGaveGiftText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route40_MeetMonicaText:
	.string "MONICA: Glad to\n"
	.string "meet you. I'm\p"
	.string "MONICA of Monday.$"

Route40_MonicaMondayText:
	.string "MONICA: My broth-\n"
	.string "ers and sisters\p"
	.string "are all over the\n"
	.string "place.\p"
	.string "See if you could\n"
	.string "find them all!$"

Route40_MonicaScript_done::
	closemessage
	releaseall
	end

Route40_MonicaNotMondayText:
	.string "MONICA: I don't\n"
	.string "think today is\l"
	.string "Monday. How sad…$"

Route40_MonicaGivesGiftText:
	.string "As a token of our\n"
	.string "friendship, I have\l"
	.string "a gift for you!$"

Route40_MonicaGaveGiftText:
	.string "MONICA: It's an\n"
	.string "item that raises\p"
	.string "the power of fly-\n"
	.string "ing-type moves.\p"
	.string "You should equip a\n"
	.string "bird POKéMON with\l"
	.string "that item.$"

Route40PokefanMScript::
	lock
	@ TODO(link): special CheckMobileAdapterStatusSpecial
	compare VAR_RESULT, FALSE
	goto_if_ne Route40PokefanMScript_mobile
	faceplayer
	message Route40PokefanMText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route40PokefanMScript_mobile::
	faceplayer
	message Route40PokefanMText_Mobile
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route40PokefanMText:
	.string "Hm! There's a big\n"
	.string "building up ahead!\p"
	.string "What is it?$"

Route40PokefanMText_Mobile:
	.string "Hm! Look at all\n"
	.string "those serious-\l"
	.string "looking trainers\l"
	.string "streaming in.\p"
	.string "What? What?$"

Route40Lass1Script_Text_0:
	.string "Although you can't\n"
	.string "see it from here,\p"
	.string "CIANWOOD is across\n"
	.string "the sea.$"

Route40Lass2Script_Text_0:
	.string "I came to OLIVINE\n"
	.string "by ship to see the\p"
	.string "sights and soak up\n"
	.string "the atmosphere.\p"
	.string "Being a port, it\n"
	.string "feels so different\l"
	.string "from a big city.$"

Route40StandingYoungsterScript_Text_0:
	.string "Have you gone to\n"
	.string "the BATTLE TOWER?\p"
	.string "I think a lot of\n"
	.string "tough trainers\p"
	.string "have gathered\n"
	.string "there already.\p"
	.string "But since you have\n"
	.string "so many BADGES,\p"
	.string "you shouldn't do\n"
	.string "badly at all.$"

Route40Sign_Text_0:
	.string "ROUTE 40\p"
	.string "CIANWOOD CITY -\n"
	.string "OLIVINE CITY$"
