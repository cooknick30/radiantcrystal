SlowpokeWell_B1F_MapScripts::
	.byte 0


SlowpokeWellB1FKurtScript::
	msgbox SlowpokeWellB1FKurtScript_Text_0, MSGBOX_NPC
	return


SlowpokeWellB1FSuperPotion::
	finditem ITEM_SUPER_POTION
	return


SlowpokeWellB1F_TrainerGruntM29::
	trainerbattle_single TRAINER_ROCKET_SLOWPOKE_WELL_1, SlowpokeWellB1F_GruntM29SeenText, SlowpokeWellB1F_GruntM29BeatenText
	goto SlowpokeWellB1F_TrainerGruntM29_Script

SlowpokeWellB1F_GruntM29SeenText:
	.string "Darn! I was stand-\n"
	.string "ing guard up top\p"
	.string "when some old coot\n"
	.string "yelled at me.\p"
	.string "He startled me so\n"
	.string "much that I fell\l"
	.string "down here.\p"
	.string "I think I'll vent\n"
	.string "my anger by taking\l"
	.string "it out on you!$"

SlowpokeWellB1F_GruntM29BeatenText:
	.string "Arrgh! This is NOT\n"
	.string "my day!$"

SlowpokeWellB1F_TrainerGruntM29_Script::
	message SlowpokeWellB1F_GruntM29AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SlowpokeWellB1F_GruntM29AfterBattleText:
	.string "Sure, we've been\n"
	.string "hacking the tails\p"
	.string "off SLOWPOKE and\n"
	.string "selling them.\p"
	.string "Everything we do\n"
	.string "is for profit.\p"
	.string "That's right!\n"
	.string "We're TEAM ROCKET,\p"
	.string "and we'll do any-\n"
	.string "thing for money!$"

SlowpokeWellB1F_TrainerGruntM1::
	trainerbattle_single TRAINER_ROCKET_SLOWPOKE_WELL_BOSS, SlowpokeWellB1F_GruntM1SeenText, SlowpokeWellB1F_GruntM1BeatenText
	goto SlowpokeWellB1F_TrainerGruntM1_Script

SlowpokeWellB1F_GruntM1SeenText:
	.string "What do you want?\p"
	.string "If you interrupt\n"
	.string "our work, don't\l"
	.string "expect any mercy!$"

SlowpokeWellB1F_GruntM1BeatenText:
	.string "You did OK today,\n"
	.string "but wait till next\l"
	.string "time!$"

SlowpokeWellB1F_TrainerGruntM1_Script::
	message SlowpokeWellB1F_TrainerGruntM1WhenTalkText
	waitmessage
	waitbuttonpress
	closemessage
	@ TODO: special FadeOutToBlack
	removeobject 1
	removeobject 2
	removeobject 3
	removeobject 4
	delay 30
	@ TODO: special FadeInFromBlack
	removeobject 7
	setobjectxyperm 7, 11, 6
	clearflag FLAG_SLOWPOKE_WELL_KURT
	addobject 7
	applymovement 7, SlowpokeWellB1F_KurtSlowpokeWellVictoryMovementData
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	message SlowpokeWellB1F_KurtLeaveSlowpokeWellText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_CLEARED_SLOWPOKE_WELL
	@ variablesprite SPRITE_AZALEA_ROCKET, SPRITE_RIVAL: variable sprites keep their first look for now
	setvar VAR_SCENE_AZALEA_TOWN, SCENE_AZALEATOWN_RIVAL_BATTLE
	clearflag FLAG_ILEX_FOREST_APPRENTICE
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	setflag FLAG_CHARCOAL_KILN_FARFETCH_D
	setflag FLAG_CHARCOAL_KILN_APPRENTICE
	setflag FLAG_SLOWPOKE_WELL_SLOWPOKES
	setflag FLAG_SLOWPOKE_WELL_KURT
	clearflag FLAG_AZALEA_TOWN_SLOWPOKES
	clearflag FLAG_KURTS_HOUSE_SLOWPOKE
	clearflag FLAG_KURTS_HOUSE_KURT_1
	fadescreen FADE_TO_WHITE
	special HealPlayerParty
	delay 30
	warp MAP_AZALEA_TOWN_KURTS_HOUSE, 255, 3, 3
	waitstate
	releaseall
	end

SlowpokeWellB1F_TrainerGruntM1WhenTalkText:
	.string "Yeah, TEAM ROCKET\n"
	.string "was broken up\l"
	.string "three years ago.\p"
	.string "But we continued\n"
	.string "our activities\l"
	.string "underground.\p"
	.string "Now you can have\n"
	.string "fun watching us\l"
	.string "stir up trouble!$"

