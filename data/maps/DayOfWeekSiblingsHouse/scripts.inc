DayOfWeekSiblingsHouse_MapScripts::
	.byte 0


DayOfWeekSiblingsHousePokedexScript::
	lock
	message DayOfWeekSiblingsHousePokedexText1
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq DayOfWeekSiblingsHousePokedexScript_End
	message DayOfWeekSiblingsHousePokedexText2
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq DayOfWeekSiblingsHousePokedexScript_End
	message DayOfWeekSiblingsHousePokedexText3
	waitmessage
	waitbuttonpress
	goto DayOfWeekSiblingsHousePokedexScript_End


DayOfWeekSiblingsHousePokedexScript_End::
	closemessage
	releaseall
	end
