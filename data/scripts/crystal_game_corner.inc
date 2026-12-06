@ Hand-written support for the converted game corner and Lucky Number Show
@ scripts (porting/crystal_port). C side: src/crystal_game_corner.c.

@ special SlotMachine: VAR_RESULT is TRUE for a lucky machine.
Crystal_EventScript_SlotMachine::
	copyvar VAR_0x8004, VAR_RESULT
	call Crystal_EventScript_CheckCoinsAndCoinCase
	compare VAR_RESULT, FALSE
	goto_if_eq Crystal_EventScript_GameCornerGameDone
	special Crystal_PlaySlotMachine
	waitstate
	return

@ special CardFlip
Crystal_EventScript_CardFlip::
	call Crystal_EventScript_CheckCoinsAndCoinCase
	compare VAR_RESULT, FALSE
	goto_if_eq Crystal_EventScript_GameCornerGameDone
	special PlayCardFlip
	waitstate
Crystal_EventScript_GameCornerGameDone::
	return

@ VAR_RESULT: TRUE when the player can play, else says why not.
Crystal_EventScript_CheckCoinsAndCoinCase::
	specialvar VAR_RESULT, Crystal_CheckCoinsAndCoinCase
	compare VAR_RESULT, 1
	goto_if_eq Crystal_EventScript_NoCoins
	compare VAR_RESULT, 2
	goto_if_eq Crystal_EventScript_NoCoinCase
	setvar VAR_RESULT, TRUE
	return

Crystal_EventScript_NoCoins::
	message Crystal_Text_NoCoins
	goto Crystal_EventScript_CantPlay

Crystal_EventScript_NoCoinCase::
	message Crystal_Text_NoCoinCase
Crystal_EventScript_CantPlay::
	waitmessage
	waitbuttonpress
	setvar VAR_RESULT, FALSE
	return

@ special CheckForLuckyNumberWinners: VAR_RESULT is the prize (1 Master Ball,
@ 2 Exp. Share, 3 PP Up) or 0, after saying where the matching Pokémon is.
Crystal_EventScript_CheckForLuckyNumberWinners::
	special PickLotteryCornerTicket
	compare VAR_0x8004, 0
	goto_if_eq Crystal_EventScript_LuckyNumberDone
	compare VAR_0x8006, 0
	goto_if_ne Crystal_EventScript_LuckyNumberInPC
	message Crystal_Text_LuckyNumberMatchParty
	goto Crystal_EventScript_LuckyNumberMatch

Crystal_EventScript_LuckyNumberInPC::
	message Crystal_Text_LuckyNumberMatchPC
Crystal_EventScript_LuckyNumberMatch::
	waitmessage
	waitbuttonpress
Crystal_EventScript_LuckyNumberDone::
	copyvar VAR_RESULT, VAR_0x8004
	return

@ itemnotify: "<PLAYER> put away the <item> in the <pocket>." for the item in
@ VAR_0x8000 (given just before with giveitem), without a fanfare, as in Crystal.
Crystal_EventScript_ItemNotify::
	bufferitemname 1, VAR_0x8000
	setvar VAR_0x8007, FALSE
	checkitemtype VAR_0x8000
	call EventScript_BufferPocketNameAndTryFanfare
	message gText_PutItemInPocket
	waitmessage
	waitbuttonpress
	return

@ special MoveTutor: VAR_RESULT is Crystal's MOVETUTOR_FLAMETHROWER (1),
@ MOVETUTOR_THUNDERBOLT (2) or MOVETUTOR_ICE_BEAM (3); returns FALSE once the
@ move is taught, TRUE if the player backed out.
Crystal_EventScript_MoveTutor::
	setvar VAR_0x8005, TUTOR_MOVE_FLAMETHROWER
	compare VAR_RESULT, 2
	goto_if_ne Crystal_EventScript_MoveTutor_NotThunderbolt
	setvar VAR_0x8005, TUTOR_MOVE_THUNDERBOLT
Crystal_EventScript_MoveTutor_NotThunderbolt::
	compare VAR_RESULT, 3
	goto_if_ne Crystal_EventScript_MoveTutor_Choose
	setvar VAR_0x8005, TUTOR_MOVE_ICE_BEAM
Crystal_EventScript_MoveTutor_Choose::
	closemessage
	special ChooseMonForMoveTutor
	waitstate
	lock
	faceplayer
	compare VAR_RESULT, FALSE
	goto_if_eq Crystal_EventScript_MoveTutor_NotTaught
	setvar VAR_RESULT, FALSE
	return

Crystal_EventScript_MoveTutor_NotTaught::
	setvar VAR_RESULT, TRUE
	return
