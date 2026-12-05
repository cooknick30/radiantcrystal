BurnedTower1F_MapScripts::
	.byte 0


BurnedTower1FRock::
	end


BurnedTower1FEusineScript::
	msgbox BurnedTower1FEusineScript_Text_0, MSGBOX_NPC
	return


BurnedTower1F_ObjectEvent::
	end


BurnedTower1FMortyScript::
	msgbox BurnedTower1FMortyScript_Text_0, MSGBOX_NPC
	return


BurnedTower1FHPUp::
	finditem ITEM_HP_UP
	return


BurnedTowerRivalBattleScript::
	end


BurnedTower1FEusineScript_Text_0:
	.string "EUSINE: I heard\n"
	.string "that SUICUNE is in\p"
	.string "this BURNED TOWER,\n"
	.string "so I came to look.\p"
	.string "But where exactly\n"
	.string "could it be?$"

BurnedTower1FMortyScript_Text_0:
	.string "MORTY: ECRUTEAK's\n"
	.string "GYM LEADER has to\p"
	.string "study what are\n"
	.string "said to be the\p"
	.string "legendary POKéMON\n"
	.string "--SUICUNE, ENTEI\l"
	.string "and RAIKOU.\p"
	.string "EUSINE is here, so\n"
	.string "I've decided to\p"
	.string "investigate the\n"
	.string "TOWER with him.$"
