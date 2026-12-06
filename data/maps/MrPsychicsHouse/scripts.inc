MrPsychicsHouse_MapScripts::
	.byte 0


MrPsychicsHouse_MrPsychic::
	lock
	faceplayer
	goto_if_set FLAG_GOT_TM29_PSYCHIC, MrPsychicsHouse_MrPsychic_AlreadyGotItem
	message MrPsychicsHouse_MrPsychicText1
	waitmessage
	waitbuttonpress
	@ TODO: verbosegiveitem TM_PSYCHIC_M
	setvar VAR_RESULT, FALSE
	compare VAR_RESULT, FALSE
	goto_if_eq MrPsychicsHouse_MrPsychic_Done
	setflag FLAG_GOT_TM29_PSYCHIC
	goto MrPsychicsHouse_MrPsychic_AlreadyGotItem

MrPsychicsHouse_MrPsychic_AlreadyGotItem::
	message MrPsychicsHouse_MrPsychicText2
	waitmessage
	waitbuttonpress
	goto MrPsychicsHouse_MrPsychic_Done


MrPsychicsHouse_MrPsychic_Done::
	closemessage
	releaseall
	end


MrPsychicsHouseBookshelf::
	lockall
	goto Crystal_Std_DifficultBookshelfScript
