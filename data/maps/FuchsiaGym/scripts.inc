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
	@ variablesprite SPRITE_FUCHSIA_GYM_1, SPRITE_LASS: variable sprites keep their first look for now
	@ variablesprite SPRITE_FUCHSIA_GYM_2, SPRITE_LASS: variable sprites keep their first look for now
	@ variablesprite SPRITE_FUCHSIA_GYM_3, SPRITE_LASS: variable sprites keep their first look for now
	@ variablesprite SPRITE_FUCHSIA_GYM_4, SPRITE_YOUNGSTER: variable sprites keep their first look for now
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

FuchsiaGym_JanineText_DisappointYou:
	.string "Fufufufu…\p"
	.string "I'm sorry to dis-\n"
	.string "appoint you…\p"
	.string "I'm only joking!\p"
	.string "I'm the real deal!\p"
	.string "JANINE of FUCHSIA\n"
	.string "GYM, that's me!$"

FuchsiaGym_JanineText_ToughOne:
	.string "JANINE: You're a\n"
	.string "tough one. You\l"
	.string "definitely won…\p"
	.string "Here's SOULBADGE.\n"
	.string "Take it.$"

FuchsiaGym_Text_ReceivedSoulBadge:
	.string "{PLAYER} received\n"
	.string "SOULBADGE.$"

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

FuchsiaGym_JanineText_ToxicSpeech:
	.string "JANINE: You're so\n"
	.string "tough! I have a\l"
	.string "special gift!\p"
	.string "It's TOXIC, a pow-\n"
	.string "erful poison that\p"
	.string "steadily saps the\n"
	.string "victim's HP.$"

FuchsiaGym_JanineText_ApplyMyself:
	.string "JANINE: I'm going\n"
	.string "to really apply\p"
	.string "myself and improve\n"
	.string "my skills.\p"
	.string "I want to become\n"
	.string "better than both\l"
	.string "Father and you!$"

FuchsiaGym_LassAliceScript::
	lock
	goto_if_set FLAG_BEAT_LASS_ALICE, FuchsiaGym_LassAliceScript_AliceUnmasked
	applymovement 2, FuchsiaGym_Movement_NinjaSpin
	waitmovement 0
	faceplayer
	@ variablesprite SPRITE_FUCHSIA_GYM_1, SPRITE_LASS: variable sprites keep their first look for now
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

FuchsiaGym_LassAliceBeforeText:
	.string "Fufufu!\p"
	.string "I'm JANINE, the\n"
	.string "GYM LEADER!\p"
	.string "No, I'm not!\n"
	.string "Gotcha, sucker!$"

FuchsiaGym_LassAliceBeatenText:
	.string "I had you fooled…$"

FuchsiaGym_LassAliceScript_AliceBecomesJanine::
	@ variablesprite SPRITE_FUCHSIA_GYM_1, SPRITE_JANINE: variable sprites keep their first look for now
	releaseall
	end

FuchsiaGym_LassAliceAfterText:
	.string "How will you dis-\n"
	.string "tinguish our real\l"
	.string "LEADER?$"

FuchsiaGym_LassLindaScript::
	lock
	goto_if_set FLAG_BEAT_LASS_LINDA, FuchsiaGym_LassLindaScript_LindaUnmasked
	applymovement 3, FuchsiaGym_Movement_NinjaSpin
	waitmovement 0
	faceplayer
	@ variablesprite SPRITE_FUCHSIA_GYM_2, SPRITE_LASS: variable sprites keep their first look for now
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

FuchsiaGym_LassLindaBeforeText:
	.string "Fooled you!\n"
	.string "Hahaha!$"

FuchsiaGym_LassLindaBeatenText:
	.string "Ooh… I lost…\n"
	.string "You're not weak…$"

FuchsiaGym_LassLindaScript_LindaBecomesJanine::
	@ variablesprite SPRITE_FUCHSIA_GYM_2, SPRITE_JANINE: variable sprites keep their first look for now
	releaseall
	end

FuchsiaGym_LassLindaAfterText:
	.string "Well? Wasn't my\n"
	.string "disguise perfect?$"

FuchsiaGym_PicnickerCindyScript::
	lock
	goto_if_set FLAG_BEAT_PICNICKER_CINDY, FuchsiaGym_PicnickerCindyScript_CindyUnmasked
	applymovement 4, FuchsiaGym_Movement_NinjaSpin
	waitmovement 0
	faceplayer
	@ variablesprite SPRITE_FUCHSIA_GYM_3, SPRITE_LASS: variable sprites keep their first look for now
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

FuchsiaGym_PicnickerCindyBeforeText:
	.string "I'm JANINE!\p"
	.string "How did you know I\n"
	.string "was real?\p"
	.string "Let's battle!$"

FuchsiaGym_PicnickerCindyBeatenText:
	.string "Darn it!\n"
	.string "I wanted to win!$"

FuchsiaGym_PicnickerCindyScript_CindyBecomesJanine::
	@ variablesprite SPRITE_FUCHSIA_GYM_3, SPRITE_JANINE: variable sprites keep their first look for now
	releaseall
	end

FuchsiaGym_PicnickerCindyAfterText:
	.string "You must be\n"
	.string "getting tired.$"

FuchsiaGym_CamperBarryScript::
	lock
	goto_if_set FLAG_BEAT_CAMPER_BARRY, FuchsiaGym_CamperBarryScript_BarryUnmasked
	applymovement 5, FuchsiaGym_Movement_NinjaSpin
	waitmovement 0
	faceplayer
	@ variablesprite SPRITE_FUCHSIA_GYM_4, SPRITE_YOUNGSTER: variable sprites keep their first look for now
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

FuchsiaGym_CamperBarryBeforeText:
	.string "Wahahaha!\p"
	.string "You betcha!\n"
	.string "I'm JANINE!$"

FuchsiaGym_CamperBarryBeatenText:
	.string "My disguise was\n"
	.string "right on! Dang!$"

FuchsiaGym_CamperBarryScript_BarryBecomesJanine::
	@ variablesprite SPRITE_FUCHSIA_GYM_4, SPRITE_JANINE: variable sprites keep their first look for now
	releaseall
	end

FuchsiaGym_CamperBarryAfterText:
	.string "Hey, you. Was my\n"
	.string "disguise cute or\l"
	.string "what, huh?$"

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

FuchsiaGymGuideText:
	.string "Yo, CHAMP in\n"
	.string "making!\p"
	.string "Whoops! Take a\n"
	.string "good look around\p"
	.string "you. The trainers\n"
	.string "all look like the\l"
	.string "LEADER, JANINE.\p"
	.string "Which of them is\n"
	.string "the real JANINE?$"

FuchsiaGymGuideWinText:
	.string "That was a great\n"
	.string "battle, trainer\l"
	.string "from JOHTO!$"

FuchsiaGymStatue::
	lockall
	goto_if_set FLAG_ENGINE_SOULBADGE, FuchsiaGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

FuchsiaGym_TrainerName_JANINE1:
	.string "JANINE$"

FuchsiaGymStatue_Beaten::
	bufferstring 1, FuchsiaGym_TrainerName_JANINE1
	goto Crystal_Std_GymStatue2Script
