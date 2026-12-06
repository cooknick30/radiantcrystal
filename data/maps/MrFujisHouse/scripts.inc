MrFujisHouse_MapScripts::
	.byte 0


MrFujisHouseSuperNerdScript::
	msgbox MrFujisHouse_Text_MrFujisHouseSuperNerdText, MSGBOX_NPC
	return


MrFujisHouseLassScript::
	msgbox MrFujisHouse_Text_MrFujisHouseLassText, MSGBOX_NPC
	return


MrFujisHouse_MrFujisPsyduck::
	lock
	message MrFujisHouse_MrFujisPsyduckText
	waitmessage
	playmoncry SPECIES_PSYDUCK, 0
	waitbuttonpress
	closemessage
	releaseall
	end


MrFujisHouse_MrFujisNidorino::
	lock
	message MrFujisHouse_MrFujisNidorinoText
	waitmessage
	playmoncry SPECIES_NIDORINO, 0
	waitbuttonpress
	closemessage
	releaseall
	end


MrFujisHouse_MrFujisPidgey::
	lock
	message MrFujisHouse_MrFujisPidgeyText
	waitmessage
	playmoncry SPECIES_PIDGEY, 0
	waitbuttonpress
	closemessage
	releaseall
	end


MrFujisHouseBookshelf::
	lockall
	goto Crystal_Std_DifficultBookshelfScript
