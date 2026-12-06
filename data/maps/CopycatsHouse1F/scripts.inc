CopycatsHouse1F_MapScripts::
	.byte 0


CopycatsHouse1FPokefanMScript::
	msgbox CopycatsHouse1F_Text_CopycatsHouse1FPokefanMText, MSGBOX_NPC
	return


CopycatsHouse1FPokefanFScript::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_MACHINE_PART, CopycatsHouse1FPokefanFScript_ReturnedMachinePart
	message CopycatsHouse1FPokefanFText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CopycatsHouse1FPokefanFScript_ReturnedMachinePart::
	message CopycatsHouse1FPokefanFText_ReturnedMachinePart
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



CopycatsHouse1FBlisseyScript::
	lock
	message CopycatsHouse1FBlisseyText
	waitmessage
	playmoncry SPECIES_BLISSEY, 0
	waitbuttonpress
	closemessage
	releaseall
	end
