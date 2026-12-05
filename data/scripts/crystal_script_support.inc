@ Hand-written support for scripts converted from pret/pokecrystal
@ (porting/crystal_port). Converted scripts call these by name.

@ jumpstd PokecenterNurseScript: Emerald's nurse, bowing with whoever was talked to.
Crystal_Std_PokecenterNurseScript::
	copyvar VAR_0x800B, VAR_LAST_TALKED
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	releaseall
	end

Crystal_Std_PokecenterNurseScript_Call::
	copyvar VAR_0x800B, VAR_LAST_TALKED
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	return

@ jumpstd SmashRockScript / StrengthBoulderScript: the engine's field moves.
Crystal_Std_SmashRockScript::
	goto EventScript_RockSmash

Crystal_Std_StrengthBoulderScript::
	goto EventScript_StrengthBoulder

@ Stands in for a trainer battle until the trainer data converter lands:
@ the battle counts as won and the script carries on.
Crystal_EventScript_BattlePlaceholder::
	msgbox Crystal_Text_BattlePlaceholder, MSGBOX_DEFAULT
	closemessage
	return

Crystal_Text_BattlePlaceholder:
	.string "(This battle isn't ported yet.\n"
	.string "It counts as a win for now.)$"

@ givepoke: Crystal's result is TRUE when the Pokémon was received.
Crystal_EventScript_GivePokeResult::
	compare VAR_RESULT, 2
	goto_if_eq Crystal_EventScript_GivePokeFailed
	setvar VAR_RESULT, TRUE
	return

Crystal_EventScript_GivePokeFailed::
	setvar VAR_RESULT, FALSE
	return

@ showemote
Crystal_Movement_EmoteShock:
	emote_exclamation_mark
	step_end

Crystal_Movement_EmoteQuestion:
	emote_question_mark
	step_end

Crystal_Movement_EmoteHappy:
	emote_heart
	step_end

Crystal_Text_Empty:
	.string "$"

Crystal_Text_DSTOn:
	.string "The clock is set\n"
	.string "for summer time.\p"
	.string "Is that right?$"

Crystal_Text_DSTOff:
	.string "The clock is set\n"
	.string "for standard time.\p"
	.string "Is that right?$"
