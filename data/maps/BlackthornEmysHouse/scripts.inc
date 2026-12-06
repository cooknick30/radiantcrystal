BlackthornEmysHouse_MapScripts::
	.byte 0


BlackthornEmysHouse_Emy::
	lock
	faceplayer
	setvar VAR_0x8008, 3  @ NPC_TRADE_EMY
	call Crystal_EventScript_NPCTrade
	waitbuttonpress
	closemessage
	releaseall
	end

BlackthornEmysHouse_EmysHouseBookshelf::
	lockall
	goto Crystal_Std_MagazineBookshelfScript
