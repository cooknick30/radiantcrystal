CeladonGym_MapScripts::
	.byte 0


CeladonGymErikaScript::
	lock
	faceplayer
	goto_if_set FLAG_ENGINE_RAINBOWBADGE, CeladonGymErikaScript_FightDone
	message CeladonGym_ErikaBeforeBattleText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_ERIKA, CeladonGym_ErikaBeatenText
	setflag FLAG_BEAT_ERIKA
	settrainerflag TRAINER_LASS_MICHELLE
	settrainerflag TRAINER_PICNICKER_TANYA
	settrainerflag TRAINER_BEAUTY_JULIA
	settrainerflag TRAINER_TWINS_JOANDZOE_2
	message CeladonGym_PlayerReceivedRainbowBadgeText
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	setflag FLAG_ENGINE_RAINBOWBADGE
	goto CeladonGymErikaScript_FightDone

CeladonGymErikaScript_FightDone::
	goto_if_set FLAG_GOT_TM19_GIGA_DRAIN, CeladonGymErikaScript_GotGigaDrain
	message CeladonGym_ErikaExplainTMText
	waitmessage
	waitbuttonpress
	giveitem ITEM_TM19_GIGA_DRAIN, 1
	compare VAR_RESULT, FALSE
	goto_if_eq CeladonGymErikaScript_GotGigaDrain
	setflag FLAG_GOT_TM19_GIGA_DRAIN
	goto CeladonGymErikaScript_GotGigaDrain

CeladonGym_ErikaBeforeBattleText:
	.string "ERIKA: Hello…\n"
	.string "Lovely weather,\p"
	.string "isn't it?\n"
	.string "It's so pleasant…\p"
	.string "…I'm afraid I may\n"
	.string "doze off…\p"
	.string "My name is ERIKA.\n"
	.string "I am the LEADER of\l"
	.string "CELADON GYM.\p"
	.string "…Oh? All the way\n"
	.string "from JOHTO, you\l"
	.string "say? How nice…\p"
	.string "Oh. I'm sorry, I\n"
	.string "didn't realize\p"
	.string "that you wished to\n"
	.string "challenge me.\p"
	.string "Very well, but I\n"
	.string "shall not lose.$"

CeladonGym_ErikaBeatenText:
	.string "ERIKA: Oh!\n"
	.string "I concede defeat…\p"
	.string "You are remarkably\n"
	.string "strong…\p"
	.string "I shall give you\n"
	.string "RAINBOWBADGE…$"

CeladonGym_PlayerReceivedRainbowBadgeText:
	.string "{PLAYER} received\n"
	.string "RAINBOWBADGE.$"

CeladonGymErikaScript_GotGigaDrain::
	message CeladonGym_ErikaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeladonGym_ErikaExplainTMText:
	.string "ERIKA: That was a\n"
	.string "delightful match.\p"
	.string "I felt inspired.\n"
	.string "Please, I wish you\l"
	.string "to have this TM.\p"
	.string "It is GIGA DRAIN.\p"
	.string "It is a wonderful\n"
	.string "move that drains\p"
	.string "half the damage it\n"
	.string "inflicts to heal\l"
	.string "your POKéMON.\p"
	.string "Please use it if\n"
	.string "it pleases you…$"

CeladonGym_ErikaAfterBattleText:
	.string "ERIKA: Losing\n"
	.string "leaves a bitter\l"
	.string "aftertaste…\p"
	.string "But knowing that\n"
	.string "there are strong\p"
	.string "trainers spurs me\n"
	.string "to do better…$"

CeladonGym_TrainerLassMichelle::
	trainerbattle_single TRAINER_LASS_MICHELLE, CeladonGym_LassMichelleSeenText, CeladonGym_LassMichelleBeatenText
	goto CeladonGym_TrainerLassMichelle_Script

CeladonGym_LassMichelleSeenText:
	.string "Do you think a\n"
	.string "girls-only GYM\l"
	.string "is rare?$"

CeladonGym_LassMichelleBeatenText:
	.string "Oh, bleah!$"

