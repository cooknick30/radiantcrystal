GoldenrodCity_NameRatersHouse_MapScripts::
	.byte 0


GoldenrodNameRater::
	lock
	faceplayer
	call Crystal_EventScript_NameRater
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodNameRaterBookshelf::
	lockall
	goto Crystal_Std_DifficultBookshelfScript

GoldenrodNameRaterRadio::
	lockall
	goto Crystal_Std_Radio2Script
