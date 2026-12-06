BlackthornGym2F_MapScripts::
	map_script MAP_SCRIPT_CRYSTAL_STONETABLE, BlackthornGym2F_StoneTable
	.byte 0


BlackthornGym2FSetUpStoneTableCallback_Boulder1::
	lockall
	removeobject 3
	goto BlackthornGym2FSetUpStoneTableCallback_Fall

BlackthornGym2FSetUpStoneTableCallback_Fall::
	delay 60
	call BlackthornGym2FSetUpStoneTableCallback_FX_Call
	message BlackthornGym2FBoulderFellText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BlackthornGym2FSetUpStoneTableCallback_FX_Call::
	playse SE_M_STRENGTH
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 20
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	return


BlackthornGym2FSetUpStoneTableCallback_Boulder2::
	lockall
	removeobject 4
	goto BlackthornGym2FSetUpStoneTableCallback_Fall

BlackthornGym2FSetUpStoneTableCallback_Boulder3::
	lockall
	removeobject 5
	goto BlackthornGym2FSetUpStoneTableCallback_Fall

BlackthornGym2F_StoneTable:
	.byte 4, 3, 0, 0
	.4byte BlackthornGym2FSetUpStoneTableCallback_Boulder1
	.byte 2, 4, 0, 0
	.4byte BlackthornGym2FSetUpStoneTableCallback_Boulder2
	.byte 3, 5, 0, 0
	.4byte BlackthornGym2FSetUpStoneTableCallback_Boulder3
	.byte 0xFF

BlackthornGym2F_TrainerCooltrainermCody::
	trainerbattle_single TRAINER_COOLTRAINER_M_CODY, BlackthornGym2F_CooltrainermCodySeenText, BlackthornGym2F_CooltrainermCodyBeatenText
	goto BlackthornGym2F_TrainerCooltrainermCody_Script



BlackthornGym2F_TrainerCooltrainermCody_Script::
	message BlackthornGym2F_CooltrainermCodyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


BlackthornGym2F_TrainerCooltrainerfFran::
	trainerbattle_single TRAINER_COOLTRAINER_F_FRAN, BlackthornGym2F_CooltrainerfFranSeenText, BlackthornGym2F_CooltrainerfFranBeatenText
	goto BlackthornGym2F_TrainerCooltrainerfFran_Script



BlackthornGym2F_TrainerCooltrainerfFran_Script::
	message BlackthornGym2F_CooltrainerfFranAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


BlackthornGym2F_BlackthornGymBoulder::
	lock
	goto Crystal_Std_StrengthBoulderScript
