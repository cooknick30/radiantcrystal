Route30_MapScripts::
	.byte 0


Route30FruitTree1::
	setvar VAR_0x8004, 2
	goto Crystal_EventScript_FruitTree
	return


Route30FruitTree2::
	setvar VAR_0x8004, 5
	goto Crystal_EventScript_FruitTree
	return


Route30CooltrainerFScript::
	msgbox Route30_Text_Route30CooltrainerFText, MSGBOX_NPC
	return


Route30Antidote::
	finditem ITEM_ANTIDOTE
	return


Route30Sign::
	msgbox Route30_Text_Route30SignText, MSGBOX_SIGN
	return


MrPokemonsHouseDirectionsSign::
	msgbox Route30_Text_MrPokemonsHouseDirectionsSignText, MSGBOX_SIGN
	return


MrPokemonsHouseSign::
	msgbox Route30_Text_MrPokemonsHouseSignText, MSGBOX_SIGN
	return


Route30TrainerTips::
	msgbox Route30_Text_Route30TrainerTipsText, MSGBOX_SIGN
	return


Route30_YoungsterJoey_ImportantBattleScript::
	lock
	waitse
	@ TODO: playmusic MUSIC_JOHTO_TRAINER_BATTLE
	message Route30_Text_UseTackle
	waitmessage
	delay 60
	closemessage
	playse SE_SELECT
	applymovement 7, Route30_JoeysRattataAttacksMovement
	waitmovement 0
	faceplayer
	message Route30_Text_ThisIsABigBattle
	waitmessage
	waitbuttonpress
	turnobject 1, DIR_NORTH
	closemessage
	playse SE_SELECT
	applymovement 6, Route30_MikeysRattataAttacksMovement
	waitmovement 0
	fadedefaultbgm
	releaseall
	end


Route30_JoeysRattataAttacksMovement:
	lock_facing_direction
	walk_fast_up
	walk_fast_down
	step_end


Route30_MikeysRattataAttacksMovement:
	lock_facing_direction
	walk_fast_down
	walk_fast_up
	step_end

Route30_TrainerYoungsterJoey::
	trainerbattle_single TRAINER_JOEY_1, Route30_YoungsterJoey1SeenText, Route30_YoungsterJoey1BeatenText
	goto Route30_TrainerYoungsterJoey_Script



Route30_TrainerYoungsterJoey_Script::
	setvar VAR_0x8008, 0
	call CrystalPhoneNpcScript
	releaseall
	end

Route30_TrainerYoungsterMikey::
	trainerbattle_single TRAINER_MIKEY, Route30_YoungsterMikeySeenText, Route30_YoungsterMikeyBeatenText
	goto Route30_TrainerYoungsterMikey_Script



Route30_TrainerYoungsterMikey_Script::
	message Route30_YoungsterMikeyAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route30_TrainerBugCatcherDon::
	trainerbattle_single TRAINER_DON, Route30_BugCatcherDonSeenText, Route30_BugCatcherDonBeatenText
	goto Route30_TrainerBugCatcherDon_Script



Route30_TrainerBugCatcherDon_Script::
	message Route30_BugCatcherDonAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route30YoungsterScript::
	lock
	faceplayer
	goto_if_set FLAG_GAVE_MYSTERY_EGG_TO_ELM, Route30YoungsterScript_CompletedEggQuest
	message Route30YoungsterText_DirectionsToMrPokemonsHouse
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route30YoungsterScript_CompletedEggQuest::
	message Route30YoungsterText_EveryoneIsBattling
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



Route30_ObjectEvent::
	lock
	faceplayer
	message Route30_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