SlowpokeWellB1F_KurtSlowpokeWellVictoryMovementData:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	delay_8
	delay_8
	delay_8
	walk_left
	walk_up
	walk_up
	delay_8
	delay_8
	delay_8
	face_left
	step_end

SlowpokeWellB1F_KurtLeaveSlowpokeWellText:
	.string "KURT: Way to go,\n"
	.string "{PLAYER}!\p"
	.string "TEAM ROCKET has\n"
	.string "taken off.\p"
	.string "My back's better\n"
	.string "too. Let's get out\l"
	.string "of here.$"

SlowpokeWellB1F_TrainerGruntM2::
	trainerbattle_single TRAINER_ROCKET_SLOWPOKE_WELL_3, SlowpokeWellB1F_GruntM2SeenText, SlowpokeWellB1F_GruntM2BeatenText
	goto SlowpokeWellB1F_TrainerGruntM2_Script

SlowpokeWellB1F_GruntM2SeenText:
	.string "Quit taking SLOW-\n"
	.string "POKETAILS?\p"
	.string "If we obeyed you,\n"
	.string "TEAM ROCKET's rep\l"
	.string "would be ruined!$"

SlowpokeWellB1F_GruntM2BeatenText:
	.string "Just…\n"
	.string "Too strong…$"

SlowpokeWellB1F_TrainerGruntM2_Script::
	message SlowpokeWellB1F_GruntM2AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SlowpokeWellB1F_GruntM2AfterBattleText:
	.string "We need the money,\n"
	.string "but selling SLOW-\l"
	.string "POKETAILS?\p"
	.string "It's tough being a\n"
	.string "ROCKET GRUNT!$"

SlowpokeWellB1F_TrainerGruntF1::
	trainerbattle_single TRAINER_ROCKET_SLOWPOKE_WELL_2, SlowpokeWellB1F_GruntF1SeenText, SlowpokeWellB1F_GruntF1BeatenText
	goto SlowpokeWellB1F_TrainerGruntF1_Script

SlowpokeWellB1F_GruntF1SeenText:
	.string "Stop taking TAILS?\p"
	.string "Yeah, just try to\n"
	.string "defeat all of us!$"

SlowpokeWellB1F_GruntF1BeatenText:
	.string "You rotten brat!$"

SlowpokeWellB1F_TrainerGruntF1_Script::
	message SlowpokeWellB1F_GruntF1AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SlowpokeWellB1F_GruntF1AfterBattleText:
	.string "SLOWPOKETAILS\n"
	.string "grow back fast!\p"
	.string "What's wrong with\n"
	.string "selling them?$"

SlowpokeWellB1FSlowpokeWithMailScript::
	lock
	faceplayer
	playmoncry SPECIES_SLOWPOKE, 0
	message SlowpokeWellB1FSlowpokeWithMailText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_ne SlowpokeWellB1FSlowpokeWithMailScript_ReadMail
	closemessage
	releaseall
	end

SlowpokeWellB1FSlowpokeWithMailText:
	.string "A SLOWPOKE with\n"
	.string "its TAIL cut off…\p"
	.string "Huh? It has MAIL.\n"
	.string "Read it?$"

SlowpokeWellB1FSlowpokeWithMailScript_ReadMail::
	message SlowpokeWellB1FSlowpokeMailText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SlowpokeWellB1FSlowpokeMailText:
	.string "{PLAYER} read the\n"
	.string "MAIL.\p"
	.string "Be good and look\n"
	.string "after the house\p"
	.string "with Grandpa and\n"
	.string "SLOWPOKE.\p"
	.string "Love, Dad$"

SlowpokeWellB1FTaillessSlowpokeScript::
	lock
	faceplayer
	message SlowpokeWellB1FTaillessSlowpokeText
	waitmessage
	playmoncry SPECIES_SLOWPOKE, 0
	waitbuttonpress
	closemessage
	releaseall
	end

SlowpokeWellB1FTaillessSlowpokeText:
	.string "A SLOWPOKE with\n"
	.string "its TAIL cut off…$"

SlowpokeWellB1FBoulder::
	lock
	goto Crystal_Std_StrengthBoulderScript

SlowpokeWellB1FKurtScript_Text_0:
	.string "KURT: Hey there,\n"
	.string "{PLAYER}!\p"
	.string "The guard up top\n"
	.string "took off when I\l"
	.string "shouted at him.\p"
	.string "But then I took a\n"
	.string "tumble down the\l"
	.string "WELL.\p"
	.string "I slammed down\n"
	.string "hard on my back,\l"
	.string "so I can't move.\p"
	.string "Rats! If I were\n"
	.string "fit, my POKéMON\p"
	.string "would've punished\n"
	.string "them…\p"
	.string "Ah, it can't be\n"
	.string "helped.\p"
	.string "{PLAYER}, show them\n"
	.string "how gutsy you are\l"
	.string "in my place!$"
