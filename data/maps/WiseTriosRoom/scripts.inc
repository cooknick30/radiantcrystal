WiseTriosRoom_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, WiseTriosRoomWiseTrioCallback_Callback
	.byte 0


WiseTriosRoomSage1Script::
	msgbox WiseTriosRoom_Text_WiseTriosRoomSage1Text, MSGBOX_NPC
	return


WiseTriosRoomSage2Script::
	msgbox WiseTriosRoom_Text_WiseTriosRoomSage2Text, MSGBOX_NPC
	return


WiseTriosRoomSage3Script::
	msgbox WiseTriosRoom_Text_WiseTriosRoomSage3Text, MSGBOX_NPC
	return


WiseTriosRoomWiseTrioCallback_Callback::
	goto_if_set FLAG_FOUGHT_SUICUNE, WiseTriosRoomWiseTrioCallback_NoWiseTrio_Callback
	goto_if_set FLAG_KOJI_ALLOWS_YOU_PASSAGE_TO_TIN_TOWER, WiseTriosRoomWiseTrioCallback_WiseTrio2_Callback
	checkitem ITEM_CLEAR_BELL, 1
	compare VAR_RESULT, FALSE
	goto_if_ne WiseTriosRoomWiseTrioCallback_WiseTrio2_Callback
	clearflag FLAG_WISE_TRIOS_ROOM_WISE_TRIO_1
	setflag FLAG_WISE_TRIOS_ROOM_WISE_TRIO_2
	end

WiseTriosRoomWiseTrioCallback_NoWiseTrio_Callback::
	setflag FLAG_WISE_TRIOS_ROOM_WISE_TRIO_1
	setflag FLAG_WISE_TRIOS_ROOM_WISE_TRIO_2
	end

WiseTriosRoomWiseTrioCallback_WiseTrio2_Callback::
	setflag FLAG_WISE_TRIOS_ROOM_WISE_TRIO_1
	clearflag FLAG_WISE_TRIOS_ROOM_WISE_TRIO_2
	end

WiseTriosRoom_TrainerSageGaku::
	@ Crystal: his after-battle line follows the battle at once (no endifjustbattled)
	trainerbattle_single TRAINER_SAGE_GAKU, WiseTriosRoom_SageGakuSeenText, WiseTriosRoom_SageGakuBeatenText, WiseTriosRoom_TrainerSageGaku_Script
	goto WiseTriosRoom_TrainerSageGaku_Script



WiseTriosRoom_TrainerSageGaku_Script::
	message WiseTriosRoom_SageGakuAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


WiseTriosRoom_TrainerSageMasa::
	@ Crystal: his after-battle line follows the battle at once (no endifjustbattled)
	trainerbattle_single TRAINER_SAGE_MASA, WiseTriosRoom_SageMasaSeenText, WiseTriosRoom_SageMasaBeatenText, WiseTriosRoom_TrainerSageMasa_Script
	goto WiseTriosRoom_TrainerSageMasa_Script



WiseTriosRoom_TrainerSageMasa_Script::
	message WiseTriosRoom_SageMasaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


WiseTriosRoom_TrainerSageKoji::
	@ Crystal runs Koji's script straight after the battle (no endifjustbattled):
	@ he steps aside there and then, not when he is spoken to again
	trainerbattle_single TRAINER_SAGE_KOJI, WiseTriosRoom_SageKojiSeenText, WiseTriosRoom_SageKojiBeatenText, WiseTriosRoom_TrainerSageKoji_Script
	goto WiseTriosRoom_TrainerSageKoji_Script



WiseTriosRoom_TrainerSageKoji_Script::
	goto_if_set FLAG_KOJI_ALLOWS_YOU_PASSAGE_TO_TIN_TOWER, WiseTriosRoom_TrainerSageKoji_KojiAllowsPassage
	delay 20
	applymovement 6, Crystal_Movement_EmoteShock
	waitmovement 0
	message WiseTriosRoom_SageKojiAfterBattleQuestionText
	waitmessage
	waitbuttonpress
	message WiseTriosRoom_SageKojiAfterBattleSpeechText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 6, WiseTriosRoomSageAllowsPassageMovement
	waitmovement 0
	turnobject 6, DIR_NORTH
	setflag FLAG_KOJI_ALLOWS_YOU_PASSAGE_TO_TIN_TOWER
	setvar VAR_SCENE_WISE_TRIOS_ROOM, SCENE_WISETRIOSROOM_NOOP
	releaseall
	end

WiseTriosRoom_TrainerSageKoji_KojiAllowsPassage::
	message WiseTriosRoom_SageKojiAfterBattleFinalText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



WiseTriosRoomSageAllowsPassageMovement:
	walk_right
	walk_down
	step_end


WiseTriosRoom_CannotEnterTinTowerScript::
	lockall
	turnobject 3, DIR_NORTH
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	applymovement 3, Crystal_Movement_EmoteShock
	waitmovement 0
	setvar VAR_0x8004, OBJ_EVENT_ID_PLAYER
	setvar VAR_0x8005, 3
	special Crystal_StartFollow
	applymovement OBJ_EVENT_ID_PLAYER, WiseTriosRoomSageBlocksPlayerMovement
	waitmovement 0
	special Crystal_StopFollow
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	message WiseTriosRoomSage3BlocksExitText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 3, WiseTriosRoomSageReturnsMovement
	waitmovement 0
	turnobject 3, DIR_WEST
	releaseall
	end

WiseTriosRoomSageBlocksPlayerMovement:
	walk_left
	walk_left
	step_end


WiseTriosRoomSageReturnsMovement:
	walk_right
	walk_down
	step_end
