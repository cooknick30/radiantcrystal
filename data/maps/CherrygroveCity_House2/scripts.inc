CherrygroveCity_House2_MapScripts::
	.byte 0


CherrygroveEvolutionSpeechHouseLassScript::
	lock
	message CherrygroveEvolutionSpeechHouseLassText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CherrygroveEvolutionSpeechHouseLassText:
	.string "POKéMON change?\p"
	.string "I would be shocked\n"
	.string "if one did that!$"

CherrygroveEvolutionSpeechHouseYoungsterScript::
	lock
	message CherrygroveEvolutionSpeechHouseYoungsterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CherrygroveEvolutionSpeechHouseYoungsterText:
	.string "POKéMON gain expe-\n"
	.string "rience in battle\p"
	.string "and change their\n"
	.string "form.$"

CherrygroveEvolutionSpeechHouseBookshelf::
	lockall
	goto Crystal_Std_MagazineBookshelfScript
