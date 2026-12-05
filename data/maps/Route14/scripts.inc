Route14_MapScripts::
	.byte 0


Route14_TrainerPokefanmCarter::
	trainerbattle_single TRAINER_POKEFAN_M_CARTER, Route14_PokefanmCarterSeenText, Route14_PokefanmCarterBeatenText
	goto Route14_TrainerPokefanmCarter_Script

Route14_PokefanmCarterSeenText:
	.string "Let me tell you,\n"
	.string "I had a hard time\p"
	.string "catching my prized\n"
	.string "POKéMON.$"

Route14_PokefanmCarterBeatenText:
	.string "Awaaah!$"

Route14_TrainerPokefanmCarter_Script::
	message Route14_PokefanmCarterAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route14_PokefanmCarterAfterBattleText:
	.string "SQUIRTLE, CHARMAN-\n"
	.string "DER and BULBASAUR…\p"
	.string "I think that's a\n"
	.string "well-balanced mix.$"

Route14_TrainerBirdKeeperRoy::
	trainerbattle_single TRAINER_BIRD_KEEPER_ROY, Route14_BirdKeeperRoySeenText, Route14_BirdKeeperRoyBeatenText
	goto Route14_TrainerBirdKeeperRoy_Script

Route14_BirdKeeperRoySeenText:
	.string "My dream is to fly\n"
	.string "with my beloved\l"
	.string "bird POKéMON.$"

Route14_BirdKeeperRoyBeatenText:
	.string "I can dream, but I\n"
	.string "can't ever fly…$"

Route14_TrainerBirdKeeperRoy_Script::
	message Route14_BirdKeeperRoyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route14_BirdKeeperRoyAfterBattleText:
	.string "You have POKéMON\n"
	.string "that know the HM\p"
	.string "move FLY, don't\n"
	.string "you? I envy you.$"

Route14_TrainerPokefanmTrevor::
	trainerbattle_single TRAINER_POKEFAN_M_TREVOR, Route14_PokefanmTrevorSeenText, Route14_PokefanmTrevorBeatenText
	goto Route14_TrainerPokefanmTrevor_Script

Route14_PokefanmTrevorSeenText:
	.string "Hi. Did you know…?\p"
	.string "POKéMON get more\n"
	.string "friendly if you\p"
	.string "train them in a\n"
	.string "place that they\l"
	.string "remember.$"

Route14_PokefanmTrevorBeatenText:
	.string "Where did I meet\n"
	.string "this PSYDUCK?$"

Route14_TrainerPokefanmTrevor_Script::
	message Route14_PokefanmTrevorAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route14_PokefanmTrevorAfterBattleText:
	.string "If only there were\n"
	.string "an easy way to\p"
	.string "identify where I\n"
	.string "got my POKéMON…$"

Route14_Kim::
	lock
	faceplayer
	@ TODO: trade NPC_TRADE_KIM
	waitbuttonpress
	closemessage
	releaseall
	end
