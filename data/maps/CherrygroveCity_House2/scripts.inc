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


CherrygroveEvolutionSpeechHouseYoungsterScript::
	lock
	message CherrygroveEvolutionSpeechHouseYoungsterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


CherrygroveEvolutionSpeechHouseBookshelf::
	lockall
	goto Crystal_Std_MagazineBookshelfScript
