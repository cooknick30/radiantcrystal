BlackthornGym2F_MapScripts::
	.byte 0


BlackthornGym2F_TrainerCooltrainermCody::
	trainerbattle_single TRAINER_COOLTRAINER_M_CODY, BlackthornGym2F_CooltrainermCodySeenText, BlackthornGym2F_CooltrainermCodyBeatenText
	goto BlackthornGym2F_TrainerCooltrainermCody_Script

BlackthornGym2F_CooltrainermCodySeenText:
	.string "It's not as if we\n"
	.string "all use dragon-\l"
	.string "type POKéMON.$"

BlackthornGym2F_CooltrainermCodyBeatenText:
	.string "Rats! If only I\n"
	.string "had a dragon!$"

BlackthornGym2F_TrainerCooltrainermCody_Script::
	message BlackthornGym2F_CooltrainermCodyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BlackthornGym2F_CooltrainermCodyAfterBattleText:
	.string "Members of our\n"
	.string "dragon-user clan\p"
	.string "can use dragon\n"
	.string "POKéMON only after\p"
	.string "our MASTER allows\n"
	.string "it.$"

BlackthornGym2F_TrainerCooltrainerfFran::
	trainerbattle_single TRAINER_COOLTRAINER_F_FRAN, BlackthornGym2F_CooltrainerfFranSeenText, BlackthornGym2F_CooltrainerfFranBeatenText
	goto BlackthornGym2F_TrainerCooltrainerfFran_Script

BlackthornGym2F_CooltrainerfFranSeenText:
	.string "I can't allow a\n"
	.string "nameless trainer\l"
	.string "past me!\p"
	.string "CLAIR would be\n"
	.string "livid if I did!$"

BlackthornGym2F_CooltrainerfFranBeatenText:
	.string "Awww… I lost…$"

BlackthornGym2F_TrainerCooltrainerfFran_Script::
	message BlackthornGym2F_CooltrainerfFranAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BlackthornGym2F_CooltrainerfFranAfterBattleText:
	.string "Uh-oh… CLAIR is\n"
	.string "going to be mad…$"

BlackthornGym2F_BlackthornGymBoulder::
	lock
	goto Crystal_Std_StrengthBoulderScript
