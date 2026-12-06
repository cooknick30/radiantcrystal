MountMortar2FInside_MapScripts::
	.byte 0


MountMortar2FInsideMaxPotion::
	finditem ITEM_MAX_POTION
	return


MountMortar2FInsideRareCandy::
	finditem ITEM_RARE_CANDY
	return


MountMortar2FInsideTMDefenseCurl::
	finditem ITEM_TM40_DEFENSE_CURL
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


MountMortar2FInside_TrainerSupernerdHugh::
	trainerbattle_single TRAINER_SUPER_NERD_HUGH, MountMortar2FInside_SupernerdHughSeenText, MountMortar2FInside_SupernerdHughBeatenText
	goto MountMortar2FInside_TrainerSupernerdHugh_Script



MountMortar2FInside_TrainerSupernerdHugh_Script::
	message MountMortar2FInside_SupernerdHughAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
