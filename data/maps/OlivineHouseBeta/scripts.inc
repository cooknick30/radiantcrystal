OlivineHouseBeta_MapScripts::
	.byte 0


OlivineHouseBetaTeacherScript::
	msgbox OlivineHouseBetaTeacherScript_Text_0, MSGBOX_NPC
	return


OlivineHouseBetaRhydonScript::
	lock
	message OlivineHouseBetaRhydonText
	waitmessage
	playmoncry SPECIES_RHYDON, 0
	waitbuttonpress
	closemessage
	releaseall
	end

OlivineHouseBetaRhydonText:
	.string "RHYDON: Gugooh!$"

OlivineHouseBetaBookshelf1::
	lockall
	goto Crystal_Std_PictureBookshelfScript

OlivineHouseBetaBookshelf2::
	lockall
	goto Crystal_Std_MagazineBookshelfScript

OlivineHouseBetaTeacherScript_Text_0:
	.string "When my POKéMON\n"
	.string "got sick, the\p"
	.string "PHARMACIST in\n"
	.string "ECRUTEAK made some\l"
	.string "medicine for me.$"
