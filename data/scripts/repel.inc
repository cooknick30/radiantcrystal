@ When a Repel wears off and the bag still holds one, UpdateRepelCounter
@ puts it in VAR_0x8004 and the player is offered to use it right away.
EventScript_RepelWoreOff:: @ 82A4B2A
	lockall
	compare VAR_0x8004, ITEM_NONE
	goto_if_eq EventScript_RepelWoreOffNoneLeft
	bufferitemname 0, VAR_0x8004
	msgbox Text_RepelWoreOffUseAnother, MSGBOX_YESNO
	compare VAR_RESULT, NO
	goto_if_eq EventScript_RepelWoreOffEnd
	special UseRepelFromField
	playse SE_REPEL
	waitse
	msgbox Text_UsedAnotherRepel, MSGBOX_DEFAULT
EventScript_RepelWoreOffEnd:
	closemessage
	releaseall
	end

EventScript_RepelWoreOffNoneLeft:
	msgbox Text_RepelWoreOff, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Text_RepelWoreOff: @ 82A4B33
	.string "REPEL's effect wore off…$"

Text_RepelWoreOffUseAnother:
	.string "REPEL's effect wore off…\n"
	.string "Use another {STR_VAR_1}?$"

Text_UsedAnotherRepel:
	.string "{PLAYER} used the\n"
	.string "{STR_VAR_1}.$"
