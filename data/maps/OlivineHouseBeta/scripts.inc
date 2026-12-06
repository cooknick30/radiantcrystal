OlivineHouseBeta_MapScripts::
	.byte 0


OlivineHouseBetaTeacherScript::
	msgbox OlivineHouseBeta_Text_OlivineHouseBetaTeacherText, MSGBOX_NPC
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


OlivineHouseBetaBookshelf1::
	lockall
	goto Crystal_Std_PictureBookshelfScript

OlivineHouseBetaBookshelf2::
	lockall
	goto Crystal_Std_MagazineBookshelfScript
