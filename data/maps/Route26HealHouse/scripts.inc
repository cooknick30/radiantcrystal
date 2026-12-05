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

Route26HealHouseRestAWhileText:
	.string "Your POKéMON look\n"
	.string "a little tired.\p"
	.string "You should rest\n"
	.string "them a while.$"

Route26HealHouseKeepAtItText:
	.string "There!\p"
	.string "Your POKéMON are\n"
	.string "looking good!\p"
	.string "Keep at it!$"

Route26HealHouseBookshelf::
	lockall
	goto Crystal_Std_PictureBookshelfScript
