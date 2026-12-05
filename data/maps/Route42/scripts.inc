Route42_MapScripts::
	.byte 0


Route42UltraBall::
	finditem ITEM_ULTRA_BALL
	return


Route42SuperPotion::
	finditem ITEM_SUPER_POTION
	return


Route42Sign1::
	msgbox Route42Sign1_Text_0, MSGBOX_SIGN
	return


MtMortarSign1::
	msgbox MtMortarSign1_Text_0, MSGBOX_SIGN
	return


MtMortarSign2::
	msgbox MtMortarSign1_Text_0, MSGBOX_SIGN
	return


Route42Sign2::
	msgbox Route42Sign1_Text_0, MSGBOX_SIGN
	return


Route42_TrainerFisherTully::
	trainerbattle_single TRAINER_FISHER_TULLY_1, Route42_FisherTullySeenText, Route42_FisherTullyBeatenText
	goto Route42_TrainerFisherTully_Script

Route42_FisherTullySeenText:
	.string "Let me demonstrate\n"
	.string "the power of the\l"
	.string "POKéMON I caught!$"

Route42_FisherTullyBeatenText:
	.string "What? That's not\n"
	.string "right.$"

Route42_TrainerFisherTully_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_FISHER_TULLY
	goto_if_set FLAG_ENGINE_TULLY_READY_FOR_REMATCH, Route42_TrainerFisherTully_WantsBattle
	goto_if_set FLAG_ENGINE_TULLY_HAS_WATER_STONE, Route42_TrainerFisherTully_HasWaterStone
	@ TODO: checkcellnum PHONE_FISHER_TULLY
	goto_if_set FLAG_ENGINE_TULLY_HAS_WATER_STONE, Route42_TrainerFisherTully_NumberAccepted
	goto_if_set FLAG_TULLY_ASKED_FOR_PHONE_NUMBER, Route42_TrainerFisherTully_AskedAlready
	message Route42_FisherTullyAfterBattleText
	waitmessage
	waitbuttonpress
	setflag FLAG_TULLY_ASKED_FOR_PHONE_NUMBER
	call Route42_TrainerFisherTully_AskNumber1_Call
	goto Route42_TrainerFisherTully_AskForNumber

Route42_TrainerFisherTully_WantsBattle::
	call Route42_TrainerFisherTully_Rematch_Call
	@ TODO: readmem wTullyFightCount
	compare VAR_RESULT, 3
	goto_if_eq Route42_TrainerFisherTully_Fight3
	compare VAR_RESULT, 2
	goto_if_eq Route42_TrainerFisherTully_Fight2
	compare VAR_RESULT, 1
	goto_if_eq Route42_TrainerFisherTully_Fight1
	compare VAR_RESULT, 0
	goto_if_eq Route42_TrainerFisherTully_LoadFight0
	goto Route42_TrainerFisherTully_Fight3

Route42_TrainerFisherTully_HasWaterStone::
	call Route42_TrainerFisherTully_Gift_Call
	giveitem ITEM_WATER_STONE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route42_TrainerFisherTully_NoRoom
	clearflag FLAG_ENGINE_TULLY_HAS_WATER_STONE
	setflag FLAG_TULLY_GAVE_WATER_STONE
	goto Route42_TrainerFisherTully_NumberAccepted

Route42_TrainerFisherTully_NumberAccepted::
	goto Crystal_Std_NumberAcceptedMScript

Route42_TrainerFisherTully_AskedAlready::
	call Route42_TrainerFisherTully_AskNumber2_Call
	goto Route42_TrainerFisherTully_AskForNumber

Route42_FisherTullyAfterBattleText:
	.string "I want to become\n"
	.string "the trainer CHAMP\p"
	.string "using the POKéMON\n"
	.string "I caught.\p"
	.string "That's the best\n"
	.string "part of fishing!$"

Route42_TrainerFisherTully_AskNumber1_Call::
	goto Crystal_Std_AskNumber1MScript_Call

Route42_TrainerName_TULLY1:
	.string "TULLY$"

Route42_TrainerFisherTully_AskForNumber::
	@ TODO: askforphonenumber PHONE_FISHER_TULLY
	compare VAR_RESULT, 1
	goto_if_eq Route42_TrainerFisherTully_PhoneFull
	compare VAR_RESULT, 2
	goto_if_eq Route42_TrainerFisherTully_NumberDeclined
	bufferstring 0, Route42_TrainerName_TULLY1
	call Route42_TrainerFisherTully_RegisteredNumber_Call
	goto Route42_TrainerFisherTully_NumberAccepted

Route42_TrainerFisherTully_Rematch_Call::
	goto Crystal_Std_RematchMScript_Call

Route42_TrainerFisherTully_Fight3::
	goto_if_set FLAG_RESTORED_POWER_TO_KANTO, Route42_TrainerFisherTully_LoadFight3
	goto Route42_TrainerFisherTully_Fight2

Route42_TrainerFisherTully_Fight2::
	goto_if_set FLAG_BEAT_ELITE_FOUR, Route42_TrainerFisherTully_LoadFight2
	goto Route42_TrainerFisherTully_Fight1

