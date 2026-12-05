LakeOfRage_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LakeOfRage_MAP_SCRIPT_ON_TRANSITION_Chain
	.byte 0


LakeOfRageSuperNerdScript::
	msgbox LakeOfRageSuperNerdScript_Text_0, MSGBOX_NPC
	return


LakeOfRageCooltrainerFScript::
	msgbox LakeOfRageCooltrainerFScript_Text_0, MSGBOX_NPC
	return


LakeOfRageElixer::
	finditem ITEM_ELIXIR
	return


LakeOfRageSign::
	msgbox LakeOfRageSign_Text_0, MSGBOX_SIGN
	return


LakeOfRageFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_LAKE_OF_RAGE
	end

LakeOfRageWesleyCallback_Callback::
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 3
	goto_if_eq LakeOfRageWesleyCallback_WesleyAppears_Callback
	setflag FLAG_LAKE_OF_RAGE_WESLEY_OF_WEDNESDAY
	end

LakeOfRageWesleyCallback_WesleyAppears_Callback::
	clearflag FLAG_LAKE_OF_RAGE_WESLEY_OF_WEDNESDAY
	end

LakeOfRage_MAP_SCRIPT_ON_TRANSITION_Chain::
	call LakeOfRageFlypointCallback_Callback_Ret
	goto LakeOfRageWesleyCallback_Callback

LakeOfRageFlypointCallback_Callback_Ret::
	call LakeOfRageFlypointCallback_Callback
	return

LakeOfRageLanceScript::
	lock
	goto_if_set FLAG_REFUSED_TO_HELP_LANCE_AT_LAKE_OF_RAGE, LakeOfRageLanceScript_AskAgainForHelp
	message LakeOfRageLanceForcedToEvolveText
	waitmessage
	waitbuttonpress
	faceplayer
	message LakeOfRageLanceIntroText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq LakeOfRageLanceScript_RefusedToHelp
	goto LakeOfRageLanceScript_AgreedToHelp

LakeOfRageLanceScript_AskAgainForHelp::
	faceplayer
	message LakeOfRageLanceAskHelpText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq LakeOfRageLanceScript_RefusedToHelp
	goto LakeOfRageLanceScript_AgreedToHelp

LakeOfRageLanceForcedToEvolveText:
	.string "This lake is full\n"
	.string "of GYARADOS but\l"
	.string "nothing else…\p"
	.string "So the MAGIKARP\n"
	.string "are being forced\l"
	.string "to evolve…$"

LakeOfRageLanceIntroText:
	.string "Did you come here\n"
	.string "because of the\l"
	.string "rumors?\p"
	.string "You're {PLAYER}?\n"
	.string "I'm LANCE, a\l"
	.string "trainer like you.\p"
	.string "I heard some ru-\n"
	.string "mors, so I came to\l"
	.string "investigate…\p"
	.string "I saw the way you\n"
	.string "battled earlier,\l"
	.string "{PLAYER}.\p"
	.string "I can tell that\n"
	.string "you're a trainer\p"
	.string "with considerable\n"
	.string "skill.\p"
	.string "If you don't mind,\n"
	.string "could you help me\l"
	.string "investigate?$"

LakeOfRageLanceScript_RefusedToHelp::
	message LakeOfRageLanceRefusedText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_REFUSED_TO_HELP_LANCE_AT_LAKE_OF_RAGE
	releaseall
	end

LakeOfRageLanceScript_AgreedToHelp::
	message LakeOfRageLanceRadioSignalText
	waitmessage
	waitbuttonpress
	closemessage
	playse SE_WARP_IN
	applymovement 1, LakeOfRageLanceTeleportIntoSkyMovement
	waitmovement 0
	removeobject 1
	clearflag FLAG_MAHOGANY_MART_LANCE_AND_DRAGONITE
	setflag FLAG_DECIDED_TO_HELP_LANCE
	setvar VAR_SCENE_MAHOGANY_MART_1F, SCENE_MAHOGANYMART1F_LANCE_UNCOVERS_STAIRS
	releaseall
	end

LakeOfRageLanceAskHelpText:
	.string "LANCE: Hm? Are you\n"
	.string "going to help me?$"

LakeOfRageLanceRefusedText:
	.string "Oh… Well, if you\n"
	.string "change your mind,\l"
	.string "please help me.$"

LakeOfRageLanceRadioSignalText:
	.string "LANCE: Excellent!\p"
	.string "It seems that the\n"
	.string "LAKE's MAGIKARP\p"
	.string "are being forced\n"
	.string "to evolve.\p"
	.string "A mysterious radio\n"
	.string "broadcast coming\p"
	.string "from MAHOGANY is\n"
	.string "the cause.\p"
	.string "I'll be waiting\n"
	.string "for you, {PLAYER}.$"

LakeOfRageLanceTeleportIntoSkyMovement:
	@ TODO: teleport_from
	step_end

