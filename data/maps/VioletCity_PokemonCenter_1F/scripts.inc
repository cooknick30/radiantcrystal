VioletCity_PokemonCenter_1F_MapScripts::
	.byte 0


VioletPokecenter1FGameboyKidScript::
	msgbox VioletPokecenter1FGameboyKidScript_Text_0, MSGBOX_NPC
	return


VioletPokecenter1FGentlemanScript::
	msgbox VioletPokecenter1FGentlemanScript_Text_0, MSGBOX_NPC
	return


VioletPokecenter1FYoungsterScript::
	msgbox VioletPokecenter1FYoungsterScript_Text_0, MSGBOX_NPC
	return


VioletPokecenter1F_VioletPokecenterNurse::
	lock
	goto Crystal_Std_PokecenterNurseScript

VioletPokecenter1F_ElmsAideScript::
	lock
	faceplayer
	goto_if_set FLAG_REFUSED_TO_TAKE_EGG_FROM_ELMS_AIDE, VioletPokecenter1F_ElmsAideScript_SecondTimeAsking
	message VioletPokecenter1F_VioletPokecenterElmsAideFavorText
	waitmessage
	goto VioletPokecenter1F_ElmsAideScript_AskTakeEgg

VioletPokecenter1F_ElmsAideScript_SecondTimeAsking::
	message VioletPokecenter1F_VioletPokecenterElmsAideAskEggText
	waitmessage
	goto VioletPokecenter1F_ElmsAideScript_AskTakeEgg

VioletPokecenter1F_VioletPokecenterElmsAideFavorText:
	.string "{PLAYER}, long\n"
	.string "time, no see.\p"
	.string "PROF.ELM asked me\n"
	.string "to find you.\p"
	.string "He has another\n"
	.string "favor to ask.\p"
	.string "Would you take the\n"
	.string "POKéMON EGG?$"

VioletPokecenter1F_ElmsAideScript_AskTakeEgg::
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq VioletPokecenter1F_ElmsAideScript_RefusedEgg
	getpartysize
	compare VAR_RESULT, 6
	goto_if_eq VioletPokecenter1F_ElmsAideScript_PartyFull
	@ TODO: giveegg TOGEPI, EGG_LEVEL
	bufferstring 1, VioletPokecenter1F_ElmsAideScript_eggname
	call VioletPokecenter1F_ElmsAideScript_AideGivesEgg_Call
	setflag FLAG_GOT_TOGEPI_EGG_FROM_ELMS_AIDE
	clearflag FLAG_ELMS_AIDE_IN_LAB
	clearflag FLAG_TOGEPI_HATCHED
	setvar VAR_SCENE_ROUTE_32, SCENE_ROUTE32_OFFER_SLOWPOKETAIL
	message VioletPokecenter1F_VioletPokecenterElmsAideGiveEggText
	waitmessage
	waitbuttonpress
	closemessage
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 1
	goto_if_eq VioletPokecenter1F_ElmsAideScript_AideWalksAroundPlayer
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	applymovement 5, VioletPokecenter1F_MovementData_AideWalksStraightOutOfPokecenter
	waitmovement 0
	playse SE_EXIT
	removeobject 5
	waitse
	releaseall
	end

VioletPokecenter1F_VioletPokecenterElmsAideAskEggText:
	.string "{PLAYER}, will you\n"
	.string "take the EGG?$"

VioletPokecenter1F_ElmsAideScript_RefusedEgg::
	message VioletPokecenter1F_VioletPokecenterElmsAideRefuseText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_REFUSED_TO_TAKE_EGG_FROM_ELMS_AIDE
	releaseall
	end

VioletPokecenter1F_ElmsAideScript_PartyFull::
	message VioletPokecenter1F_VioletCityElmsAideFullPartyText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

VioletPokecenter1F_ElmsAideScript_eggname:
	.string "EGG$"

VioletPokecenter1F_ElmsAideScript_AideGivesEgg_Call::
	goto Crystal_Std_ReceiveTogepiEggScript_Call

VioletPokecenter1F_VioletPokecenterElmsAideGiveEggText:
	.string "We discovered that\n"
	.string "a POKéMON will not\p"
	.string "hatch until it\n"
	.string "grows in the EGG.\p"
	.string "It also has to be\n"
	.string "with other active\l"
	.string "POKéMON to hatch.\p"
	.string "{PLAYER}, you're\n"
	.string "the only person\l"
	.string "we can rely on.\p"
	.string "Please call PROF.\n"
	.string "ELM when that EGG\l"
	.string "hatches!$"

VioletPokecenter1F_ElmsAideScript_AideWalksAroundPlayer::
	applymovement 5, VioletPokecenter1F_MovementData_AideWalksLeftToExitPokecenter
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	applymovement 5, VioletPokecenter1F_MovementData_AideFinishesLeavingPokecenter
	waitmovement 0
	playse SE_EXIT
	removeobject 5
	waitse
	releaseall
	end

VioletPokecenter1F_MovementData_AideWalksStraightOutOfPokecenter:
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

VioletPokecenter1F_VioletPokecenterElmsAideRefuseText:
	.string "B-but… PROF.ELM\n"
	.string "asked for you…$"

VioletPokecenter1F_VioletCityElmsAideFullPartyText:
	.string "Oh, no. You can't\n"
	.string "carry any more\l"
	.string "POKéMON with you.\p"
	.string "I'll wait here\n"
	.string "while you make\l"
	.string "room for the EGG.$"

VioletPokecenter1F_MovementData_AideWalksLeftToExitPokecenter:
	walk_left
	walk_down
	step_end

VioletPokecenter1F_MovementData_AideFinishesLeavingPokecenter:
	walk_down
	walk_down
	walk_down
	step_end

VioletPokecenter1FGameboyKidScript_Text_0:
	.string "A guy named BILL\n"
	.string "made the POKéMON\l"
	.string "PC storage system.$"

VioletPokecenter1FGentlemanScript_Text_0:
	.string "It was around\n"
	.string "three years ago.\p"
	.string "TEAM ROCKET was up\n"
	.string "to no good with\l"
	.string "POKéMON.\p"
	.string "But justice pre-\n"
	.string "vailed--a young\l"
	.string "kid broke 'em up.$"

VioletPokecenter1FYoungsterScript_Text_0:
	.string "POKéMON are smart.\n"
	.string "They won't obey a\p"
	.string "trainer they don't\n"
	.string "respect.\p"
	.string "Without the right\n"
	.string "GYM BADGES, they\p"
	.string "will just do as\n"
	.string "they please.$"
