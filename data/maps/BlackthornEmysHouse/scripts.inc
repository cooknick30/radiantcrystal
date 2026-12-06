BlackthornEmysHouse_MapScripts::
	.byte 0


BlackthornEmysHouse_Emy::
	lock
	faceplayer
	@ TODO: trade NPC_TRADE_EMY
	waitbuttonpress
	closemessage
	releaseall
	end

BlackthornEmysHouse_EmysHouseBookshelf::
	lockall
	goto Crystal_Std_MagazineBookshelfScript