LakeOfRageGrampsScript::
	lock
	faceplayer
	goto_if_set FLAG_CLEARED_ROCKET_HIDEOUT, LakeOfRageGrampsScript_ClearedRocketHideout
	message LakeOfRageGrampsText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

LakeOfRageGrampsScript_ClearedRocketHideout::
	message LakeOfRageGrampsText_ClearedRocketHideout
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

LakeOfRageGrampsText:
	.string "The GYARADOS are\n"
	.string "angry!\p"
	.string "It's a bad omen!$"

LakeOfRageGrampsText_ClearedRocketHideout:
	.string "Hahah! The MAGI-\n"
	.string "KARP are biting!$"

LakeOfRage_TrainerFisherAndre::
	trainerbattle_single TRAINER_FISHER_ANDRE, LakeOfRage_FisherAndreSeenText, LakeOfRage_FisherAndreBeatenText
	goto LakeOfRage_TrainerFisherAndre_Script

LakeOfRage_FisherAndreSeenText:
	.string "Let me battle with\n"
	.string "the POKéMON I just\l"
	.string "caught!$"

LakeOfRage_FisherAndreBeatenText:
	.string "I might be an ex-\n"
	.string "pert angler, but\p"
	.string "I stink as a POKé-\n"
	.string "MON trainer…$"

LakeOfRage_TrainerFisherAndre_Script::
	message LakeOfRage_FisherAndreAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

LakeOfRage_FisherAndreAfterBattleText:
	.string "I won't lose as an\n"
	.string "angler! I catch\l"
	.string "POKéMON all day.$"

LakeOfRage_TrainerFisherRaymond::
	trainerbattle_single TRAINER_FISHER_RAYMOND, LakeOfRage_FisherRaymondSeenText, LakeOfRage_FisherRaymondBeatenText
	goto LakeOfRage_TrainerFisherRaymond_Script

LakeOfRage_FisherRaymondSeenText:
	.string "No matter what I\n"
	.string "do, all I catch\p"
	.string "are the same POKé-\n"
	.string "MON…$"

LakeOfRage_FisherRaymondBeatenText:
	.string "My line's all\n"
	.string "tangled up…$"

LakeOfRage_TrainerFisherRaymond_Script::
	message LakeOfRage_FisherRaymondAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

LakeOfRage_FisherRaymondAfterBattleText:
	.string "Why can't I catch\n"
	.string "any good POKéMON?$"

LakeOfRage_TrainerCooltrainermAaron::
	trainerbattle_single TRAINER_COOLTRAINER_M_AARON, LakeOfRage_CooltrainermAaronSeenText, LakeOfRage_CooltrainermAaronBeatenText
	goto LakeOfRage_TrainerCooltrainermAaron_Script

LakeOfRage_CooltrainermAaronSeenText:
	.string "If a trainer spots\n"
	.string "another trainer,\p"
	.string "he has to make a\n"
	.string "challenge.\p"
	.string "That is our\n"
	.string "destiny.$"

LakeOfRage_CooltrainermAaronBeatenText:
	.string "Whew…\n"
	.string "Good battle.$"

LakeOfRage_TrainerCooltrainermAaron_Script::
	message LakeOfRage_CooltrainermAaronAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

LakeOfRage_CooltrainermAaronAfterBattleText:
	.string "POKéMON and their\n"
	.string "trainer become\p"
	.string "powerful through\n"
	.string "constant battling.$"

LakeOfRage_TrainerCooltrainerfLois::
	trainerbattle_single TRAINER_COOLTRAINER_F_LOIS, LakeOfRage_CooltrainerfLoisSeenText, LakeOfRage_CooltrainerfLoisBeatenText
	goto LakeOfRage_TrainerCooltrainerfLois_Script

LakeOfRage_CooltrainerfLoisSeenText:
	.string "What happened to\n"
	.string "the red GYARADOS?\p"
	.string "It's gone?\p"
	.string "Oh, darn. I came\n"
	.string "here for nothing?\p"
	.string "I know--let's\n"
	.string "battle!$"

LakeOfRage_CooltrainerfLoisBeatenText:
	.string "Good going!$"

LakeOfRage_TrainerCooltrainerfLois_Script::
	message LakeOfRage_CooltrainerfLoisAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

LakeOfRage_CooltrainerfLoisAfterBattleText:
	.string "Come to think of\n"
	.string "it, I've seen a\l"
	.string "pink BUTTERFREE.$"

LakeOfRage_RedGyarados::
	lock
	message LakeOfRageGyaradosCryText
	waitmessage
	delay 30
	playmoncry SPECIES_GYARADOS, 0
	closemessage
	@ loadvar VAR_BATTLETYPE, BATTLETYPE_FORCESHINY: Emerald scripted wild battles cannot be run from
	setwildbattle SPECIES_GYARADOS, 30, ITEM_NONE
	dowildbattle
	compare VAR_RESULT, 1
	goto_if_eq LakeOfRage_RedGyarados_NotBeaten
	removeobject 9
	goto LakeOfRage_RedGyarados_NotBeaten

