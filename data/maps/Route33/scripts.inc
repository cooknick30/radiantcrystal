Route33_MapScripts::
	.byte 0


Route33LassScript::
	msgbox Route33_Text_Route33LassText, MSGBOX_NPC
	return


Route33FruitTree::
	setvar VAR_0x8004, 6
	goto Crystal_EventScript_FruitTree
	return


Route33Sign::
	msgbox Route33_Text_Route33SignText, MSGBOX_SIGN
	return


Route33_TrainerHikerAnthony::
	trainerbattle_single TRAINER_ANTHONY_1, Route33_HikerAnthony2SeenText, Route33_HikerAnthony2BeatenText
	goto Route33_TrainerHikerAnthony_Script



Route33_TrainerHikerAnthony_Script::
	setvar VAR_0x8008, 4
	call CrystalPhoneNpcScript
	releaseall
	end
