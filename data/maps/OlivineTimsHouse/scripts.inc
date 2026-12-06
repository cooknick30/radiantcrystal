OlivineTimsHouse_MapScripts::
	.byte 0


OlivineTimsHouse_Tim::
	lock
	faceplayer
	setvar VAR_0x8008, 2  @ NPC_TRADE_TIM
	call Crystal_EventScript_NPCTrade
	waitbuttonpress
	closemessage
	releaseall
	end

OlivineTimsHouse_TimsHouseBookshelf::
	lockall
	goto Crystal_Std_MagazineBookshelfScript