LakeOfRageGyaradosCryText:
	.string "GYARADOS: Gyashaa!$"

LakeOfRage_RedGyarados_NotBeaten::
	additem ITEM_RED_SCALE, 1
	waitse
	message LakeOfRageGotRedScaleText
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	closemessage
	setvar VAR_RESULT, 0
	clearflag FLAG_LAKE_OF_RAGE_LANCE
	addobject 1
	releaseall
	end

LakeOfRageGotRedScaleText:
	.string "{PLAYER} obtained a\n"
	.string "RED SCALE.$"

LakeOfRage_WesleyScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_BLACKBELT_FROM_WESLEY, LakeOfRage_WesleyWednesdayScript
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 3
	goto_if_ne LakeOfRage_WesleyNotWednesdayScript
	goto_if_set FLAG_MET_WESLEY_OF_WEDNESDAY, LakeOfRage_WesleyScript_MetWesley
	message LakeOfRage_MeetWesleyText
	waitmessage
	waitbuttonpress
	setflag FLAG_MET_WESLEY_OF_WEDNESDAY
	goto LakeOfRage_WesleyScript_MetWesley

LakeOfRage_WesleyWednesdayScript::
	message LakeOfRage_WesleyWednesdayText
	waitmessage
	waitbuttonpress
	goto LakeOfRage_WesleyDoneScript

LakeOfRage_WesleyNotWednesdayScript::
	message LakeOfRage_WesleyNotWednesdayText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

LakeOfRage_WesleyScript_MetWesley::
	message LakeOfRage_WesleyGivesGiftText
	waitmessage
	waitbuttonpress
	@ TODO: verbosegiveitem BLACKBELT_I
	setvar VAR_RESULT, FALSE
	compare VAR_RESULT, FALSE
	goto_if_eq LakeOfRage_WesleyDoneScript
	setflag FLAG_GOT_BLACKBELT_FROM_WESLEY
	message LakeOfRage_WesleyGaveGiftText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

LakeOfRage_MeetWesleyText:
	.string "WESLEY: Well, how\n"
	.string "do you do?\p"
	.string "Seeing as how it's\n"
	.string "Wednesday today,\p"
	.string "I'm WESLEY of\n"
	.string "Wednesday.$"

LakeOfRage_WesleyWednesdayText:
	.string "WESLEY: Since you\n"
	.string "found me, you must\p"
	.string "have met my broth-\n"
	.string "ers and sisters.\p"
	.string "Or did you just\n"
	.string "get lucky?$"

LakeOfRage_WesleyDoneScript::
	closemessage
	releaseall
	end

LakeOfRage_WesleyNotWednesdayText:
	.string "WESLEY: Today's\n"
	.string "not Wednesday.\l"
	.string "That's too bad.$"

LakeOfRage_WesleyGivesGiftText:
	.string "Pleased to meet\n"
	.string "you. Please take a\l"
	.string "souvenir.$"

LakeOfRage_WesleyGaveGiftText:
	.string "WESLEY: BLACKBELT\n"
	.string "beefs up the power\l"
	.string "of fighting moves.$"

LakeOfRageTMDetect::
	lock
	@ TODO: itemball TM_DETECT

LakeOfRage_MagikarpHouseSignScript::
	lockall
	message LakeOfRage_FishingGurusHouseSignText
	waitmessage
	goto_if_set FLAG_CLEARED_ROCKET_HIDEOUT, LakeOfRage_MagikarpHouseSignScript_MagikarpLengthRecord
	waitbuttonpress
	closemessage
	releaseall
	end

LakeOfRage_FishingGurusHouseSignText:
	.string "FISHING GURU'S\n"
	.string "HOUSE$"

LakeOfRage_MagikarpHouseSignScript_MagikarpLengthRecord::
	waitbuttonpress
	@ TODO: special MagikarpHouseSign
	closemessage
	releaseall
	end

LakeOfRageSuperNerdScript_Text_0:
	.string "I heard this lake\n"
	.string "was made by ram-\l"
	.string "paging GYARADOS.\p"
	.string "I wonder if there\n"
	.string "is any connection\p"
	.string "to their mass out-\n"
	.string "break now?$"

LakeOfRageCooltrainerFScript_Text_0:
	.string "Did my eyes de-\n"
	.string "ceive me? I saw a\p"
	.string "red GYARADOS in\n"
	.string "the LAKE…\p"
	.string "But I thought\n"
	.string "GYARADOS were\l"
	.string "usually blue?$"

LakeOfRageSign_Text_0:
	.string "LAKE OF RAGE,\n"
	.string "also known as\l"
	.string "GYARADOS LAKE.$"
