CeladonMansion3F_MapScripts::
	.byte 0


GameFreakProgrammerScript::
	msgbox CeladonMansion3F_Text_GameFreakProgrammerText, MSGBOX_NPC
	return


GameFreakCharacterDesignerScript::
	msgbox CeladonMansion3F_Text_GameFreakCharacterDesignerText, MSGBOX_NPC
	return


CeladonMansion3FDevRoomSign::
	msgbox CeladonMansion3F_Text_CeladonMansion3FDevRoomSignText, MSGBOX_SIGN
	return


CeladonMansion3FDrawing::
	msgbox CeladonMansion3F_Text_CeladonMansion3FDrawingText, MSGBOX_SIGN
	return


CeladonMansion3FGameProgram::
	msgbox CeladonMansion3F_Text_CeladonMansion3FGameProgramText, MSGBOX_SIGN
	return


CeladonMansion3FReferenceMaterial::
	msgbox CeladonMansion3F_Text_CeladonMansion3FReferenceMaterialText, MSGBOX_SIGN
	return


CeladonMansion3F_GameFreakGameDesignerScript::
	lock
	faceplayer
	message CeladonMansion3F_GameFreakGameDesignerText
	waitmessage
	specialvar VAR_RESULT, Crystal_GetDexCaught
	compare VAR_RESULT, 248
	goto_if_gt CeladonMansion3F_GameFreakGameDesignerScript_CompletedPokedex
	waitbuttonpress
	closemessage
	releaseall
	end


CeladonMansion3F_GameFreakGameDesignerScript_CompletedPokedex::
	waitbuttonpress
	message CeladonMansion3F_GameFreakGameDesignerCompletedPokedexText
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	message CeladonMansion3F_GameFreakGameDesignerPauseForDiplomaText
	waitmessage
	waitbuttonpress
	special Crystal_ShowDiploma
	waitstate
	message CeladonMansion3F_GameFreakGameDesignerAfterDiplomaText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_ENABLE_DIPLOMA_PRINTING
	releaseall
	end




CeladonMansion3F_GameFreakGraphicArtistScript::
	lock
	faceplayer
	goto_if_set FLAG_ENABLE_DIPLOMA_PRINTING, CeladonMansion3F_GameFreakGraphicArtistScript_CanPrintDiploma
	message CeladonMansion3F_GameFreakGraphicArtistText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeladonMansion3F_GameFreakGraphicArtistScript_CanPrintDiploma::
	message CeladonMansion3F_GameFreakGraphicArtistPrintDiplomaText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq CeladonMansion3F_GameFreakGraphicArtistScript_Refused
	special Crystal_ShowDiploma
	waitstate
	closemessage
	releaseall
	end



CeladonMansion3F_GameFreakGraphicArtistScript_Refused::
	message CeladonMansion3F_GameFreakGraphicArtistRefusedText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
