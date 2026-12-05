OlivineLighthouse2F_MapScripts::
	.byte 0


OlivineLighthouse2F_TrainerSailorHuey::
	trainerbattle_single TRAINER_SAILOR_HUEY_1, OlivineLighthouse2F_SailorHueySeenText, OlivineLighthouse2F_SailorHueyBeatenText
	goto OlivineLighthouse2F_TrainerSailorHuey_Script

OlivineLighthouse2F_SailorHueySeenText:
	.string "Men of the sea are\n"
	.string "always spoiling\l"
	.string "for a good fight!$"

OlivineLighthouse2F_SailorHueyBeatenText:
	.string "Urf!\n"
	.string "I lose!$"

OlivineLighthouse2F_TrainerSailorHuey_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_SAILOR_HUEY
	goto_if_set FLAG_ENGINE_HUEY_READY_FOR_REMATCH, OlivineLighthouse2F_TrainerSailorHuey_WantsBattle
	@ TODO: checkcellnum PHONE_SAILOR_HUEY
	goto_if_set FLAG_ENGINE_HUEY_READY_FOR_REMATCH, OlivineLighthouse2F_TrainerSailorHuey_NumberAccepted
	goto_if_set FLAG_HUEY_ASKED_FOR_PHONE_NUMBER, OlivineLighthouse2F_TrainerSailorHuey_AskedBefore
	setflag FLAG_HUEY_ASKED_FOR_PHONE_NUMBER
	call OlivineLighthouse2F_TrainerSailorHuey_AskNumber1_Call
	goto OlivineLighthouse2F_TrainerSailorHuey_AskForNumber

OlivineLighthouse2F_TrainerSailorHuey_WantsBattle::
	call OlivineLighthouse2F_TrainerSailorHuey_Rematch_Call
	@ TODO: readmem wHueyFightCount
	compare VAR_RESULT, 3
	goto_if_eq OlivineLighthouse2F_TrainerSailorHuey_Fight3
	compare VAR_RESULT, 2
	goto_if_eq OlivineLighthouse2F_TrainerSailorHuey_Fight2
	compare VAR_RESULT, 1
	goto_if_eq OlivineLighthouse2F_TrainerSailorHuey_Fight1
	compare VAR_RESULT, 0
	goto_if_eq OlivineLighthouse2F_TrainerSailorHuey_LoadFight0
	goto OlivineLighthouse2F_TrainerSailorHuey_Fight3

OlivineLighthouse2F_TrainerSailorHuey_NumberAccepted::
	goto Crystal_Std_NumberAcceptedMScript

OlivineLighthouse2F_TrainerSailorHuey_AskedBefore::
	call OlivineLighthouse2F_TrainerSailorHuey_AskNumber2_Call
	goto OlivineLighthouse2F_TrainerSailorHuey_AskForNumber

OlivineLighthouse2F_TrainerSailorHuey_AskNumber1_Call::
	goto Crystal_Std_AskNumber1MScript_Call

OlivineLighthouse2F_TrainerName_HUEY1:
	.string "HUEY$"

OlivineLighthouse2F_TrainerSailorHuey_AskForNumber::
	@ TODO: askforphonenumber PHONE_SAILOR_HUEY
	compare VAR_RESULT, 1
	goto_if_eq OlivineLighthouse2F_TrainerSailorHuey_PhoneFull
	compare VAR_RESULT, 2
	goto_if_eq OlivineLighthouse2F_TrainerSailorHuey_NumberDeclined
	bufferstring 0, OlivineLighthouse2F_TrainerName_HUEY1
	call OlivineLighthouse2F_TrainerSailorHuey_RegisteredNumber_Call
	goto OlivineLighthouse2F_TrainerSailorHuey_NumberAccepted

OlivineLighthouse2F_TrainerSailorHuey_Rematch_Call::
	goto Crystal_Std_RematchMScript_Call

OlivineLighthouse2F_TrainerSailorHuey_Fight3::
	goto_if_set FLAG_RESTORED_POWER_TO_KANTO, OlivineLighthouse2F_TrainerSailorHuey_LoadFight3
	goto OlivineLighthouse2F_TrainerSailorHuey_Fight2

OlivineLighthouse2F_TrainerSailorHuey_Fight2::
	goto_if_set FLAG_BEAT_ELITE_FOUR, OlivineLighthouse2F_TrainerSailorHuey_LoadFight2
	goto OlivineLighthouse2F_TrainerSailorHuey_Fight1

OlivineLighthouse2F_TrainerSailorHuey_Fight1::
	goto_if_set FLAG_CLEARED_RADIO_TOWER, OlivineLighthouse2F_TrainerSailorHuey_LoadFight1
	goto OlivineLighthouse2F_TrainerSailorHuey_LoadFight0

