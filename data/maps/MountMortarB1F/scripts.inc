MountMortarB1F_MapScripts::
	.byte 0


MountMortarB1FHyperPotion::
	finditem ITEM_HYPER_POTION
	return


MountMortarB1FCarbos::
	finditem ITEM_CARBOS
	return


MountMortarB1FFullRestore::
	finditem ITEM_FULL_RESTORE
	return


MountMortarB1FMaxEther::
	finditem ITEM_MAX_ETHER
	return


MountMortarB1FPPUp::
	finditem ITEM_PP_UP
	return


MountMortarB1FBoulder::
	lock
	goto Crystal_Std_StrengthBoulderScript

MountMortarB1FKiyoScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_TYROGUE_FROM_KIYO, MountMortarB1FKiyoScript_GotTyrogue
	goto_if_set FLAG_BEAT_BLACKBELT_KIYO, MountMortarB1FKiyoScript_BeatKiyo
	message MountMortarB1FKiyoIntroText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_BLACKBELT_KIYO, MountMortarB1FKiyoWinText
	setflag FLAG_BEAT_BLACKBELT_KIYO
	goto MountMortarB1FKiyoScript_BeatKiyo

MountMortarB1FKiyoScript_GotTyrogue::
	message MountMortarB1FKiyoGotTyrogueText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

MountMortarB1FKiyoScript_BeatKiyo::
	message MountMortarB1FTyrogueRewardText
	waitmessage
	waitbuttonpress
	waitse
	getpartysize
	compare VAR_RESULT, 6
	goto_if_eq MountMortarB1FKiyoScript_NoRoom
	message MountMortarB1FReceiveMonText
	waitmessage
	playfanfare MUS_CAUGHT
	waitfanfare
	givemon SPECIES_TYROGUE, 10, ITEM_NONE
	call Crystal_EventScript_GivePokeResult
	setflag FLAG_GOT_TYROGUE_FROM_KIYO
	goto MountMortarB1FKiyoScript_GotTyrogue

MountMortarB1FKiyoIntroText:
	.string "Hey!\p"
	.string "I am the KARATE\n"
	.string "KING!\p"
	.string "I train alone here\n"
	.string "in the dark!\p"
	.string "You!\n"
	.string "Battle with me!\p"
	.string "Hwaaarggh!$"

MountMortarB1FKiyoWinText:
	.string "Waaaarggh!\n"
	.string "I'm beaten!$"

MountMortarB1FKiyoGotTyrogueText:
	.string "TYROGUE is a\n"
	.string "fighting-type.\p"
	.string "It evolves into a\n"
	.string "tougher POKéMON.\p"
	.string "Keep up the hard\n"
	.string "work. I'll keep\l"
	.string "training too.\p"
	.string "Farewell!$"

MountMortarB1FTyrogueRewardText:
	.string "I… I'm crushed…\p"
	.string "My training is\n"
	.string "still not enough…\p"
	.string "But a loss is a\n"
	.string "loss. I admit it.\p"
	.string "As proof that you\n"
	.string "defeated me, I'll\p"
	.string "give you a rare\n"
	.string "fighting POKéMON.$"

MountMortarB1FKiyoScript_NoRoom::
	message MountMortarB1FKiyoFullPartyText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

MountMortarB1FReceiveMonText:
	.string "{PLAYER} received\n"
	.string "TYROGUE.$"

MountMortarB1FKiyoFullPartyText:
	.string "You have no room\n"
	.string "in your party!$"
