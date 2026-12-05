OlivineLighthouse5F_MapScripts::
	.byte 0


OlivineLighthouse5FRareCandy::
	finditem ITEM_RARE_CANDY
	return


OlivineLighthouse5FSuperRepel::
	finditem ITEM_SUPER_REPEL
	return


OlivineLighthouse5F_TrainerSailorErnest::
	trainerbattle_single TRAINER_SAILOR_ERNEST, OlivineLighthouse5F_SailorErnestSeenText, OlivineLighthouse5F_SailorErnestBeatenText
	goto OlivineLighthouse5F_TrainerSailorErnest_Script

OlivineLighthouse5F_SailorErnestSeenText:
	.string "I wanted to battle\n"
	.string "JASMINE, but she's\p"
	.string "not up to it now.\n"
	.string "So, how about you?$"

OlivineLighthouse5F_SailorErnestBeatenText:
	.string "Whoa, whoa. You're\n"
	.string "overwhelming!$"

OlivineLighthouse5F_TrainerSailorErnest_Script::
	message OlivineLighthouse5F_SailorErnestAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OlivineLighthouse5F_SailorErnestAfterBattleText:
	.string "A GYM LEADER isn't\n"
	.string "just about being\p"
	.string "strong. A LEADER\n"
	.string "also needs to be\l"
	.string "compassionate.$"

OlivineLighthouse5F_TrainerBirdKeeperDenis::
	trainerbattle_single TRAINER_BIRD_KEEPER_DENIS, OlivineLighthouse5F_BirdKeeperDenisSeenText, OlivineLighthouse5F_BirdKeeperDenisBeatenText
	goto OlivineLighthouse5F_TrainerBirdKeeperDenis_Script

OlivineLighthouse5F_BirdKeeperDenisSeenText:
	.string "We're pretty high\n"
	.string "up here. My bird\p"
	.string "POKéMON are in\n"
	.string "prime form.$"

OlivineLighthouse5F_BirdKeeperDenisBeatenText:
	.string "Oops…They crashed…$"

OlivineLighthouse5F_TrainerBirdKeeperDenis_Script::
	message OlivineLighthouse5F_BirdKeeperDenisAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OlivineLighthouse5F_BirdKeeperDenisAfterBattleText:
	.string "My POKéMON learned\n"
	.string "how to use FLY in\l"
	.string "CIANWOOD.\p"
	.string "Well, since I'm a\n"
	.string "loser, I'll FLY\l"
	.string "across the sea…$"

OlivineLighthouse5FTMSwagger::
	lock
	@ TODO: itemball TM_SWAGGER
