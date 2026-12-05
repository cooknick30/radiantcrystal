FightingDojo_MapScripts::
	.byte 0


FightingDojoBlackBelt::
	msgbox FightingDojoBlackBelt_Text_0, MSGBOX_NPC
	return


FightingDojoFocusBand::
	finditem ITEM_FOCUS_BAND
	return


FightingDojoSign1::
	msgbox FightingDojoSign1_Text_0, MSGBOX_SIGN
	return


FightingDojoSign2::
	msgbox FightingDojoSign2_Text_0, MSGBOX_SIGN
	return


FightingDojoBlackBelt_Text_0:
	.string "Hello!\p"
	.string "KARATE KING, the\n"
	.string "FIGHTING DOJO's\p"
	.string "master, is in a\n"
	.string "cave in JOHTO for\l"
	.string "training.$"

FightingDojoSign1_Text_0:
	.string "What goes around\n"
	.string "comes around!$"

FightingDojoSign2_Text_0:
	.string "Enemies on every\n"
	.string "side!$"
