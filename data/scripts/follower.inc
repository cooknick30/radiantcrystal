@ Talking to the following Pokémon (src/follower.c).
EventScript_Follower::
	lock
	faceplayer
	special Follower_Interact
	compare VAR_0x8004, SPECIES_NONE
	goto_if_eq EventScript_FollowerEnd
	playmoncry VAR_0x8004, 0
	msgbox gStringVar4, MSGBOX_DEFAULT
	waitmoncry
EventScript_FollowerEnd:
	release
	end
