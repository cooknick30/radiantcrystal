PokeSeersHouse_MapScripts::
	.byte 0


PokeSeersHouse_SeerScript::
	lock
	faceplayer
	call Crystal_EventScript_PokeSeer
	waitbuttonpress
	closemessage
	releaseall
	end
