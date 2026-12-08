MoveDeletersHouse_MapScripts::
	.byte 0


MoveDeletersHouse_MoveDeleter::
	lock
	faceplayer
	goto LilycoveCity_MoveDeletersHouse_EventScript_MoveDeleter
	waitbuttonpress
	closemessage
	releaseall
	end

MoveDeletersHouseBookshelf::
	lockall
	goto Crystal_Std_DifficultBookshelfScript
