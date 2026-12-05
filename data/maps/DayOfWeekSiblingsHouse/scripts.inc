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

DayOfWeekSiblingsHousePokedexText1:
	.string "There's something\n"
	.string "written here.\p"
	.string "Read it?$"

DayOfWeekSiblingsHousePokedexScript_End::
	closemessage
	releaseall
	end

DayOfWeekSiblingsHousePokedexText2:
	.string "To my brothers and\n"
	.string "sisters:\p"
	.string "We take pride in\n"
	.string "serving POKéMON\l"
	.string "trainers.\p"
	.string "When trainers talk\n"
	.string "to you, give them\l"
	.string "something useful.\p"
	.string "Love,\n"
	.string "MONICA\p"
	.string "Keep reading?$"

DayOfWeekSiblingsHousePokedexText3:
	.string "Monday, MONICA\n"
	.string "ROUTE 40\p"
	.string "Tuesday, TUSCANY\n"
	.string "ROUTE 29\p"
	.string "Wednesday, WESLEY\n"
	.string "LAKE OF RAGE\p"
	.string "Thursday, ARTHUR\n"
	.string "ROUTE 36\p"
	.string "Friday, FRIEDA\n"
	.string "ROUTE 32\p"
	.string "Saturday, SANTOS\n"
	.string "BLACKTHORN CITY\p"
	.string "Sunday, SUNNY\n"
	.string "ROUTE 37$"
