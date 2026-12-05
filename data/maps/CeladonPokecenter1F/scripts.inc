CeladonPokecenter1F_MapScripts::
	.byte 0


CeladonPokecenter1FPharmacistScript::
	msgbox CeladonPokecenter1FPharmacistScript_Text_0, MSGBOX_NPC
	return


CeladonPokecenter1FCooltrainerFScript::
	msgbox CeladonPokecenter1FCooltrainerFScript_Text_0, MSGBOX_NPC
	return


CeladonPokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript

CeladonPokecenter1FGentlemanScript::
	lock
	goto Crystal_Std_HappinessCheckScript

CeladonPokecenter1F_CeladonEusine::
	lock
	faceplayer
	message CeladonPokecenter1F_CeladonEusineText1
	waitmessage
	waitbuttonpress
	setvar VAR_RESULT, 245
	@ TODO: special MonCheck
	compare VAR_RESULT, FALSE
	goto_if_eq CeladonPokecenter1F_CeladonEusine_NoSuicune
	@ TODO: special BeastsCheck
	compare VAR_RESULT, FALSE
	goto_if_ne CeladonPokecenter1F_CeladonEusine_HoOh
	message CeladonPokecenter1F_NoBeastsText
	waitmessage
	waitbuttonpress
	goto CeladonPokecenter1F_CeladonEusine_NoSuicune

CeladonPokecenter1F_CeladonEusineText1:
	.string "EUSINE: Hi!\p"
	.string "I'm back visiting\n"
	.string "my hometown.\p"
	.string "It's been quite a\n"
	.string "while.$"

CeladonPokecenter1F_CeladonEusine_NoSuicune::
	closemessage
	releaseall
	end

CeladonPokecenter1F_CeladonEusine_HoOh::
	message CeladonPokecenter1F_EusineLeavesCeladonText
	waitmessage
	waitbuttonpress
	closemessage
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 1
	goto_if_eq CeladonPokecenter1F_CeladonEusine_Location1
	applymovement 5, CeladonPokecenter1F_CeladonEusine_Movement1
	waitmovement 0
	goto CeladonPokecenter1F_CeladonEusine_Continue

CeladonPokecenter1F_NoBeastsText:
	.string "Oh, by the way,\n"
	.string "{PLAYER}.\p"
	.string "Have you caught\n"
	.string "the legendary\p"
	.string "POKéMON RAIKOU and\n"
	.string "ENTEI?\p"
	.string "………………\p"
	.string "Okay…\p"
	.string "If you catch even\n"
	.string "one, I hope that\l"
	.string "you'll inform me.\p"
	.string "I'm counting on\n"
	.string "you, {PLAYER}!$"

CeladonPokecenter1F_EusineLeavesCeladonText:
	.string "{PLAYER}, have you\n"
	.string "heard?\p"
	.string "There have been\n"
	.string "fresh rumors of a\p"
	.string "rainbow-colored\n"
	.string "POKéMON appearing\l"
	.string "at TIN TOWER.\p"
	.string "I've just had my\n"
	.string "party healed, so\p"
	.string "now I'm headed to\n"
	.string "ECRUTEAK.\p"
	.string "I'll be seeing\n"
	.string "you, {PLAYER}!$"

CeladonPokecenter1F_CeladonEusine_Location1::
	applymovement 5, CeladonPokecenter1F_CeladonEusine_Movement2
	waitmovement 0
	goto CeladonPokecenter1F_CeladonEusine_Continue

CeladonPokecenter1F_CeladonEusine_Movement1:
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

CeladonPokecenter1F_CeladonEusine_Continue::
	removeobject 5
	playse SE_EXIT
	waitse
	releaseall
	end

CeladonPokecenter1F_CeladonEusine_Movement2:
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

CeladonPokecenter1FPharmacistScript_Text_0:
	.string "TEAM ROCKET's\n"
	.string "hideout is in the\p"
	.string "basement of the\n"
	.string "GAME CORNER.\p"
	.string "Oh, wait. That was\n"
	.string "three years ago.$"

CeladonPokecenter1FCooltrainerFScript_Text_0:
	.string "ERIKA is a master\n"
	.string "of grass POKéMON.\p"
	.string "She'll make you\n"
	.string "pay if you don't\l"
	.string "watch yourself.$"
