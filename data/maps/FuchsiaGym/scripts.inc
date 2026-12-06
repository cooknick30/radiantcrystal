FuchsiaGym_MapScripts::
	.byte 0


FuchsiaGymJanineScript::
	lock
	goto_if_set FLAG_ENGINE_SOULBADGE, FuchsiaGymJanineScript_FightDone
	applymovement 1, FuchsiaGym_Movement_NinjaSpin
	waitmovement 0
	faceplayer
	message FuchsiaGym_JanineText_DisappointYou
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_JANINE, FuchsiaGym_JanineText_ToughOne
	setflag FLAG_BEAT_JANINE
	setflag FLAG_BEAT_LASS_ALICE
	setflag FLAG_BEAT_LASS_LINDA
	setflag FLAG_BEAT_PICNICKER_CINDY
	setflag FLAG_BEAT_CAMPER_BARRY
	@ variablesprite SPRITE_FUCHSIA_GYM_1, SPRITE_LASS: this variable sprite keeps its first look for now
	@ variablesprite SPRITE_FUCHSIA_GYM_2, SPRITE_LASS: this variable sprite keeps its first look for now
	@ variablesprite SPRITE_FUCHSIA_GYM_3, SPRITE_LASS: this variable sprite keeps its first look for now
	@ variablesprite SPRITE_FUCHSIA_GYM_4, SPRITE_YOUNGSTER: this variable sprite keeps its first look for now
	message FuchsiaGym_Text_ReceivedSoulBadge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	setflag FLAG_ENGINE_SOULBADGE
	goto FuchsiaGymJanineScript_AfterBattle

FuchsiaGymJanineScript_FightDone::
	faceplayer
	goto FuchsiaGymJanineScript_AfterBattle

FuchsiaGym_Movement_NinjaSpin:
	face_down
	face_left
	face_up
	face_right
	face_down
	face_left
	face_up
	face_right
	face_down
	face_left
	face_up
	face_right
	face_down
	step_end




FuchsiaGymJanineScript_AfterBattle::
	goto_if_set FLAG_GOT_TM06_TOXIC, FuchsiaGymJanineScript_AfterTM
	message FuchsiaGym_JanineText_ToxicSpeech
	waitmessage
	waitbuttonpress
	giveitem ITEM_TM06_TOXIC, 1
	compare VAR_RESULT, FALSE
	goto_if_eq FuchsiaGymJanineScript_AfterTM
	setflag FLAG_GOT_TM06_TOXIC
	goto FuchsiaGymJanineScript_AfterTM

FuchsiaGymJanineScript_AfterTM::
	message FuchsiaGym_JanineText_ApplyMyself
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



FuchsiaGym_LassAliceScript::
	lock
	goto_if_set FLAG_BEAT_LASS_ALICE, FuchsiaGym_LassAliceScript_AliceUnmasked
	applymovement 2, FuchsiaGym_Movement_NinjaSpin
	waitmovement 0
	faceplayer
	@ variablesprite SPRITE_FUCHSIA_GYM_1, SPRITE_LASS: this variable sprite keeps its first look for now
	goto FuchsiaGym_LassAliceScript_AliceUnmasked

FuchsiaGym_LassAliceScript_AliceUnmasked::
	faceplayer
	goto_if_set FLAG_BEAT_LASS_ALICE, FuchsiaGym_LassAliceScript_AliceAfterScript
	message FuchsiaGym_LassAliceBeforeText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_LASS_ALICE, FuchsiaGym_LassAliceBeatenText
	goto_if_set FLAG_BEAT_LASS_ALICE, FuchsiaGym_LassAliceScript_AliceBecomesJanine
	setflag FLAG_BEAT_LASS_ALICE
	releaseall
	end

FuchsiaGym_LassAliceScript_AliceAfterScript::
	message FuchsiaGym_LassAliceAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



FuchsiaGym_LassAliceScript_AliceBecomesJanine::
	@ variablesprite SPRITE_FUCHSIA_GYM_1, SPRITE_JANINE: this variable sprite keeps its first look for now
	releaseall
	end


FuchsiaGym_LassLindaScript::
	lock
	goto_if_set FLAG_BEAT_LASS_LINDA, FuchsiaGym_LassLindaScript_LindaUnmasked
	applymovement 3, FuchsiaGym_Movement_NinjaSpin
	waitmovement 0
	faceplayer
	@ variablesprite SPRITE_FUCHSIA_GYM_2, SPRITE_LASS: this variable sprite keeps its first look for now
	goto FuchsiaGym_LassLindaScript_LindaUnmasked

