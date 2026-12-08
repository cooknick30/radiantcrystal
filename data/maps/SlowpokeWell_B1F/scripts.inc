SlowpokeWell_B1F_MapScripts::
	.byte 0


SlowpokeWellB1FKurtScript::
	msgbox SlowpokeWellB1F_Text_SlowpokeWellB1FKurtText, MSGBOX_NPC
	return


SlowpokeWellB1FSuperPotion::
	finditem ITEM_SUPER_POTION
	return


SlowpokeWellB1F_TrainerGruntM29::
	trainerbattle_single TRAINER_ROCKET_SLOWPOKE_WELL_1, SlowpokeWellB1F_GruntM29SeenText, SlowpokeWellB1F_GruntM29BeatenText
	goto SlowpokeWellB1F_TrainerGruntM29_Script



SlowpokeWellB1F_TrainerGruntM29_Script::
	message SlowpokeWellB1F_GruntM29AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


SlowpokeWellB1F_TrainerGruntM1::
	@ Crystal runs his script straight after the battle (no endifjustbattled):
	@ the Rockets leave and Kurt comes down there and then
	trainerbattle_single TRAINER_ROCKET_SLOWPOKE_WELL_BOSS, SlowpokeWellB1F_GruntM1SeenText, SlowpokeWellB1F_GruntM1BeatenText, SlowpokeWellB1F_TrainerGruntM1_Script
	goto SlowpokeWellB1F_TrainerGruntM1_Script



SlowpokeWellB1F_TrainerGruntM1_Script::
	message SlowpokeWellB1F_TrainerGruntM1WhenTalkText
	waitmessage
	waitbuttonpress
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject 1
	removeobject 2
	removeobject 3
	removeobject 4
	delay 30
	fadescreen FADE_FROM_BLACK
	removeobject 7
	setobjectxyperm 7, 11, 6
	clearflag FLAG_SLOWPOKE_WELL_KURT
	addobject 7
	applymovement 7, SlowpokeWellB1F_KurtSlowpokeWellVictoryMovementData
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	message SlowpokeWellB1F_KurtLeaveSlowpokeWellText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_CLEARED_SLOWPOKE_WELL
	setvar VAR_OBJ_GFX_ID_B, OBJ_EVENT_GFX_RIVAL
	setvar VAR_SCENE_AZALEA_TOWN, SCENE_AZALEATOWN_RIVAL_BATTLE
	clearflag FLAG_ILEX_FOREST_APPRENTICE
	clearflag FLAG_ILEX_FOREST_FARFETCHD
	setflag FLAG_CHARCOAL_KILN_FARFETCH_D
	setflag FLAG_CHARCOAL_KILN_APPRENTICE
	setflag FLAG_SLOWPOKE_WELL_SLOWPOKES
	setflag FLAG_SLOWPOKE_WELL_KURT
	clearflag FLAG_AZALEA_TOWN_SLOWPOKES
	clearflag FLAG_KURTS_HOUSE_SLOWPOKE
	clearflag FLAG_KURTS_HOUSE_KURT_1
	fadescreen FADE_TO_WHITE
	special HealPlayerParty
	delay 30
	warp MAP_AZALEA_TOWN_KURTS_HOUSE, 255, 3, 3
	waitstate
	releaseall
	end


SlowpokeWellB1F_KurtSlowpokeWellVictoryMovementData:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	delay_8
	delay_8
	delay_8
	walk_left
	walk_up
	walk_up
	delay_8
	delay_8
	delay_8
	face_left
	step_end


SlowpokeWellB1F_TrainerGruntM2::
	trainerbattle_single TRAINER_ROCKET_SLOWPOKE_WELL_3, SlowpokeWellB1F_GruntM2SeenText, SlowpokeWellB1F_GruntM2BeatenText
	goto SlowpokeWellB1F_TrainerGruntM2_Script



SlowpokeWellB1F_TrainerGruntM2_Script::
	message SlowpokeWellB1F_GruntM2AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


SlowpokeWellB1F_TrainerGruntF1::
	trainerbattle_single TRAINER_ROCKET_SLOWPOKE_WELL_2, SlowpokeWellB1F_GruntF1SeenText, SlowpokeWellB1F_GruntF1BeatenText
	goto SlowpokeWellB1F_TrainerGruntF1_Script



SlowpokeWellB1F_TrainerGruntF1_Script::
	message SlowpokeWellB1F_GruntF1AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


SlowpokeWellB1FSlowpokeWithMailScript::
	lock
	faceplayer
	playmoncry SPECIES_SLOWPOKE, 0
	message SlowpokeWellB1FSlowpokeWithMailText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_ne SlowpokeWellB1FSlowpokeWithMailScript_ReadMail
	closemessage
	releaseall
	end


SlowpokeWellB1FSlowpokeWithMailScript_ReadMail::
	message SlowpokeWellB1FSlowpokeMailText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


SlowpokeWellB1FTaillessSlowpokeScript::
	lock
	faceplayer
	message SlowpokeWellB1FTaillessSlowpokeText
	waitmessage
	playmoncry SPECIES_SLOWPOKE, 0
	waitbuttonpress
	closemessage
	releaseall
	end


SlowpokeWellB1FBoulder::
	lock
	goto Crystal_Std_StrengthBoulderScript
