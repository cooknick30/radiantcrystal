MountMortar2FInside_MapScripts::
	.byte 0


MountMortar2FInsideMaxPotion::
	finditem ITEM_MAX_POTION
	return


MountMortar2FInsideRareCandy::
	finditem ITEM_RARE_CANDY
	return


MountMortar2FInsideDragonScale::
	finditem ITEM_DRAGON_SCALE
	return


MountMortar2FInsideElixer::
	finditem ITEM_ELIXIR
	return


MountMortar2FInsideEscapeRope::
	finditem ITEM_ESCAPE_ROPE
	return


MountMortar2FInsideTMDefenseCurl::
	lock
	@ TODO: itemball TM_DEFENSE_CURL

MountMortar2FInside_TrainerSupernerdHugh::
	trainerbattle_single TRAINER_SUPER_NERD_HUGH, MountMortar2FInside_SupernerdHughSeenText, MountMortar2FInside_SupernerdHughBeatenText
	goto MountMortar2FInside_TrainerSupernerdHugh_Script

MountMortar2FInside_SupernerdHughSeenText:
	.string "Yo! MARKUS!$"

MountMortar2FInside_SupernerdHughBeatenText:
	.string "Sorry, my mistake.$"

MountMortar2FInside_TrainerSupernerdHugh_Script::
	message MountMortar2FInside_SupernerdHughAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

MountMortar2FInside_SupernerdHughAfterBattleText:
	.string "I'm investigating\n"
	.string "MT.MORTAR, but my\l"
	.string "pal's gone AWOL.\p"
	.string "Have you seen a\n"
	.string "trainer who has a\p"
	.string "SLOWPOKE that can\n"
	.string "use STRENGTH?$"