Route42_TrainerFisherTully_Fight1::
	goto_if_set FLAG_CLEARED_ROCKET_HIDEOUT, Route42_TrainerFisherTully_LoadFight1
	goto Route42_TrainerFisherTully_LoadFight0

Route42_TrainerFisherTully_LoadFight0::
	trainerbattle_no_intro TRAINER_FISHER_TULLY_1, Crystal_Text_Empty
	@ TODO: loadmem wTullyFightCount, 1
	clearflag FLAG_ENGINE_TULLY_READY_FOR_REMATCH
	releaseall
	end

Route42_TrainerFisherTully_Gift_Call::
	goto Crystal_Std_GiftMScript_Call

Route42_TrainerFisherTully_NoRoom::
	goto Route42_TrainerFisherTully_PackFull

Route42_TrainerFisherTully_AskNumber2_Call::
	goto Crystal_Std_AskNumber2MScript_Call

Route42_TrainerFisherTully_PhoneFull::
	goto Crystal_Std_PhoneFullMScript

Route42_TrainerFisherTully_NumberDeclined::
	goto Crystal_Std_NumberDeclinedMScript

Route42_TrainerFisherTully_RegisteredNumber_Call::
	goto Crystal_Std_RegisteredNumberMScript_Call

Route42_TrainerFisherTully_LoadFight3::
	trainerbattle_no_intro TRAINER_FISHER_TULLY_4, Crystal_Text_Empty
	clearflag FLAG_ENGINE_TULLY_READY_FOR_REMATCH
	releaseall
	end

Route42_TrainerFisherTully_LoadFight2::
	trainerbattle_no_intro TRAINER_FISHER_TULLY_3, Crystal_Text_Empty
	@ TODO: loadmem wTullyFightCount, 3
	clearflag FLAG_ENGINE_TULLY_READY_FOR_REMATCH
	releaseall
	end

Route42_TrainerFisherTully_LoadFight1::
	trainerbattle_no_intro TRAINER_FISHER_TULLY_2, Crystal_Text_Empty
	@ TODO: loadmem wTullyFightCount, 2
	clearflag FLAG_ENGINE_TULLY_READY_FOR_REMATCH
	releaseall
	end

Route42_TrainerFisherTully_PackFull::
	goto Crystal_Std_PackFullMScript

Route42_TrainerHikerBenjamin::
	trainerbattle_single TRAINER_HIKER_BENJAMIN, Route42_HikerBenjaminSeenText, Route42_HikerBenjaminBeatenText
	goto Route42_TrainerHikerBenjamin_Script

Route42_HikerBenjaminSeenText:
	.string "Ah, it's good to\n"
	.string "be outside!\l"
	.string "I feel so free!$"

Route42_HikerBenjaminBeatenText:
	.string "Gahahah!$"

Route42_TrainerHikerBenjamin_Script::
	message Route42_HikerBenjaminAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route42_HikerBenjaminAfterBattleText:
	.string "Losing feels in-\n"
	.string "significant if you\p"
	.string "look up at the big\n"
	.string "sky!$"

Route42_TrainerPokemaniacShane::
	trainerbattle_single TRAINER_POKEMANIAC_SHANE, Route42_PokemaniacShaneSeenText, Route42_PokemaniacShaneBeatenText
	goto Route42_TrainerPokemaniacShane_Script

Route42_PokemaniacShaneSeenText:
	.string "HEY!\p"
	.string "This is my secret\n"
	.string "place! Get lost,\l"
	.string "you outsider!$"

Route42_PokemaniacShaneBeatenText:
	.string "I should have used\n"
	.string "my MOON STONE…$"

Route42_TrainerPokemaniacShane_Script::
	message Route42_PokemaniacShaneAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route42_PokemaniacShaneAfterBattleText:
	.string "You're working on\n"
	.string "a POKéDEX?\p"
	.string "Wow, you must know\n"
	.string "some pretty rare\l"
	.string "POKéMON!\p"
	.string "May I please see\n"
	.string "it. Please?$"

Route42_ObjectEvent::
	lock
	faceplayer
	message Route42_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route42_ObjectEventText:
	.string "Object event$"

Route42SuicuneScript::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	delay 30
	playse SE_WARP_OUT
	applymovement 9, Route42SuicuneMovement
	waitmovement 0
	removeobject 9
	delay 20
	setvar VAR_SCENE_ROUTE_42, SCENE_ROUTE42_NOOP
	clearflag FLAG_SAW_SUICUNE_ON_ROUTE_36
	setvar VAR_SCENE_ROUTE_36, SCENE_ROUTE36_SUICUNE
	releaseall
	end

Route42SuicuneMovement:
	@ set_sliding: no walking animation in Crystal; Emerald walks normally
	jump_2_up
	jump_2_up
	jump_2_up
	jump_2_right
	jump_2_right
	jump_2_right
	@ remove_sliding: no walking animation in Crystal; Emerald walks normally
	step_end

Route42Sign1_Text_0:
	.string "ROUTE 42\p"
	.string "ECRUTEAK CITY -\n"
	.string "MAHOGANY TOWN$"

MtMortarSign1_Text_0:
	.string "MT.MORTAR\p"
	.string "WATERFALL CAVE\n"
	.string "INSIDE$"
