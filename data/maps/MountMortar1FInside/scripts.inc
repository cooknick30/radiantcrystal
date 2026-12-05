MountMortar1FInside_MapScripts::
	.byte 0


MountMortar1FInsideEscapeRope::
	finditem ITEM_ESCAPE_ROPE
	return


MountMortar1FInsideMaxRevive::
	finditem ITEM_MAX_REVIVE
	return


MountMortar1FInsideHyperPotion::
	finditem ITEM_HYPER_POTION
	return


MountMortar1FInsideMaxPotion::
	finditem ITEM_MAX_POTION
	return


MountMortar1FInsideNugget::
	finditem ITEM_NUGGET
	return


MountMortar1FInsideIron::
	finditem ITEM_IRON
	return


MountMortar1FInsideUltraBall::
	finditem ITEM_ULTRA_BALL
	return


MountMortar1FInside_MountMortar1FBoulder::
	lock
	goto Crystal_Std_StrengthBoulderScript

MountMortar1FInside_TrainerPokemaniacMiller::
	trainerbattle_single TRAINER_POKEMANIAC_MILLER, MountMortar1FInside_PokemaniacMillerSeenText, MountMortar1FInside_PokemaniacMillerBeatenText
	goto MountMortar1FInside_TrainerPokemaniacMiller_Script

MountMortar1FInside_PokemaniacMillerSeenText:
	.string "I'm not losing\n"
	.string "this time!$"

MountMortar1FInside_PokemaniacMillerBeatenText:
	.string "I lost to some\n"
	.string "kid…?$"

MountMortar1FInside_TrainerPokemaniacMiller_Script::
	message MountMortar1FInside_PokemaniacMillerAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

MountMortar1FInside_PokemaniacMillerAfterBattleText:
	.string "A while back, this\n"
	.string "karate dude wanted\p"
	.string "to battle. He was\n"
	.string "ridiculously good.\p"
	.string "He just thrashed\n"
	.string "us silly.\p"
	.string "He went in deeper\n"
	.string "saying it was for\p"
	.string "his training. I\n"
	.string "wonder how he is?$"

MountMortar1FInside_TrainerSupernerdMarkus::
	trainerbattle_single TRAINER_SUPER_NERD_MARKUS, MountMortar1FInside_SupernerdMarkusSeenText, MountMortar1FInside_SupernerdMarkusBeatenText
	goto MountMortar1FInside_TrainerSupernerdMarkus_Script

MountMortar1FInside_SupernerdMarkusSeenText:
	.string "Hey! HUGH!$"

MountMortar1FInside_SupernerdMarkusBeatenText:
	.string "I mistook you for\n"
	.string "someone else…$"

MountMortar1FInside_TrainerSupernerdMarkus_Script::
	message MountMortar1FInside_SupernerdMarkusAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

MountMortar1FInside_SupernerdMarkusAfterBattleText:
	.string "I came to explore\n"
	.string "MT.MORTAR, but I\p"
	.string "got separated from\n"
	.string "my partner…\p"
	.string "Did you run into a\n"
	.string "trainer who uses a\p"
	.string "SEADRA that knows\n"
	.string "WATERFALL?$"
