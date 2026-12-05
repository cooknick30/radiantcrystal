OlivineTimsHouse_MapScripts::
	.byte 0


OlivineTimsHouse_Tim::
	lock
	faceplayer
	@ TODO: trade NPC_TRADE_TIM
	waitbuttonpress
	closemessage
	releaseall
	end

OlivineTimsHouse_TimsHouseBookshelf::
	lockall
	goto Crystal_Std_MagazineBookshelfScript
