OlivineLighthouse3F_MapScripts::
	.byte 0


OlivineLighthouse3FEther::
	finditem ITEM_ETHER
	return


OlivineLighthouse3F_TrainerSailorTerrell::
	trainerbattle_single TRAINER_SAILOR_TERRELL, OlivineLighthouse3F_SailorTerrellSeenText, OlivineLighthouse3F_SailorTerrellBeatenText
	goto OlivineLighthouse3F_TrainerSailorTerrell_Script

OlivineLighthouse3F_SailorTerrellSeenText:
	.string "Sailors are both\n"
	.string "kind and strong.\l"
	.string "How about you?$"

OlivineLighthouse3F_SailorTerrellBeatenText:
	.string "You are both kind\n"
	.string "and strong…$"

OlivineLighthouse3F_TrainerSailorTerrell_Script::
	message OlivineLighthouse3F_SailorTerrellAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OlivineLighthouse3F_SailorTerrellAfterBattleText:
	.string "Every time I come\n"
	.string "back to OLIVINE, I\l"
	.string "visit the GYM.\p"
	.string "The GYM LEADER's\n"
	.string "POKéMON type has\p"
	.string "changed without me\n"
	.string "noticing.$"

OlivineLighthouse3F_TrainerGentlemanPreston::
	trainerbattle_single TRAINER_GENTLEMAN_PRESTON, OlivineLighthouse3F_GentlemanPrestonSeenText, OlivineLighthouse3F_GentlemanPrestonBeatenText
	goto OlivineLighthouse3F_TrainerGentlemanPreston_Script

OlivineLighthouse3F_GentlemanPrestonSeenText:
	.string "I travel the world\n"
	.string "to train my POKé-\l"
	.string "MON. I wish to\l"
	.string "battle with you.$"

OlivineLighthouse3F_GentlemanPrestonBeatenText:
	.string "…sigh… I must\n"
	.string "train some more…$"

OlivineLighthouse3F_TrainerGentlemanPreston_Script::
	message OlivineLighthouse3F_GentlemanPrestonAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OlivineLighthouse3F_GentlemanPrestonAfterBattleText:
	.string "JASMINE used to\n"
	.string "use rock POKéMON\l"
	.string "like ONIX.$"

OlivineLighthouse3F_TrainerBirdKeeperTheo::
	trainerbattle_single TRAINER_BIRD_KEEPER_THEO, OlivineLighthouse3F_BirdKeeperTheoSeenText, OlivineLighthouse3F_BirdKeeperTheoBeatenText
	goto OlivineLighthouse3F_TrainerBirdKeeperTheo_Script

OlivineLighthouse3F_BirdKeeperTheoSeenText:
	.string "Why are you here?\n"
	.string "Are you just going\p"
	.string "to gawk? I suggest\n"
	.string "that you leave!$"

OlivineLighthouse3F_BirdKeeperTheoBeatenText:
	.string "You really are\n"
	.string "concerned…$"

OlivineLighthouse3F_TrainerBirdKeeperTheo_Script::
	message OlivineLighthouse3F_BirdKeeperTheoAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OlivineLighthouse3F_BirdKeeperTheoAfterBattleText:
	.string "How the heck do\n"
	.string "you go up?\p"
	.string "I want to visit\n"
	.string "the sick POKéMON,\p"
	.string "but I can't get up\n"
	.string "there…$"
