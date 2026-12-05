CeladonMansion3F_MapScripts::
	.byte 0


GameFreakProgrammerScript::
	msgbox GameFreakProgrammerScript_Text_0, MSGBOX_NPC
	return


GameFreakCharacterDesignerScript::
	msgbox GameFreakCharacterDesignerScript_Text_0, MSGBOX_NPC
	return


CeladonMansion3FDevRoomSign::
	msgbox CeladonMansion3FDevRoomSign_Text_0, MSGBOX_SIGN
	return


CeladonMansion3FDrawing::
	msgbox CeladonMansion3FDrawing_Text_0, MSGBOX_SIGN
	return


CeladonMansion3FGameProgram::
	msgbox CeladonMansion3FGameProgram_Text_0, MSGBOX_SIGN
	return


CeladonMansion3FReferenceMaterial::
	msgbox CeladonMansion3FReferenceMaterial_Text_0, MSGBOX_SIGN
	return


CeladonMansion3F_GameFreakGameDesignerScript::
	lock
	faceplayer
	message CeladonMansion3F_GameFreakGameDesignerText
	waitmessage
	@ TODO: readvar VAR_DEXCAUGHT
	compare VAR_RESULT, 248
	goto_if_gt CeladonMansion3F_GameFreakGameDesignerScript_CompletedPokedex
	waitbuttonpress
	closemessage
	releaseall
	end

CeladonMansion3F_GameFreakGameDesignerText:
	.string "Is that right?\p"
	.string "I'm the GAME\n"
	.string "DESIGNER!\p"
	.string "Filling up your\n"
	.string "POKéDEX is tough,\l"
	.string "but don't give up!$"

CeladonMansion3F_GameFreakGameDesignerScript_CompletedPokedex::
	waitbuttonpress
	message CeladonMansion3F_GameFreakGameDesignerCompletedPokedexText
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	message CeladonMansion3F_GameFreakGameDesignerPauseForDiplomaText
	waitmessage
	waitbuttonpress
	@ TODO: special Diploma
	message CeladonMansion3F_GameFreakGameDesignerAfterDiplomaText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_ENABLE_DIPLOMA_PRINTING
	releaseall
	end

CeladonMansion3F_GameFreakGameDesignerCompletedPokedexText:
	.string "Wow! Excellent!\n"
	.string "You completed your\l"
	.string "POKéDEX!\p"
	.string "Congratulations!$"

CeladonMansion3F_GameFreakGameDesignerPauseForDiplomaText:
	.string "…$"

CeladonMansion3F_GameFreakGameDesignerAfterDiplomaText:
	.string "The GRAPHIC ARTIST\n"
	.string "will print out a\l"
	.string "DIPLOMA for you.\p"
	.string "You should go show\n"
	.string "it off.$"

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
	@ TODO: special PrintDiploma
	closemessage
	releaseall
	end

CeladonMansion3F_GameFreakGraphicArtistText:
	.string "I'm the GRAPHIC\n"
	.string "ARTIST.\p"
	.string "I drew you!$"

CeladonMansion3F_GameFreakGraphicArtistPrintDiplomaText:
	.string "I'm the GRAPHIC\n"
	.string "ARTIST.\p"
	.string "Oh, you completed\n"
	.string "your POKéDEX?\p"
	.string "Want me to print\n"
	.string "out your DIPLOMA?$"

CeladonMansion3F_GameFreakGraphicArtistScript_Refused::
	message CeladonMansion3F_GameFreakGraphicArtistRefusedText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CeladonMansion3F_GameFreakGraphicArtistRefusedText:
	.string "Give me a shout if\n"
	.string "you want your\l"
	.string "DIPLOMA printed.$"

GameFreakProgrammerScript_Text_0:
	.string "Who, me? I'm the\n"
	.string "PROGRAMMER.\p"
	.string "Play the slot\n"
	.string "machines!$"

GameFreakCharacterDesignerScript_Text_0:
	.string "Aren't the TWINS\n"
	.string "adorable?\p"
	.string "JASMINE's pretty\n"
	.string "too.\p"
	.string "Oh, I love them!$"

CeladonMansion3FDevRoomSign_Text_0:
	.string "GAME FREAK\n"
	.string "DEVELOPMENT ROOM$"

CeladonMansion3FDrawing_Text_0:
	.string "It's a detailed\n"
	.string "drawing of a\l"
	.string "pretty girl.$"

CeladonMansion3FGameProgram_Text_0:
	.string "It's the game\n"
	.string "program. Messing\p"
	.string "with it could put\n"
	.string "a bug in the game!$"

CeladonMansion3FReferenceMaterial_Text_0:
	.string "It's crammed with\n"
	.string "reference materi-\l"
	.string "als. There's even\l"
	.string "a POKé DOLL.$"
