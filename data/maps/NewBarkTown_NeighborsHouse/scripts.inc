NewBarkTown_NeighborsHouse_MapScripts::
	.byte 0


PlayersNeighborsDaughterScript::
	msgbox PlayersNeighborsDaughterScript_Text_0, MSGBOX_NPC
	return


PlayersNeighborScript::
	msgbox PlayersNeighborScript_Text_0, MSGBOX_NPC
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

PlayersNeighborsHouse_PlayerNeighborRadioText1:
	.string "PROF.OAK'S POKéMON\n"
	.string "TALK! Please tune\l"
	.string "in next time!$"

PlayersNeighborsHouse_PlayerNeighborRadioText2:
	.string "POKéMON CHANNEL!$"

PlayersNeighborsHouse_PlayerNeighborRadioText3:
	.string "This is DJ MARY,\n"
	.string "your co-host!$"

PlayersNeighborsHouse_PlayerNeighborRadioText4:
	.string "POKéMON!\n"
	.string "POKéMON CHANNEL…$"

PlayersNeighborsDaughterScript_Text_0:
	.string "PIKACHU is an\n"
	.string "evolved POKéMON.\p"
	.string "I was amazed by\n"
	.string "PROF.ELM's find-\l"
	.string "ings.\p"
	.string "He's so famous for\n"
	.string "his research on\l"
	.string "POKéMON evolution.\p"
	.string "…sigh…\p"
	.string "I wish I could be\n"
	.string "a researcher like\l"
	.string "him…$"

PlayersNeighborScript_Text_0:
	.string "My daughter is\n"
	.string "adamant about\p"
	.string "becoming PROF.\n"
	.string "ELM's assistant.\p"
	.string "She really loves\n"
	.string "POKéMON!\p"
	.string "But then, so do I!$"
