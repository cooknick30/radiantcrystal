Route26HealHouse_MapScripts::
	.byte 0


Route26HealHouseTeacherScript::
	lock
	faceplayer
	message Route26HealHouseRestAWhileText
	waitmessage
	waitbuttonpress
	closemessage
	fadescreen FADE_TO_BLACK
	@ TODO: special StubbedTrainerRankings_Healings
	playbgm MUS_HEAL, FALSE
	special HealPlayerParty
	delay 120
	fadescreen FADE_FROM_BLACK
	fadedefaultbgm
	message Route26HealHouseKeepAtItText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



Route26HealHouseBookshelf::
	lockall
	goto Crystal_Std_PictureBookshelfScript
