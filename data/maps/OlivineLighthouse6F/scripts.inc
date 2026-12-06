OlivineLighthouse6F_MapScripts::
	.byte 0


OlivineLighthouse6FSuperPotion::
	finditem ITEM_SUPER_POTION
	return


OlivineLighthouse6F_OlivineLighthouseJasmine::
	lock
	faceplayer
	checkitem ITEM_SECRETPOTION, 1
	compare VAR_RESULT, FALSE
	goto_if_ne OlivineLighthouse6F_OlivineLighthouseJasmine_BroughtSecretpotion
	goto_if_set FLAG_JASMINE_EXPLAINED_AMPHYS_SICKNESS, OlivineLighthouse6F_OlivineLighthouseJasmine_ExplainedSickness
	message OlivineLighthouse6F_JasmineCianwoodPharmacyText
	waitmessage
	waitbuttonpress
	setflag FLAG_JASMINE_EXPLAINED_AMPHYS_SICKNESS
	goto OlivineLighthouse6F_OlivineLighthouseJasmine_ExplainedSickness

OlivineLighthouse6F_OlivineLighthouseJasmine_BroughtSecretpotion::
	message OlivineLighthouse6F_JasmineCureAmphyText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq OlivineLighthouse6F_OlivineLighthouseJasmine_Refused
	message OlivineLighthouse6F_PlayerHandedSecretpotionText
	waitmessage
	waitbuttonpress
	removeitem ITEM_SECRETPOTION, 1
	message OlivineLighthouse6F_JasmineDontBeOffendedText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 1, DIR_EAST
	delay 30
	turnobject 2, DIR_WEST
	playbgm MUS_HEAL, FALSE
	message OlivineLighthouse6F_JasmineAmphyHowAreYouFeelingText
	waitmessage
	delay 120
	waitbuttonpress
	closemessage
	fadedefaultbgm
	playmoncry SPECIES_AMPHAROS, 0
	fadescreen FADE_TO_WHITE
	delay 20
	fadescreen FADE_FROM_WHITE
	message OlivineLighthouse6F_AmphyPaluPaluluText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 2, DIR_EAST
	delay 20
	turnobject 2, DIR_WEST
	delay 20
	turnobject 2, DIR_EAST
	delay 20
	turnobject 2, DIR_WEST
	delay 20
	faceplayer
	message OlivineLighthouse6F_JasmineThankYouText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_JASMINE_RETURNED_TO_GYM
	clearflag FLAG_OLIVINE_GYM_JASMINE
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 0
	goto_if_eq OlivineLighthouse6F_OlivineLighthouseJasmine_FacingDown
	compare VAR_RESULT, 3
	goto_if_eq OlivineLighthouse6F_OlivineLighthouseJasmine_FacingRight
	applymovement 1, OlivineLighthouse6F_OlivineLighthouseJasmineLeavesUpMovement
	waitmovement 0
	removeobject 1
	releaseall
	end

OlivineLighthouse6F_OlivineLighthouseJasmine_ExplainedSickness::
	message OlivineLighthouse6F_JasmineGetSomeMedicineText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



OlivineLighthouse6F_OlivineLighthouseJasmine_Refused::
	message OlivineLighthouse6F_JasmineISeeText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 1, DIR_EAST
	delay 30
	turnobject 2, DIR_WEST
	message OlivineLighthouse6F_JasmineAmphyHangOnText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end






OlivineLighthouse6F_OlivineLighthouseJasmine_FacingDown::
	applymovement 1, OlivineLighthouse6F_OlivineLighthouseJasmineLeavesDownMovement
	waitmovement 0
	removeobject 1
	releaseall
	end

OlivineLighthouse6F_OlivineLighthouseJasmine_FacingRight::
	applymovement 1, OlivineLighthouse6F_OlivineLighthouseJasmineLeavesRightMovement
	waitmovement 0
	removeobject 1
	releaseall
	end

OlivineLighthouse6F_OlivineLighthouseJasmineLeavesUpMovement:
	walk_slow_up
	walk_slow_up
	walk_slow_right
	walk_slow_up
	walk_slow_up
	delay_8
	delay_8
	step_end




OlivineLighthouse6F_OlivineLighthouseJasmineLeavesDownMovement:
	walk_slow_down
	walk_slow_right
	walk_slow_right
	walk_slow_right
	walk_slow_up
	walk_slow_right
	walk_slow_right
	walk_slow_right
	step_end

OlivineLighthouse6F_OlivineLighthouseJasmineLeavesRightMovement:
	walk_slow_up
	walk_slow_up
	walk_slow_right
	walk_slow_up
	walk_slow_up
	walk_slow_up
	delay_8
	step_end

OlivineLighthouse6F_OlivineLighthouseAmphy::
	lock
	faceplayer
	goto_if_set FLAG_JASMINE_RETURNED_TO_GYM, OlivineLighthouse6F_OlivineLighthouseAmphy_HealthyNow
	message OlivineLighthouse6F_AmphyPalPalooText
	waitmessage
	setvar VAR_RESULT, 181
	waitmoncry
	waitbuttonpress
	message OlivineLighthouse6F_AmphyBreathingLaboredText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OlivineLighthouse6F_OlivineLighthouseAmphy_HealthyNow::
	message OlivineLighthouse6F_AmphyPaluPaluluText
	waitmessage
	playmoncry SPECIES_AMPHAROS, 0
	waitbuttonpress
	closemessage
	fadescreen FADE_TO_WHITE
	fadescreen FADE_FROM_WHITE
	fadescreen FADE_TO_WHITE
	fadescreen FADE_FROM_WHITE
	releaseall
	end
