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
	setvar VAR_0x8004, SPECIES_TYROGUE
	call Crystal_EventScript_GivePokeResult
	setflag FLAG_GOT_TYROGUE_FROM_KIYO
	goto MountMortarB1FKiyoScript_GotTyrogue





MountMortarB1FKiyoScript_NoRoom::
	message MountMortarB1FKiyoFullPartyText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
