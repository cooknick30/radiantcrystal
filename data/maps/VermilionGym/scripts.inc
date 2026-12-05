VermilionGym_MapScripts::
	.byte 0


VermilionGymTrashCan::
	msgbox VermilionGymTrashCan_Text_0, MSGBOX_SIGN
	return


VermilionGymSurgeScript::
	lock
	faceplayer
	goto_if_set FLAG_ENGINE_THUNDERBADGE, VermilionGymSurgeScript_FightDone
	message VermilionGym_LtSurgeIntroText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_LT_SURGE, VermilionGym_LtSurgeWinLossText
	setflag FLAG_BEAT_LTSURGE
	settrainerflag TRAINER_GENTLEMAN_GREGORY
	settrainerflag TRAINER_GUITARIST_VINCENT
	settrainerflag TRAINER_JUGGLER_HORTON
	message VermilionGym_ReceivedThunderBadgeText
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	setflag FLAG_ENGINE_THUNDERBADGE
	message VermilionGym_LtSurgeThunderBadgeText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

VermilionGymSurgeScript_FightDone::
	message VermilionGym_LtSurgeFightDoneText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

VermilionGym_LtSurgeIntroText:
	.string "SURGE: Hey, you\n"
	.string "little tyke!\p"
	.string "I have to hand it\n"
	.string "to you. It may not\p"
	.string "be very smart to\n"
	.string "challenge me, but\l"
	.string "it takes guts!\p"
	.string "When it comes to\n"
	.string "electric POKéMON,\l"
	.string "I'm number one!\p"
	.string "I've never lost on\n"
	.string "the battlefield.\p"
	.string "I'll zap you just\n"
	.string "like I did my\l"
	.string "enemies in war!$"

VermilionGym_LtSurgeWinLossText:
	.string "SURGE: Arrrgh!\n"
	.string "You are strong!\p"
	.string "OK, kid. You get\n"
	.string "THUNDERBADGE!$"

VermilionGym_ReceivedThunderBadgeText:
	.string "{PLAYER} received\n"
	.string "THUNDERBADGE.$"

VermilionGym_LtSurgeThunderBadgeText:
	.string "SURGE: THUNDER-\n"
	.string "BADGE increases\l"
	.string "POKéMON's speed. \p"
	.string "Consider it proof\n"
	.string "that you defeated\p"
	.string "me. You wear it\n"
	.string "proudly, hear?$"

VermilionGym_LtSurgeFightDoneText:
	.string "SURGE: Hey, kid!\n"
	.string "Still slugging and\l"
	.string "chugging away?\p"
	.string "My POKéMON and I\n"
	.string "are still at it!$"

VermilionGym_TrainerGentlemanGregory::
	trainerbattle_single TRAINER_GENTLEMAN_GREGORY, VermilionGym_GentlemanGregorySeenText, VermilionGym_GentlemanGregoryBeatenText
	goto VermilionGym_TrainerGentlemanGregory_Script

VermilionGym_GentlemanGregorySeenText:
	.string "You're here to\n"
	.string "defeat LT.SURGE?\p"
	.string "Not if I can help\n"
	.string "it!$"

VermilionGym_GentlemanGregoryBeatenText:
	.string "Sorry I failed\n"
	.string "you, LT.SURGE,\l"
	.string "sir!$"

VermilionGym_TrainerGentlemanGregory_Script::
	message VermilionGym_GentlemanGregoryAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

VermilionGym_GentlemanGregoryAfterBattleText:
	.string "When I was still\n"
	.string "in the army, LT.\p"
	.string "SURGE saved my\n"
	.string "life.$"

VermilionGym_TrainerGuitaristVincent::
	trainerbattle_single TRAINER_GUITARIST_VINCENT, VermilionGym_GuitaristVincentSeenText, VermilionGym_GuitaristVincentBeatenText
	goto VermilionGym_TrainerGuitaristVincent_Script

VermilionGym_GuitaristVincentSeenText:
	.string "LT.SURGE recog-\n"
	.string "nized my potential\p"
	.string "with electric\n"
	.string "POKéMON.\p"
	.string "Think you can beat\n"
	.string "me?$"

VermilionGym_GuitaristVincentBeatenText:
	.string "Ooh, how shocking!$"

VermilionGym_TrainerGuitaristVincent_Script::
	message VermilionGym_GuitaristVincentAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

VermilionGym_GuitaristVincentAfterBattleText:
	.string "If the GYM's traps\n"
	.string "were working, you\p"
	.string "would have been\n"
	.string "toast…$"

VermilionGym_TrainerJugglerHorton::
	trainerbattle_single TRAINER_JUGGLER_HORTON, VermilionGym_JugglerHortonSeenText, VermilionGym_JugglerHortonBeatenText
	goto VermilionGym_TrainerJugglerHorton_Script

VermilionGym_JugglerHortonSeenText:
	.string "I'm going to take\n"
	.string "you down! Prepare\l"
	.string "to be shocked!$"

VermilionGym_JugglerHortonBeatenText:
	.string "Gwaaah!\n"
	.string "I was overpowered…$"

VermilionGym_TrainerJugglerHorton_Script::
	message VermilionGym_JugglerHortonAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

VermilionGym_JugglerHortonAfterBattleText:
	.string "Don't get too com-\n"
	.string "fortable about\p"
	.string "beating me…\n"
	.string "LT.SURGE is tough.$"

VermilionGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_LTSURGE, VermilionGymGuideScript_VermilionGymGuideWinScript
	message VermilionGymGuideText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

VermilionGymGuideScript_VermilionGymGuideWinScript::
	message VermilionGymGuideWinText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

VermilionGymGuideText:
	.string "Yo! CHAMP in\n"
	.string "making!\p"
	.string "You lucked out\n"
	.string "this time.\p"
	.string "LT.SURGE is very\n"
	.string "cautious. He has\p"
	.string "traps set all over\n"
	.string "the GYM.\p"
	.string "But--he-heh--the\n"
	.string "traps aren't\l"
	.string "active right now.\p"
	.string "You'll have no\n"
	.string "problem getting to\l"
	.string "LT.SURGE.$"

VermilionGymGuideWinText:
	.string "Whew! That was an\n"
	.string "electrifying bout!\p"
	.string "It sure made me\n"
	.string "nervous.$"

VermilionGymStatue::
	lockall
	goto_if_set FLAG_ENGINE_THUNDERBADGE, VermilionGymStatue_Beaten
	goto Crystal_Std_GymStatue1Script

VermilionGym_TrainerName_LT_SURGE1:
	.string "LT.SURGE$"

VermilionGymStatue_Beaten::
	bufferstring 1, VermilionGym_TrainerName_LT_SURGE1
	goto Crystal_Std_GymStatue2Script

VermilionGymTrashCan_Text_0:
	.string "Nope! Nothing here\n"
	.string "but trash.$"