FuchsiaGym_LassLindaScript_LindaUnmasked::
	faceplayer
	goto_if_set FLAG_BEAT_LASS_LINDA, FuchsiaGym_LassLindaScript_LindaAfterScript
	message FuchsiaGym_LassLindaBeforeText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_LASS_LINDA, FuchsiaGym_LassLindaBeatenText
	goto_if_set FLAG_BEAT_LASS_LINDA, FuchsiaGym_LassLindaScript_LindaBecomesJanine
	setflag FLAG_BEAT_LASS_LINDA
	releaseall
	end

FuchsiaGym_LassLindaScript_LindaAfterScript::
	message FuchsiaGym_LassLindaAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



FuchsiaGym_LassLindaScript_LindaBecomesJanine::
	@ variablesprite SPRITE_FUCHSIA_GYM_2, SPRITE_JANINE: this variable sprite keeps its first look for now
	releaseall
	end


FuchsiaGym_PicnickerCindyScript::
	lock
	goto_if_set FLAG_BEAT_PICNICKER_CINDY, FuchsiaGym_PicnickerCindyScript_CindyUnmasked
	applymovement 4, FuchsiaGym_Movement_NinjaSpin
	waitmovement 0
	faceplayer
	@ variablesprite SPRITE_FUCHSIA_GYM_3, SPRITE_LASS: this variable sprite keeps its first look for now
	goto FuchsiaGym_PicnickerCindyScript_CindyUnmasked

FuchsiaGym_PicnickerCindyScript_CindyUnmasked::
	faceplayer
	goto_if_set FLAG_BEAT_PICNICKER_CINDY, FuchsiaGym_PicnickerCindyScript_CindyAfterScript
	message FuchsiaGym_PicnickerCindyBeforeText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_PICNICKER_CINDY, FuchsiaGym_PicnickerCindyBeatenText
	goto_if_set FLAG_BEAT_PICNICKER_CINDY, FuchsiaGym_PicnickerCindyScript_CindyBecomesJanine
	setflag FLAG_BEAT_PICNICKER_CINDY
	releaseall
	end

FuchsiaGym_PicnickerCindyScript_CindyAfterScript::
	message FuchsiaGym_PicnickerCindyAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



FuchsiaGym_PicnickerCindyScript_CindyBecomesJanine::
	@ variablesprite SPRITE_FUCHSIA_GYM_3, SPRITE_JANINE: this variable sprite keeps its first look for now
	releaseall
	end


FuchsiaGym_CamperBarryScript::
	lock
	goto_if_set FLAG_BEAT_CAMPER_BARRY, FuchsiaGym_CamperBarryScript_BarryUnmasked
	applymovement 5, FuchsiaGym_Movement_NinjaSpin
	waitmovement 0
	faceplayer
	@ variablesprite SPRITE_FUCHSIA_GYM_4, SPRITE_YOUNGSTER: this variable sprite keeps its first look for now
	goto FuchsiaGym_CamperBarryScript_BarryUnmasked

FuchsiaGym_CamperBarryScript_BarryUnmasked::
	faceplayer
	goto_if_set FLAG_BEAT_CAMPER_BARRY, FuchsiaGym_CamperBarryScript_BarryAfterScript
	message FuchsiaGym_CamperBarryBeforeText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_CAMPER_BARRY, FuchsiaGym_CamperBarryBeatenText
	goto_if_set FLAG_BEAT_CAMPER_BARRY, FuchsiaGym_CamperBarryScript_BarryBecomesJanine
	setflag FLAG_BEAT_CAMPER_BARRY
	releaseall
	end

FuchsiaGym_CamperBarryScript_BarryAfterScript::
	message FuchsiaGym_CamperBarryAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



FuchsiaGym_CamperBarryScript_BarryBecomesJanine::
	@ variablesprite SPRITE_FUCHSIA_GYM_4, SPRITE_JANINE: this variable sprite keeps its first look for now
	releaseall
	end


FuchsiaGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_JANINE, FuchsiaGymGuideScript_FuchsiaGymGuideWinScript
	message FuchsiaGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

FuchsiaGymGuideScript_FuchsiaGymGuideWinScript::
	message FuchsiaGymGuideWinText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



FuchsiaGymStatue::
	lockall
	goto_if_set FLAG_ENGINE_SOULBADGE, FuchsiaGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

FuchsiaGym_TrainerName_JANINE1:
	.string "JANINE$"

FuchsiaGymStatue_Beaten::
	bufferstring 1, FuchsiaGym_TrainerName_JANINE1
	goto Crystal_Std_GymStatue2Script
