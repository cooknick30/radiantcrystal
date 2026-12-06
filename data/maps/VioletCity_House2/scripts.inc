VioletCity_House2_MapScripts::
	.byte 0


VioletKylesHousePokefanMScript::
	msgbox VioletKylesHouse_Text_VioletKylesHousePokefanMText, MSGBOX_NPC
	return


VioletKylesHouse_Kyle::
	lock
	faceplayer
	setvar VAR_0x8008, 1  @ NPC_TRADE_KYLE
	call Crystal_EventScript_NPCTrade
	waitbuttonpress
	closemessage
	releaseall
	end
