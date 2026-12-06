Route42_MapScripts::
	.byte 0


Route42FruitTree1::
	setvar VAR_0x8004, 21
	goto Crystal_EventScript_FruitTree
	return


Route42FruitTree2::
	setvar VAR_0x8004, 22
	goto Crystal_EventScript_FruitTree
	return


Route42FruitTree3::
	setvar VAR_0x8004, 23
	goto Crystal_EventScript_FruitTree
	return


Route42UltraBall::
	finditem ITEM_ULTRA_BALL
	return


Route42SuperPotion::
	finditem ITEM_SUPER_POTION
	return


Route42Sign1::
	msgbox Route42_Text_Route42Sign1Text, MSGBOX_SIGN
	return


MtMortarSign1::
	msgbox Route42_Text_MtMortarSign1Text, MSGBOX_SIGN
	return


MtMortarSign2::
	msgbox Route42_Text_MtMortarSign2Text, MSGBOX_SIGN
	return


Route42Sign2::
	msgbox Route42_Text_Route42Sign2Text, MSGBOX_SIGN
	return


Route42_TrainerFisherTully::
	trainerbattle_single TRAINER_FISHER_TULLY_1, Route42_FisherTullySeenText, Route42_FisherTullyBeatenText
	goto Route42_TrainerFisherTully_Script



Route42_TrainerFisherTully_Script::
	setvar VAR_0x8008, 10
	call CrystalPhoneRematchNpcScript
	releaseall
	end

Route42_TrainerHikerBenjamin::
	trainerbattle_single TRAINER_HIKER_BENJAMIN, Route42_HikerBenjaminSeenText, Route42_HikerBenjaminBeatenText
	goto Route42_TrainerHikerBenjamin_Script



Route42_TrainerHikerBenjamin_Script::
	message Route42_HikerBenjaminAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route42_TrainerPokemaniacShane::
	trainerbattle_single TRAINER_POKEMANIAC_SHANE, Route42_PokemaniacShaneSeenText, Route42_PokemaniacShaneBeatenText
	goto Route42_TrainerPokemaniacShane_Script



Route42_TrainerPokemaniacShane_Script::
	message Route42_PokemaniacShaneAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route42_ObjectEvent::
	lock
	faceplayer
	message Route42_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route42SuicuneScript::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	delay 30
	playse SE_WARP_OUT
	applymovement 9, Route42SuicuneMovement
	waitmovement 0
	removeobject 9
	delay 20
	setvar VAR_SCENE_ROUTE_42, SCENE_ROUTE42_NOOP
	clearflag FLAG_SAW_SUICUNE_ON_ROUTE_36
	setvar VAR_SCENE_ROUTE_36, SCENE_ROUTE36_SUICUNE
	releaseall
	end

Route42SuicuneMovement:
	@ set_sliding: no walking animation in Crystal; Emerald walks normally
	jump_2_up
	jump_2_up
	jump_2_up
	jump_2_right
	jump_2_right
	jump_2_right
	@ remove_sliding: no walking animation in Crystal; Emerald walks normally
	step_end
