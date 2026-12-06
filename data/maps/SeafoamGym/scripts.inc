SeafoamGym_MapScripts::
	.byte 0


SeafoamGymBlaineScript::
	lock
	faceplayer
	goto_if_set FLAG_ENGINE_VOLCANOBADGE, SeafoamGymBlaineScript_FightDone
	message SeafoamGym_BlaineIntroText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_BLAINE, SeafoamGym_BlaineWinLossText
	goto_if_set FLAG_ENGINE_VOLCANOBADGE, SeafoamGymBlaineScript_ReturnAfterBattle
	clearflag FLAG_SEAFOAM_GYM_GYM_GUIDE
	addobject 2
	goto SeafoamGymBlaineScript_ReturnAfterBattle

SeafoamGymBlaineScript_FightDone::
	message SeafoamGym_BlaineFightDoneText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



SeafoamGymBlaineScript_ReturnAfterBattle::
	setflag FLAG_BEAT_BLAINE
	message SeafoamGym_ReceivedVolcanoBadgeText
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	setflag FLAG_ENGINE_VOLCANOBADGE
	message SeafoamGym_BlaineAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end




SeafoamGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_TALKED_TO_SEAFOAM_GYM_GUIDE_ONCE, SeafoamGymGuideScript_TalkedToSeafoamGymGuideScript
	message SeafoamGymGuideWinText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_TALKED_TO_SEAFOAM_GYM_GUIDE_ONCE
	releaseall
	end

SeafoamGymGuideScript_TalkedToSeafoamGymGuideScript::
	message SeafoamGymGuideWinText2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