CeladonGym_TrainerLassMichelle_Script::
	message CeladonGym_LassMichelleAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeladonGym_LassMichelleAfterBattleText:
	.string "I just got care-\n"
	.string "less, that's all!$"

CeladonGym_TrainerPicnickerTanya::
	trainerbattle_single TRAINER_PICNICKER_TANYA, CeladonGym_PicnickerTanyaSeenText, CeladonGym_PicnickerTanyaBeatenText
	goto CeladonGym_TrainerPicnickerTanya_Script

CeladonGym_PicnickerTanyaSeenText:
	.string "Oh, a battle?\n"
	.string "That's kind of\l"
	.string "scary, but OK!$"

CeladonGym_PicnickerTanyaBeatenText:
	.string "Oh, that's it?$"

CeladonGym_TrainerPicnickerTanya_Script::
	message CeladonGym_PicnickerTanyaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeladonGym_PicnickerTanyaAfterBattleText:
	.string "Oh, look at all\n"
	.string "your BADGES. No\p"
	.string "wonder I couldn't\n"
	.string "win!$"

CeladonGym_TrainerBeautyJulia::
	trainerbattle_single TRAINER_BEAUTY_JULIA, CeladonGym_BeautyJuliaSeenText, CeladonGym_BeautyJuliaBeatenText
	goto CeladonGym_TrainerBeautyJulia_Script

CeladonGym_BeautyJuliaSeenText:
	.string "Were you looking\n"
	.string "at these flowers\l"
	.string "or at me?$"

CeladonGym_BeautyJuliaBeatenText:
	.string "How annoying!$"

CeladonGym_TrainerBeautyJulia_Script::
	message CeladonGym_BeautyJuliaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeladonGym_BeautyJuliaAfterBattleText:
	.string "How do I go about\n"
	.string "becoming ladylike\l"
	.string "like ERIKA?$"

CeladonGym_TrainerTwinsJoAndZoe1::
	trainerbattle_single TRAINER_TWINS_JOANDZOE_1, CeladonGym_TwinsJoAndZoe1SeenText, CeladonGym_TwinsJoAndZoe1BeatenText
	goto CeladonGym_TrainerTwinsJoAndZoe1_Script

CeladonGym_TwinsJoAndZoe1SeenText:
	.string "We'll show you\n"
	.string "POKéMON moves that\l"
	.string "ERIKA taught us!$"

CeladonGym_TwinsJoAndZoe1BeatenText:
	.string "Oh… We lost…$"

CeladonGym_TrainerTwinsJoAndZoe1_Script::
	message CeladonGym_TwinsJoAndZoe1AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeladonGym_TwinsJoAndZoe1AfterBattleText:
	.string "ERIKA will get you\n"
	.string "back for us!$"

CeladonGym_TrainerTwinsJoAndZoe2::
	trainerbattle_single TRAINER_TWINS_JOANDZOE_2, CeladonGym_TwinsJoAndZoe2SeenText, CeladonGym_TwinsJoAndZoe2BeatenText
	goto CeladonGym_TrainerTwinsJoAndZoe2_Script

CeladonGym_TwinsJoAndZoe2SeenText:
	.string "We're going to\n"
	.string "protect ERIKA!$"

CeladonGym_TwinsJoAndZoe2BeatenText:
	.string "We couldn't win…$"

CeladonGym_TrainerTwinsJoAndZoe2_Script::
	message CeladonGym_TwinsJoAndZoe2AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeladonGym_TwinsJoAndZoe2AfterBattleText:
	.string "ERIKA is much,\n"
	.string "much stronger!$"

CeladonGymStatue::
	lockall
	goto_if_set FLAG_ENGINE_RAINBOWBADGE, CeladonGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

CeladonGym_TrainerName_ERIKA1:
	.string "ERIKA$"

CeladonGymStatue_Beaten::
	bufferstring 1, CeladonGym_TrainerName_ERIKA1
	goto Crystal_Std_GymStatue2Script
