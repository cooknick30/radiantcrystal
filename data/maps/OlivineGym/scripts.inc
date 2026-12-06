OlivineGym_MapScripts::
	.byte 0


OlivineGymJasmineScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_JASMINE, OlivineGymJasmineScript_FightDone
	message OlivineGym_Jasmine_SteelTypeIntro
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_JASMINE_JASMINE1, OlivineGym_Jasmine_BetterTrainer
	setflag FLAG_BEAT_JASMINE
	message OlivineGym_Text_ReceivedMineralBadge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	setflag FLAG_BADGE06_GET
	specialvar VAR_RESULT, Crystal_CountBadges
	call OlivineGymActivateRockets_Call
	goto OlivineGymJasmineScript_FightDone

OlivineGymJasmineScript_FightDone::
	goto_if_set FLAG_GOT_TM23_IRON_TAIL, OlivineGymJasmineScript_GotIronTail
	message OlivineGym_Jasmine_BadgeSpeech
	waitmessage
	waitbuttonpress
	giveitem ITEM_TM23_IRON_TAIL, 1
	compare VAR_RESULT, FALSE
	goto_if_eq OlivineGymJasmineScript_NoRoomForIronTail
	setflag FLAG_GOT_TM23_IRON_TAIL
	message OlivineGym_Jasmine_IronTailSpeech
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end




OlivineGymActivateRockets_Call::
	compare VAR_RESULT, 7
	goto_if_eq OlivineGymActivateRockets_RadioTowerRockets_Call
	compare VAR_RESULT, 6
	goto_if_eq OlivineGymActivateRockets_GoldenrodRockets_Call
	return

OlivineGymJasmineScript_GotIronTail::
	message OlivineGym_Jasmine_GoodLuck
	waitmessage
	waitbuttonpress
	goto OlivineGymJasmineScript_NoRoomForIronTail


OlivineGymJasmineScript_NoRoomForIronTail::
	closemessage
	releaseall
	end


OlivineGymActivateRockets_RadioTowerRockets_Call::
	goto Crystal_Std_RadioTowerRocketsScript_Call

OlivineGymActivateRockets_GoldenrodRockets_Call::
	goto Crystal_Std_GoldenrodRocketsScript_Call


OlivineGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_JASMINE, OlivineGymGuideScript_OlivineGymGuideWinScript
	goto_if_unset FLAG_JASMINE_RETURNED_TO_GYM, OlivineGymGuideScript_OlivineGymGuidePreScript
	message OlivineGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OlivineGymGuideScript_OlivineGymGuideWinScript::
	message OlivineGymGuideWinText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OlivineGymGuideScript_OlivineGymGuidePreScript::
	message OlivineGymGuidePreText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end




OlivineGymStatue::
	lockall
	goto_if_set FLAG_BADGE06_GET, OlivineGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

OlivineGym_TrainerName_JASMINE1:
	.string "JASMINE$"

OlivineGymStatue_Beaten::
	bufferstring 1, OlivineGym_TrainerName_JASMINE1
	goto Crystal_Std_GymStatue2Script
