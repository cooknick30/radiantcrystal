IcePathB1F_MapScripts::
	map_script MAP_SCRIPT_CRYSTAL_STONETABLE, IcePathB1F_StoneTable
	.byte 0


IcePathB1FIron::
	finditem ITEM_IRON
	return


IcePathB1FSetUpStoneTableCallback_Boulder1::
	lockall
	removeobject 1
	clearflag FLAG_BOULDER_IN_ICE_PATH_1A
	goto IcePathB1FSetUpStoneTableCallback_FinishBoulder

IcePathB1FSetUpStoneTableCallback_FinishBoulder::
	delay 60
	call IcePathB1FSetUpStoneTableCallback_BoulderFallsThrough_Call
	message IcePathB1F_IcePathBoulderFellThroughText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

IcePathB1FSetUpStoneTableCallback_BoulderFallsThrough_Call::
	playse SE_M_STRENGTH
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 20
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	return


IcePathB1FSetUpStoneTableCallback_Boulder2::
	lockall
	removeobject 2
	clearflag FLAG_BOULDER_IN_ICE_PATH_2A
	goto IcePathB1FSetUpStoneTableCallback_FinishBoulder

IcePathB1FSetUpStoneTableCallback_Boulder3::
	lockall
	removeobject 3
	clearflag FLAG_BOULDER_IN_ICE_PATH_3A
	goto IcePathB1FSetUpStoneTableCallback_FinishBoulder

IcePathB1FSetUpStoneTableCallback_Boulder4::
	lockall
	removeobject 4
	clearflag FLAG_BOULDER_IN_ICE_PATH_4A
	goto IcePathB1FSetUpStoneTableCallback_FinishBoulder

IcePathB1F_StoneTable:
	.byte 2, 1, 0, 0
	.4byte IcePathB1FSetUpStoneTableCallback_Boulder1
	.byte 3, 2, 0, 0
	.4byte IcePathB1FSetUpStoneTableCallback_Boulder2
	.byte 4, 3, 0, 0
	.4byte IcePathB1FSetUpStoneTableCallback_Boulder3
	.byte 5, 4, 0, 0
	.4byte IcePathB1FSetUpStoneTableCallback_Boulder4
	.byte 0xFF

IcePathB1FBoulder::
	lock
	goto Crystal_Std_StrengthBoulderScript
