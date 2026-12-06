@ The engine's own scripts for this map before it was reconverted from
@ pokecrystal. Kept because engine code and shared scripts call them.

GoldenrodCity_PokemonCenter_1F_LegacyMapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodCity_PokemonCenter_1F_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

GoldenrodCity_PokemonCenter_1F_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION:
	setrespawn HEAL_LOCATION_GOLDENROD_CITY
	setflag FLAG_HIDE_GOLDENROD_PC_DORMANT_LINK
	return


GoldenrodCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, 1
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	return


GoldenrodCity_PokemonCenter_1F_EventScript_DormantLink::
	end


GoldenrodCity_PokemonCenter_1F_EventScript_GameBoyKid::
	msgbox GoldenrodOriginal_Text_GameboyKidText, MSGBOX_NPC
	return


GoldenrodCity_PokemonCenter_1F_EventScript_TypeAdvantageGirl::
	msgbox GoldenrodOriginal_Text_LassText, MSGBOX_NPC
	return


GoldenrodCity_PokemonCenter_1F_EventScript_EonMail::
	lock
	faceplayer
	msgbox GoldenrodOriginal_Text_PokefanFDoYouHaveEonMailText, MSGBOX_DEFAULT
	msgbox GoldenrodOriginal_Text_AskGiveAwayAnEonMailText, MSGBOX_YESNO
	compare VAR_RESULT, NO
	goto_if_eq GoldenrodCity_PokemonCenter_1F_EventScript_EonMail_2
	specialvar VAR_RESULT, CrystalExchangeEonMail
	switch VAR_RESULT
	case 0, GoldenrodCity_PokemonCenter_1F_EventScript_EonMail_6
	case 2, GoldenrodCity_PokemonCenter_1F_EventScript_EonMail_7
	case 1, GoldenrodCity_PokemonCenter_1F_EventScript_EonMail_8
GoldenrodCity_PokemonCenter_1F_EventScript_EonMail_1:
	release
	return

GoldenrodCity_PokemonCenter_1F_EventScript_EonMail_2:
	msgbox GoldenrodOriginal_Text_PokefanFTooBadText, MSGBOX_DEFAULT
	goto GoldenrodCity_PokemonCenter_1F_EventScript_EonMail_1

GoldenrodCity_PokemonCenter_1F_EventScript_EonMail_6:
	msgbox GoldenrodOriginal_Text_PokefanFTooBadText, MSGBOX_DEFAULT
	goto GoldenrodCity_PokemonCenter_1F_EventScript_EonMail_1

GoldenrodCity_PokemonCenter_1F_EventScript_EonMail_7:
	msgbox GoldenrodOriginal_Text_PlayerGaveAwayTheEonMailText, MSGBOX_DEFAULT
	msgbox GoldenrodOriginal_Text_PokefanFThisIsForYouText, MSGBOX_DEFAULT
	msgbox GoldenrodOriginal_Text_PokefanFAnotherTimeThenText, MSGBOX_DEFAULT
	goto GoldenrodCity_PokemonCenter_1F_EventScript_EonMail_1

GoldenrodCity_PokemonCenter_1F_EventScript_EonMail_8:
	msgbox GoldenrodOriginal_Text_PlayerGaveAwayTheEonMailText, MSGBOX_DEFAULT
	msgbox GoldenrodOriginal_Text_PokefanFThisIsForYouText, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message GoldenrodCity_PokemonCenter_1F_EventScript_EonMail_Text_0
	waitmessage
	waitfanfare
	waitbuttonpress
	msgbox GoldenrodOriginal_Text_PokefanFDaughterWillBeDelightedText, MSGBOX_DEFAULT
	goto GoldenrodCity_PokemonCenter_1F_EventScript_EonMail_1


GoldenrodCity_PokemonCenter_1F_EventScript_EonMail_Text_0:
	.string "{PLAYER} received REVIVE!$"

GoldenrodOriginal_Text_GameboyKidText::
	.string "The COLOSSEUM\nupstairs is for\llink battles.\pBattle records are\nposted on the\pwall, so I can't\nafford to lose.$"

GoldenrodOriginal_Text_LassText::
	.string "A higher level\nPOKéMON doesn't\lalways win.\pAfter all, it may\nhave a type dis-\ladvantage.\pI don't think\nthere is a single\pPOKéMON that is\nthe toughest.$"

GoldenrodOriginal_Text_PokefanFDoYouHaveEonMailText::
	.string "Oh my, your pack\nlooks so heavy!\pOh! Do you happen\nto have something\lnamed EON MAIL?\pMy daughter is\nafter one.\pYou can part with\none, can't you?$"

GoldenrodOriginal_Text_AskGiveAwayAnEonMailText::
	.string "Give away an EON\nMAIL?$"

GoldenrodOriginal_Text_PokefanFThisIsForYouText::
	.string "Oh, that's great!\nThank you, honey!\pHere, this is for\nyou in return!$"

GoldenrodOriginal_Text_PokefanFDaughterWillBeDelightedText::
	.string "My daughter will\nbe delighted!$"

GoldenrodOriginal_Text_PokefanFTooBadText::
	.string "Oh? You don't have\none? Too bad.$"

GoldenrodOriginal_Text_PokefanFAnotherTimeThenText::
	.string "Oh… Well, another\ntime, then.$"

GoldenrodOriginal_Text_PlayerGaveAwayTheEonMailText::
	.string "{PLAYER} gave away\nthe EON MAIL.$"
