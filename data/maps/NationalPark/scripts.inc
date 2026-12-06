NationalPark_MapScripts::
	.byte 0


NationalParkLassScript::
	msgbox NationalPark_Text_NationalParkLassText, MSGBOX_NPC
	return


NationalParkPokefanFScript::
	msgbox NationalPark_Text_NationalParkPokefanFText, MSGBOX_NPC
	return


NationalParkYoungster1Script::
	msgbox NationalPark_Text_NationalParkYoungster1Text, MSGBOX_NPC
	return


NationalParkYoungster2Script::
	msgbox NationalPark_Text_NationalParkYoungster2Text, MSGBOX_NPC
	return


NationalParkTeacher2Script::
	msgbox NationalPark_Text_NationalParkTeacher2Text, MSGBOX_NPC
	return


NationalParkParlyzHeal::
	finditem ITEM_PARALYZE_HEAL
	return


NationalParkTMDig::
	finditem ITEM_TM28_DIG
	return


NationalParkRelaxationSquareSign::
	msgbox NationalPark_Text_NationalParkRelaxationSquareText, MSGBOX_SIGN
	return


NationalParkBattleNoticeSign::
	msgbox NationalPark_Text_NationalParkBattleNoticeText, MSGBOX_SIGN
	return


NationalParkTrainerTipsSign::
	msgbox NationalPark_Text_NationalParkTrainerTipsText, MSGBOX_SIGN
	return


NationalParkTeacher1Script::
	lock
	faceplayer
	goto_if_set FLAG_GOT_QUICK_CLAW, NationalParkTeacher1Script_GotQuickClaw
	message NationalParkTeacher1Text
	waitmessage
	waitbuttonpress
	giveitem ITEM_QUICK_CLAW, 1
	compare VAR_RESULT, FALSE
	goto_if_eq NationalParkTeacher1Script_NoRoom
	setflag FLAG_GOT_QUICK_CLAW
	goto NationalParkTeacher1Script_GotQuickClaw

NationalParkTeacher1Script_GotQuickClaw::
	message NationalParkTeacher1Text_GotQuickClaw
	waitmessage
	waitbuttonpress
	goto NationalParkTeacher1Script_NoRoom


NationalParkTeacher1Script_NoRoom::
	closemessage
	releaseall
	end


NationalParkPersian::
	lock
	faceplayer
	message NationalParkPersianText
	waitmessage
	playmoncry SPECIES_PERSIAN, 0
	waitbuttonpress
	closemessage
	releaseall
	end


NationalPark_TrainerSchoolboyJack1::
	trainerbattle_single TRAINER_JACK, NationalPark_SchoolboyJack1SeenText, NationalPark_SchoolboyJack1BeatenText
	goto NationalPark_TrainerSchoolboyJack1_Script



NationalPark_TrainerSchoolboyJack1_Script::
	setvar VAR_0x8008, 0
	call CrystalPhoneRematchNpcScript
	releaseall
	end

NationalPark_TrainerPokefanfBeverly1::
	trainerbattle_single TRAINER_BEVERLY, NationalPark_PokefanfBeverly1SeenText, NationalPark_PokefanfBeverly1BeatenText
	goto NationalPark_TrainerPokefanfBeverly1_Script



NationalPark_TrainerPokefanfBeverly1_Script::
	setvar VAR_0x8008, CRYSTAL_PHONE_GIFT_BEVERLY
	call CrystalPhoneGiftNpcScript
	releaseall
	end

NationalPark_TrainerPokefanmWilliam::
	trainerbattle_single TRAINER_WILLIAM, NationalPark_PokefanmWilliamSeenText, NationalPark_PokefanmWilliamBeatenText
	goto NationalPark_TrainerPokefanmWilliam_Script



NationalPark_TrainerPokefanmWilliam_Script::
	message NationalPark_PokefanmWilliamAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


NationalPark_TrainerLassKrise::
	trainerbattle_single TRAINER_KRISE, NationalPark_LassKriseSeenText, NationalPark_LassKriseBeatenText
	goto NationalPark_TrainerLassKrise_Script



NationalPark_TrainerLassKrise_Script::
	message NationalPark_LassKriseAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


NationalParkGameboyKidScript::
	lock
	faceplayer
	message NationalParkGameboyKidText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 13, DIR_SOUTH
	releaseall
	end