OlivineLighthouse2F_TrainerSailorHuey_LoadFight0::
	trainerbattle_no_intro TRAINER_SAILOR_HUEY_1, Crystal_Text_Empty
	@ TODO: loadmem wHueyFightCount, 1
	clearflag FLAG_ENGINE_HUEY_READY_FOR_REMATCH
	releaseall
	end

OlivineLighthouse2F_TrainerSailorHuey_AskNumber2_Call::
	goto Crystal_Std_AskNumber2MScript_Call

OlivineLighthouse2F_TrainerSailorHuey_PhoneFull::
	goto Crystal_Std_PhoneFullMScript

OlivineLighthouse2F_TrainerSailorHuey_NumberDeclined::
	goto Crystal_Std_NumberDeclinedMScript

OlivineLighthouse2F_TrainerSailorHuey_RegisteredNumber_Call::
	goto Crystal_Std_RegisteredNumberMScript_Call

OlivineLighthouse2F_TrainerSailorHuey_LoadFight3::
	trainerbattle_no_intro TRAINER_SAILOR_HUEY_4, Crystal_Text_Empty
	clearflag FLAG_ENGINE_HUEY_READY_FOR_REMATCH
	goto_if_set FLAG_HUEY_PROTEIN, OlivineLighthouse2F_TrainerSailorHuey_HasProtein
	goto_if_set FLAG_GOT_PROTEIN_FROM_HUEY, OlivineLighthouse2F_TrainerSailorHuey_SkipGift
	call OlivineLighthouse2F_TrainerSailorHuey_RematchGift_Call
	giveitem ITEM_PROTEIN, 1
	compare VAR_RESULT, FALSE
	goto_if_eq OlivineLighthouse2F_TrainerSailorHuey_PackFull
	setflag FLAG_GOT_PROTEIN_FROM_HUEY
	goto OlivineLighthouse2F_TrainerSailorHuey_NumberAccepted

OlivineLighthouse2F_TrainerSailorHuey_LoadFight2::
	trainerbattle_no_intro TRAINER_SAILOR_HUEY_3, Crystal_Text_Empty
	@ TODO: loadmem wHueyFightCount, 3
	clearflag FLAG_ENGINE_HUEY_READY_FOR_REMATCH
	releaseall
	end

OlivineLighthouse2F_TrainerSailorHuey_LoadFight1::
	trainerbattle_no_intro TRAINER_SAILOR_HUEY_2, Crystal_Text_Empty
	@ TODO: loadmem wHueyFightCount, 2
	clearflag FLAG_ENGINE_HUEY_READY_FOR_REMATCH
	releaseall
	end

OlivineLighthouse2F_TrainerSailorHuey_HasProtein::
	message OlivineLighthouse2F_SailorHueyGiveProteinText
	waitmessage
	waitbuttonpress
	giveitem ITEM_PROTEIN, 1
	compare VAR_RESULT, FALSE
	goto_if_eq OlivineLighthouse2F_TrainerSailorHuey_PackFull
	clearflag FLAG_HUEY_PROTEIN
	setflag FLAG_GOT_PROTEIN_FROM_HUEY
	goto OlivineLighthouse2F_TrainerSailorHuey_NumberAccepted

OlivineLighthouse2F_TrainerSailorHuey_SkipGift::
	releaseall
	end

OlivineLighthouse2F_TrainerSailorHuey_RematchGift_Call::
	goto Crystal_Std_RematchGiftMScript_Call

OlivineLighthouse2F_TrainerSailorHuey_PackFull::
	setflag FLAG_HUEY_PROTEIN
	goto Crystal_Std_PackFullMScript

OlivineLighthouse2F_SailorHueyGiveProteinText:
	.string "Man! You're as\n"
	.string "tough as ever!\p"
	.string "Anyway, here's\n"
	.string "that medicine from\l"
	.string "before.$"

OlivineLighthouse2F_TrainerGentlemanAlfred::
	trainerbattle_single TRAINER_GENTLEMAN_ALFRED, OlivineLighthouse2F_GentlemanAlfredSeenText, OlivineLighthouse2F_GentlemanAlfredBeatenText
	goto OlivineLighthouse2F_TrainerGentlemanAlfred_Script

OlivineLighthouse2F_GentlemanAlfredSeenText:
	.string "Hm? This is no\n"
	.string "place for playing.$"

OlivineLighthouse2F_GentlemanAlfredBeatenText:
	.string "Ah! I can see that\n"
	.string "you're serious.$"

OlivineLighthouse2F_TrainerGentlemanAlfred_Script::
	message OlivineLighthouse2F_GentlemanAlfredAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OlivineLighthouse2F_GentlemanAlfredAfterBattleText:
	.string "Up top is a POKé-\n"
	.string "MON that keeps the\l"
	.string "LIGHTHOUSE lit.\p"
	.string "But I hear that\n"
	.string "it's sick now and\p"
	.string "can't be cured by\n"
	.string "ordinary medicine.$"
