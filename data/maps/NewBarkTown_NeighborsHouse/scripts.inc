NewBarkTown_NeighborsHouse_MapScripts::
	.byte 0


PlayersNeighborsDaughterScript::
	msgbox PlayersNeighborsHouse_Text_PlayersNeighborsDaughterText, MSGBOX_NPC
	return


PlayersNeighborScript::
	msgbox PlayersNeighborsHouse_Text_PlayersNeighborText, MSGBOX_NPC
	return


PlayersNeighborsHouseBookshelfScript::
	lockall
	goto Crystal_Std_MagazineBookshelfScript

PlayersNeighborsHouseRadioScript::
	lockall
	goto_if_set FLAG_GOT_A_POKEMON_FROM_ELM, PlayersNeighborsHouseRadioScript_NormalRadio
	goto_if_set FLAG_LISTENED_TO_INITIAL_RADIO, PlayersNeighborsHouseRadioScript_AbbreviatedRadio
	@ TODO: playmusic MUSIC_POKEMON_TALK
	message PlayersNeighborsHouse_PlayerNeighborRadioText1
	waitmessage
	delay 90
	message PlayersNeighborsHouse_PlayerNeighborRadioText2
	waitmessage
	delay 90
	message PlayersNeighborsHouse_PlayerNeighborRadioText3
	waitmessage
	delay 90
	fadeoutbgm 0
	message PlayersNeighborsHouse_PlayerNeighborRadioText4
	waitmessage
	delay 90
	closemessage
	setflag FLAG_LISTENED_TO_INITIAL_RADIO
	releaseall
	end

PlayersNeighborsHouseRadioScript_NormalRadio::
	goto Crystal_Std_Radio1Script

PlayersNeighborsHouseRadioScript_AbbreviatedRadio::
	message PlayersNeighborsHouse_PlayerNeighborRadioText4
	waitmessage
	delay 90
	closemessage
	releaseall
	end
