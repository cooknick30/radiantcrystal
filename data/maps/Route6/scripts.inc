Route6_MapScripts::
	.byte 0


Route6PokefanMScript::
	msgbox Route6_Text_Route6PokefanMText, MSGBOX_NPC
	return


Route6UndergroundPathSign::
	msgbox Route6_Text_Route6UndergroundPathSignText, MSGBOX_SIGN
	return


Route6_TrainerPokefanmRex::
	trainerbattle_single TRAINER_POKEFAN_M_REX, Route6_PokefanmRexSeenText, Route6_PokefanmRexBeatenText
	goto Route6_TrainerPokefanmRex_Script



Route6_TrainerPokefanmRex_Script::
	message Route6_PokefanmRexAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route6_TrainerPokefanmAllan::
	trainerbattle_single TRAINER_POKEFAN_M_ALLAN, Route6_PokefanmAllanSeenText, Route6_PokefanmAllanBeatenText
	goto Route6_TrainerPokefanmAllan_Script



Route6_TrainerPokefanmAllan_Script::
	message Route6_PokefanmAllanAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
