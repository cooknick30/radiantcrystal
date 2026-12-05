MoveDeletersHouse_MapScripts::
	.byte 0


MoveDeletersHouse_MoveDeleter::
	lock
	faceplayer
	@ TODO: special MoveDeletion
	waitbuttonpress
	closemessage
	releaseall
	end

MoveDeletersHouseBookshelf::
	lockall
	goto Crystal_Std_DifficultBookshelfScript
