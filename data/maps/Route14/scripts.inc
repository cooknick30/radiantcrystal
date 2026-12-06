Route14_MapScripts::
	.byte 0


Route14_TrainerPokefanmCarter::
	trainerbattle_single TRAINER_POKEFAN_M_CARTER, Route14_PokefanmCarterSeenText, Route14_PokefanmCarterBeatenText
	goto Route14_TrainerPokefanmCarter_Script



Route14_TrainerPokefanmCarter_Script::
	message Route14_PokefanmCarterAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route14_TrainerBirdKeeperRoy::
	trainerbattle_single TRAINER_BIRD_KEEPER_ROY, Route14_BirdKeeperRoySeenText, Route14_BirdKeeperRoyBeatenText
	goto Route14_TrainerBirdKeeperRoy_Script



Route14_TrainerBirdKeeperRoy_Script::
	message Route14_BirdKeeperRoyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route14_TrainerPokefanmTrevor::
	trainerbattle_single TRAINER_POKEFAN_M_TREVOR, Route14_PokefanmTrevorSeenText, Route14_PokefanmTrevorBeatenText
	goto Route14_TrainerPokefanmTrevor_Script



Route14_TrainerPokefanmTrevor_Script::
	message Route14_PokefanmTrevorAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route14_Kim::
	lock
	faceplayer
	setvar VAR_0x8008, 5  @ NPC_TRADE_KIM
	call Crystal_EventScript_NPCTrade
	waitbuttonpress
	closemessage
	releaseall
	end
