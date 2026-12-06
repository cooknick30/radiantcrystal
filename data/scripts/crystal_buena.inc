@ Buena's Password (Radio Tower 2F): the specials of pokecrystal engine/events/buena.asm.

@ special AskRememberPassword: yes/no, VAR_RESULT = TRUE for yes
Crystal_EventScript_AskRememberPassword::
	yesnobox 20, 8
	return

@ special BuenasPassword: pick today's password from its category (src/buenas_password.c);
@ VAR_RESULT = TRUE when it is the one Buena gave on the radio
Crystal_EventScript_BuenasPassword::
	special BuenasPasswordMultichoice
	waitstate
	return

@ special BuenaPrize: trade Blue Card points for prizes (data/items/buena_prizes.asm)
Crystal_EventScript_BuenaPrize::
	special ShowPointsWindowAtTopLeft
Crystal_EventScript_BuenaPrize_Ask:
	message CrystalBuena_AskWhichPrizeText
	waitmessage
	setvar VAR_0x8004, SCROLL_MULTI_BLUE_CARD_PRIZES
	setvar VAR_0x8005, 0
	special ShowScrollableMultichoice
	waitstate
	special Crystal_GetBuenaPrize
	compare VAR_RESULT, FALSE
	goto_if_eq Crystal_EventScript_BuenaPrize_Done
	bufferitemname 0, VAR_0x8006
	message Crystal_Buena_IsThatRightText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, NO
	goto_if_eq Crystal_EventScript_BuenaPrize_Ask
	compare VAR_BLUE_CARD_BALANCE, VAR_0x8007
	goto_if_lt Crystal_EventScript_BuenaPrize_NotEnough
	checkitemspace VAR_0x8006, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Crystal_EventScript_BuenaPrize_NoRoom
	additem VAR_0x8006, 1
	subvar VAR_BLUE_CARD_BALANCE, VAR_0x8007
	special UpdatePointsWindow
	playse SE_SHOP
	message CrystalBuena_HereYouGoText
	waitmessage
	waitse
	waitbuttonpress
	goto Crystal_EventScript_BuenaPrize_Ask

Crystal_EventScript_BuenaPrize_NotEnough:
	message CrystalBuena_NotEnoughPointsText
	waitmessage
	waitbuttonpress
	goto Crystal_EventScript_BuenaPrize_Ask

Crystal_EventScript_BuenaPrize_NoRoom:
	message CrystalBuena_NoRoomText
	waitmessage
	waitbuttonpress
	goto Crystal_EventScript_BuenaPrize_Ask

Crystal_EventScript_BuenaPrize_Done:
	special HidePointsWindow
	message CrystalBuena_ComeAgainText
	waitmessage
	waitbuttonpress
	return

Crystal_Buena_IsThatRightText:
	.string "{STR_VAR_1}?\n"
	.string "Is that right?$"
