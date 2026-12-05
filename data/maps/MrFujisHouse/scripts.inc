MrFujisHouse_MapScripts::
	.byte 0


MrFujisHouseSuperNerdScript::
	msgbox MrFujisHouseSuperNerdScript_Text_0, MSGBOX_NPC
	return


MrFujisHouseLassScript::
	msgbox MrFujisHouseLassScript_Text_0, MSGBOX_NPC
	return


MrFujisHouse_MrFujisPsyduck::
	lock
	message MrFujisHouse_MrFujisPsyduckText
	waitmessage
	playmoncry SPECIES_PSYDUCK, 0
	waitbuttonpress
	closemessage
	releaseall
	end

MrFujisHouse_MrFujisPsyduckText:
	.string "PSYDUCK: Gu-guwa?$"

MrFujisHouse_MrFujisNidorino::
	lock
	message MrFujisHouse_MrFujisNidorinoText
	waitmessage
	playmoncry SPECIES_NIDORINO, 0
	waitbuttonpress
	closemessage
	releaseall
	end

MrFujisHouse_MrFujisNidorinoText:
	.string "NIDORINO: Gyun!$"

MrFujisHouse_MrFujisPidgey::
	lock
	message MrFujisHouse_MrFujisPidgeyText
	waitmessage
	playmoncry SPECIES_PIDGEY, 0
	waitbuttonpress
	closemessage
	releaseall
	end

MrFujisHouse_MrFujisPidgeyText:
	.string "PIDGEY: Pijji!$"

MrFujisHouseBookshelf::
	lockall
	goto Crystal_Std_DifficultBookshelfScript

MrFujisHouseSuperNerdScript_Text_0:
	.string "MR.FUJI does live\n"
	.string "here, but he's not\p"
	.string "home now.\p"
	.string "He should be at\n"
	.string "the SOUL HOUSE.$"

MrFujisHouseLassScript_Text_0:
	.string "Some cold-hearted\n"
	.string "people stop caring\l"
	.string "for their POKéMON.\p"
	.string "Grandpa takes in\n"
	.string "the poor homeless\p"
	.string "POKéMON and takes\n"
	.string "care of them.$"
