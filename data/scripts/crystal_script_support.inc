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
@ givepoke: VAR_0x8004 = species. VAR_RESULT from givemon: 0 party, 1 PC box, 2 no room.
Crystal_EventScript_GivePokeResult::
	compare VAR_RESULT, 2
	goto_if_eq Crystal_EventScript_GivePokeFailed
	setflag FLAG_SYS_POKEMON_GET
	copyvar VAR_0x8005, VAR_RESULT
	bufferspeciesname 0, VAR_0x8004
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	compare VAR_RESULT, NO
	goto_if_eq Crystal_EventScript_GivePokeDone
	compare VAR_0x8005, 1
	goto_if_eq Crystal_EventScript_GivePokeNameBoxMon
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto Crystal_EventScript_GivePokeDone

Crystal_EventScript_GivePokeNameBoxMon:
	call Common_EventScript_NameReceivedBoxMon
Crystal_EventScript_GivePokeDone:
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

@ special BugContestJudging: the engine judges the contest and announces the
@ top three with its own ceremony texts; VAR_RESULT is the player's place.
Crystal_EventScript_BugContestJudging::
	special DetermineBugCatchingContestStandings
	setvar VAR_0x8004, 3
	special BuildBugContestPlacementString
	message gStringVar4
	waitmessage
	playfanfare MUS_SLOTS_WIN
	waitfanfare
	special CopyBugContestPlacementScoreToVar1
	msgbox Route36_NationalParkGatehouse_Text_TheScoreWas
	setvar VAR_0x8004, 2
	special BuildBugContestPlacementString
	message gStringVar4
	waitmessage
	playfanfare MUS_SLOTS_WIN
	waitfanfare
	special CopyBugContestPlacementScoreToVar1
	msgbox Route36_NationalParkGatehouse_Text_TheScoreWas
	setvar VAR_0x8004, 1
	special BuildBugContestPlacementString
	message gStringVar4
	waitmessage
	special GetWinningBugContestSpecies
	showmonpic VAR_0x8004, 10, 3, TRUE
	playfanfare MUS_EVOLVED
	waitfanfare
	waitbuttonpress
	setvar VAR_0x8004, 1
	special CopyBugContestPlacementScoreToVar1
	msgbox Route36_NationalParkGatehouse_EventScript_AwardsCeremony_Text_3
	hidemonpic
	specialvar VAR_RESULT, GetPlayerBugContestPlace
	return

@ The engine's contest ends here (time up, out of Park Balls, quit from the
@ menu): Crystal's BugContestResultsWarpScript, split around the warp.
Crystal_EventScript_BugContestWarpToResults::
	setvar VAR_BUG_CATCHING_CONTEST_STATE, 2
	warp MAP_ROUTE36_NATIONAL_PARK_GATEHOUSE, 255, 1, 5
	waitstate
	end

@ std BugContestResultsWarpScript (leaving the contest early at the Route 35
@ gate): the same warp to the Route 36 gate's ceremony.
Crystal_Std_BugContestResultsWarpScript::
Crystal_Std_BugContestResultsWarpScript_Call::
	goto Crystal_EventScript_BugContestWarpToResults

@ Runs from the gatehouse's frame table once the player arrives.
Crystal_EventScript_BugContestAfterWarp::
	lockall
	setvar VAR_BUG_CATCHING_CONTEST_STATE, 3
	setvar VAR_SCENE_ROUTE_36_NATIONAL_PARK_GATE, SCENE_ROUTE36NATIONALPARKGATE_NOOP
	clearflag FLAG_ENGINE_BUG_CONTEST_TIMER
	setflag FLAG_ROUTE_36_NATIONAL_PARK_GATE_OFFICER_CONTEST_DAY
	clearflag FLAG_ROUTE_36_NATIONAL_PARK_GATE_OFFICER_NOT_CONTEST_DAY
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Std_Movement_ContestResults_WalkAfterWarp
	waitmovement 0
	goto Crystal_Std_BugContestResultsScript

@ Before the gatehouse's objects load: show the contestants who took part.
Crystal_EventScript_BugContestGateTransition::
	compare VAR_BUG_CATCHING_CONTEST_STATE, 2
	goto_if_ne Crystal_EventScript_BugContestGateTransition_Done
	clearflag FLAG_ENGINE_BUG_CONTEST_TIMER
	setflag FLAG_WARPED_FROM_ROUTE_35_NATIONAL_PARK_GATE
	setflag FLAG_ROUTE_36_NATIONAL_PARK_GATE_OFFICER_CONTEST_DAY
	clearflag FLAG_ROUTE_36_NATIONAL_PARK_GATE_OFFICER_NOT_CONTEST_DAY
	call Crystal_Std_BugContestResults_CopyContestantsToResults_Call
Crystal_EventScript_BugContestGateTransition_Done:
	return

@ Crystal's warpcheck: take the warp under the player (src/crystal_follow.c).
Crystal_EventScript_WarpCheck::
	special Crystal_WarpCheck
	compare VAR_RESULT, TRUE
	goto_if_ne Crystal_EventScript_WarpCheck_None
	waitstate
Crystal_EventScript_WarpCheck_None:
	return

@ special MagnetTrain: Crystal plays its train animation to MUSIC_MAGNET_TRAIN here; this
@ fades to black over the same music. The `warpcheck` that follows does the warp.
Crystal_EventScript_MagnetTrain::
	fadescreen FADE_TO_BLACK
	playbgm MUS_MAGNET_TRAIN, FALSE
	delay 180
	return

@ special BillsGrandfather: pick a party Pokémon. VAR_RESULT is its species
@ (0 if cancelled), STR_VAR_1 its name.
Crystal_EventScript_BillsGrandfather::
	special ChoosePartyMon
	waitstate
	specialvar VAR_RESULT, Crystal_BillsGrandfather
	return

@ special DaisysGrooming: VAR_RESULT 0 cancelled, 1 an Egg, 2 groomed (STR_VAR_1 its nickname).
Crystal_EventScript_DaisysGrooming::
	special ChoosePartyMon
	waitstate
	specialvar VAR_RESULT, Crystal_DaisysGrooming
	return

@ special NameRater: Crystal's _NameRater (engine/events/name_rater.asm) with the
@ engine's party menu and naming screen. The last text stays on screen.
Crystal_EventScript_NameRater::
	message Crystal_Text_NameRaterHelloText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, NO
	goto_if_eq Crystal_EventScript_NameRater_ComeAgain
	message Crystal_Text_NameRaterWhichMonText
	waitmessage
	waitbuttonpress
	special ChoosePartyMon
	waitstate
	compare VAR_0x8004, 0xFF
	goto_if_eq Crystal_EventScript_NameRater_ComeAgain
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	compare VAR_RESULT, SPECIES_EGG
	goto_if_eq Crystal_EventScript_NameRater_Egg
	bufferpartymonnick 0, VAR_0x8004
	specialvar VAR_RESULT, Crystal_NameRaterIsTraded
	compare VAR_RESULT, TRUE
	goto_if_eq Crystal_EventScript_NameRater_Traded
	message Crystal_Text_NameRaterBetterNameText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, NO
	goto_if_eq Crystal_EventScript_NameRater_ComeAgain
	message Crystal_Text_NameRaterWhatNameText
	waitmessage
	waitbuttonpress
	call Common_EventScript_NameReceivedPartyMon
	specialvar VAR_RESULT, Crystal_NameRaterNameChanged
	message Crystal_Text_NameRaterNamedText
	waitmessage
	waitbuttonpress
	compare VAR_RESULT, FALSE
	goto_if_eq Crystal_EventScript_NameRater_SameName
	message Crystal_Text_NameRaterFinishedText
	waitmessage
	return

Crystal_EventScript_NameRater_SameName:
	message Crystal_Text_NameRaterSameNameText
	waitmessage
	return

Crystal_EventScript_NameRater_Traded:
	message Crystal_Text_NameRaterPerfectNameText
	waitmessage
	return

Crystal_EventScript_NameRater_Egg:
	message Crystal_Text_NameRaterEggText
	waitmessage
	return

Crystal_EventScript_NameRater_ComeAgain:
	message Crystal_Text_NameRaterComeAgainText
	waitmessage
	return

@ trade NPC_TRADE_*: Crystal's NPCTrade (engine/events/npc_trade.asm). VAR_0x8008 is
@ the trade; src/crystal_script_specials.c has Crystal's trade table and texts.
@ VAR_0x8009 picks the text: 0 intro, 1 cancel, 2 wrong, 3 complete, 4 after.
@ The last text stays on screen.
Crystal_EventScript_NPCTrade::
	specialvar VAR_RESULT, Crystal_NPCTradeInfo
	setvar VAR_0x8009, 4
	compare VAR_RESULT, TRUE
	goto_if_eq Crystal_EventScript_NPCTrade_Text
	setvar VAR_0x8009, 0
	special Crystal_NPCTradeText
	message gStringVar4
	waitmessage
	yesnobox 20, 8
	setvar VAR_0x8009, 1
	compare VAR_RESULT, NO
	goto_if_eq Crystal_EventScript_NPCTrade_Text
	special ChoosePartyMon
	waitstate
	compare VAR_0x8004, 0xFF
	goto_if_eq Crystal_EventScript_NPCTrade_Text
	copyvar VAR_0x8005, VAR_0x8004
	specialvar VAR_RESULT, Crystal_NPCTradeCheckMon
	setvar VAR_0x8009, 2
	compare VAR_RESULT, FALSE
	goto_if_eq Crystal_EventScript_NPCTrade_Text
	message Crystal_Text_NPCTradeCableText
	waitmessage
	waitbuttonpress
	closemessage
	special CreateInGameTradePokemon
	special DoInGameTradeScene
	waitstate
	specialvar VAR_RESULT, Crystal_NPCTradeInfo
	message Crystal_Text_NPCTraded
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	setvar VAR_0x8009, 3
Crystal_EventScript_NPCTrade_Text:
	specialvar VAR_RESULT, Crystal_NPCTradeInfo
	special Crystal_NPCTradeText
	message gStringVar4
	waitmessage
	return

@ special PlayersHousePC: the bedroom PC (item storage, mailbox, decorations).
@ VAR_RESULT = FALSE: Crystal's TRUE (warp after a mobile save) never happens.
Crystal_EventScript_PlayersHousePC::
	playse SE_PC_LOGIN
	special BedroomPC
	waitstate
	specialvar VAR_RESULT, Crystal_DecorationsChanged
	return

@ describedecoration: VAR_0x8004 = DECODESC_* slot (0 poster, 1 left doll, 2 right doll,
@ 3 big doll, 4 console). The wording is this project's own.
Crystal_EventScript_DescribeDecoration::
	specialvar VAR_RESULT, Crystal_DescribeDecoration
	compare VAR_RESULT, FALSE
	goto_if_eq Crystal_EventScript_DescribeDecoration_Done
	switch VAR_0x8004
	case 0, Crystal_EventScript_DescribeDecoration_Poster
	case 3, Crystal_EventScript_DescribeDecoration_BigDoll
	case 4, Crystal_EventScript_DescribeDecoration_Console
	msgbox Crystal_Text_DecoOrnament, MSGBOX_DEFAULT
	goto Crystal_EventScript_DescribeDecoration_Close
Crystal_EventScript_DescribeDecoration_Poster:
	compare VAR_CRYSTAL_DECO_POSTER, 16
	goto_if_eq Crystal_EventScript_DescribeDecoration_TownMap
	msgbox Crystal_Text_DecoPoster, MSGBOX_DEFAULT
	goto Crystal_EventScript_DescribeDecoration_Close
Crystal_EventScript_DescribeDecoration_TownMap:
	msgbox Crystal_Text_DecoTownMap, MSGBOX_DEFAULT
	closemessage
	special FieldShowRegionMap
	waitstate
	return
Crystal_EventScript_DescribeDecoration_BigDoll:
	msgbox Crystal_Text_DecoBigDoll, MSGBOX_DEFAULT
	goto Crystal_EventScript_DescribeDecoration_Close
Crystal_EventScript_DescribeDecoration_Console:
	msgbox Crystal_Text_DecoConsole, MSGBOX_DEFAULT
Crystal_EventScript_DescribeDecoration_Close:
	closemessage
Crystal_EventScript_DescribeDecoration_Done:
	return

Crystal_Text_DecoOrnament:
	.string "It's a {STR_VAR_1}.\nIt looks really cute!$"
Crystal_Text_DecoPoster:
	.string "It's a {STR_VAR_1}.\nIt brightens up the wall.$"
Crystal_Text_DecoTownMap:
	.string "It's the TOWN MAP.$"
Crystal_Text_DecoBigDoll:
	.string "It's a {STR_VAR_1}!\nIt's big, soft and squishy.$"
Crystal_Text_DecoConsole:
	.string "It's a {STR_VAR_1}.\nNo time to play right now!$"
@ special DisplayUnownWords: VAR_RESULT is Crystal's UNOWNWORDS_* (ESCAPE, LIGHT,
@ WATER, HO-OH); the word stays up in Unown letters until a button is pressed.
Crystal_EventScript_DisplayUnownWords::
	switch VAR_RESULT
	case 1, Crystal_EventScript_DisplayUnownWords_Light
	case 2, Crystal_EventScript_DisplayUnownWords_Water
	case 3, Crystal_EventScript_DisplayUnownWords_HoOh
	unownmessage Crystal_UnownWord_Escape
	goto Crystal_EventScript_DisplayUnownWords_Wait
Crystal_EventScript_DisplayUnownWords_Light:
	unownmessage Crystal_UnownWord_Light
	goto Crystal_EventScript_DisplayUnownWords_Wait
Crystal_EventScript_DisplayUnownWords_Water:
	unownmessage Crystal_UnownWord_Water
	goto Crystal_EventScript_DisplayUnownWords_Wait
Crystal_EventScript_DisplayUnownWords_HoOh:
	unownmessage Crystal_UnownWord_HoOh
Crystal_EventScript_DisplayUnownWords_Wait:
	waitbuttonpress
	playse SE_SELECT
	closeunownmessage
	return

Crystal_UnownWord_Escape:
	.unown "ESCAPE$"
Crystal_UnownWord_Light:
	.unown "LIGHT$"
Crystal_UnownWord_Water:
	.unown "WATER$"
@ The Unown font has no hyphen.
Crystal_UnownWord_HoOh:
	.unown "HO OH$"

@ ---- Events a Crystal guide sends the player to (porting/crystal_port/guide_audit.py)

@ special OlderHaircutBrother / YoungerHaircutBrother: pick a Pokémon, then the
@ engine's haircut. VAR_RESULT as in Crystal: 0 cancelled, 1 an Egg, 2 to 4 how
@ much happier it became.
Crystal_EventScript_OlderHaircut::
	call Crystal_EventScript_HaircutChooseMon
	compare VAR_RESULT, 2
	goto_if_ne Crystal_EventScript_HaircutDone
	special OlderHaircutBrother
	addvar VAR_RESULT, 2
	return

Crystal_EventScript_YoungerHaircut::
	call Crystal_EventScript_HaircutChooseMon
	compare VAR_RESULT, 2
	goto_if_ne Crystal_EventScript_HaircutDone
	special YoungerHaircutBrother
	addvar VAR_RESULT, 2
	return

Crystal_EventScript_HaircutChooseMon::
	special ChoosePartyMon
	waitstate
	setvar VAR_RESULT, 0
	compare VAR_0x8004, 0xFF
	goto_if_eq Crystal_EventScript_HaircutDone
	special IsSelectedMonEgg
	compare VAR_RESULT, FALSE
	goto_if_ne Crystal_EventScript_HaircutEgg
	bufferpartymonnick 0, VAR_0x8004
	setvar VAR_RESULT, 2
	return

Crystal_EventScript_HaircutEgg::
	setvar VAR_RESULT, 1
Crystal_EventScript_HaircutDone::
	return

@ special ReturnShuckie (Cianwood's Mania)
Crystal_EventScript_ReturnShuckie::
	special ChoosePartyMon
	waitstate
	specialvar VAR_RESULT, Crystal_ReturnShuckie
	return

@ special CheckMagikarpLength (Lake of Rage)
Crystal_EventScript_CheckMagikarpLength::
	special ChoosePartyMon
	waitstate
	specialvar VAR_RESULT, Crystal_CheckMagikarpLength
	compare VAR_RESULT, 2
	goto_if_lt Crystal_EventScript_HaircutDone
	copyvar VAR_0x8005, VAR_RESULT
	msgbox Crystal_Text_MagikarpLength, MSGBOX_DEFAULT
	copyvar VAR_RESULT, VAR_0x8005
	return

Crystal_Text_MagikarpLength:
	.string "This one measures {STR_VAR_2} inches.$"

@ special MagikarpHouseSign: the current record
Crystal_EventScript_MagikarpHouseSign::
	special Crystal_MagikarpHouseSign
	msgbox Crystal_Text_MagikarpRecord, MSGBOX_DEFAULT
	return

Crystal_Text_MagikarpRecord:
	.string "Current record:\n{STR_VAR_3} inches, caught by {STR_VAR_2}$"

@ checkpokemail (Route 31): pick the Pokémon holding Randy's letter. VAR_RESULT as
@ in Crystal: 0 wrong mail, 1 correct, 2 refused, 3 no mail, 4 the last Pokémon.
Crystal_EventScript_CheckPokeMail::
	special ChoosePartyMon
	waitstate
	setvar VAR_RESULT, 2
	compare VAR_0x8004, 0xFF
	goto_if_eq Crystal_EventScript_HaircutDone
	setvar VAR_0x8005, INGAME_TRADE_GIFT_SPEAROW
	special CheckForGiftMonAndTakeMail
	switch VAR_RESULT
	case GIFTMON_MATCH, Crystal_EventScript_CheckPokeMail_Correct
	case GIFTMON_NO_MAIL, Crystal_EventScript_CheckPokeMail_NoMail
	case GIFTMON_LAST_MON, Crystal_EventScript_CheckPokeMail_LastMon
	setvar VAR_RESULT, 0
	return

Crystal_EventScript_CheckPokeMail_Correct::
	setvar VAR_RESULT, 1
	return

Crystal_EventScript_CheckPokeMail_NoMail::
	setvar VAR_RESULT, 3
	return

Crystal_EventScript_CheckPokeMail_LastMon::
	setvar VAR_RESULT, 4
	return

@ ---- Crystal's remaining event specials (src/crystal_events.c)

@ special MapRadio: a radio on a shelf. VAR_RESULT is Crystal's MAPRADIO_ station
@ (0 the Pokémon channel, 4 the Lucky Channel); it plays in the message box
@ until A or B, then the map's music comes back.
Crystal_EventScript_MapRadio::
	copyvar VAR_0x8004, VAR_RESULT
	compare VAR_0x8004, 4
	call_if_eq Crystal_EventScript_MapRadio_Lucky
	special FieldRadio
	waitstate
	special Crystal_RestoreMapMusic
	return

Crystal_EventScript_MapRadio_Lucky::
	setvar VAR_0x8004, STATION_LUCKY_CHANNEL
	return

@ special PhotoStudio (engine/events/print_photo.asm). Crystal prints the photo
@ on the Game Boy Printer; here the camera flashes and the picture is shown.
Crystal_EventScript_PhotoStudio::
	message Crystal_Text_PhotoWhichMon
	waitmessage
	waitbuttonpress
	special ChoosePartyMon
	waitstate
	compare VAR_0x8004, 0xFF
	goto_if_eq Crystal_EventScript_PhotoStudio_Cancel
	special IsSelectedMonEgg
	compare VAR_RESULT, FALSE
	goto_if_ne Crystal_EventScript_PhotoStudio_Egg
	message Crystal_Text_PhotoHoldStill
	waitmessage
	waitbuttonpress
	closemessage
	playse SE_CLICK
	fadescreen FADE_TO_WHITE
	special Crystal_ShowPartyMonPic
	fadescreen FADE_FROM_WHITE
	playmoncry VAR_0x8005, 0
	waitmoncry
	waitbuttonpress
	hidemonpic
	message Crystal_Text_PhotoPresto
	waitmessage
	return

Crystal_EventScript_PhotoStudio_Cancel::
	message Crystal_Text_PhotoNo
	waitmessage
	return

Crystal_EventScript_PhotoStudio_Egg::
	message Crystal_Text_PhotoEgg
	waitmessage
	return

@ special PokeSeer (engine/events/poke_seer.asm): where, when and at what level
@ a Pokémon was met, then a word on how it has grown since.
Crystal_EventScript_PokeSeer::
	message Crystal_Text_SeerSeeAll
	waitmessage
	waitbuttonpress
	special ChoosePartyMon
	waitstate
	compare VAR_0x8004, 0xFF
	goto_if_eq Crystal_EventScript_PokeSeer_Cancel
	specialvar VAR_RESULT, Crystal_PokeSeer
	switch VAR_RESULT
	case 0, Crystal_EventScript_PokeSeer_Met
	case 1, Crystal_EventScript_PokeSeer_Traded
	case 3, Crystal_EventScript_PokeSeer_LevelOnly
	case 4, Crystal_EventScript_PokeSeer_Egg
	message Crystal_Text_SeerCantTell
	waitmessage
	return

Crystal_EventScript_PokeSeer_Cancel::
	message Crystal_Text_SeerDoNothing
	waitmessage
	return

Crystal_EventScript_PokeSeer_Egg::
	message Crystal_Text_SeerEgg
	waitmessage
	return

Crystal_EventScript_PokeSeer_Met::
	message Crystal_Text_SeerNameLocation
	goto Crystal_EventScript_PokeSeer_TimeLevel

Crystal_EventScript_PokeSeer_Traded::
	message Crystal_Text_SeerTrade
Crystal_EventScript_PokeSeer_TimeLevel::
	waitmessage
	waitbuttonpress
	special Crystal_PokeSeerTimeLevel
	message Crystal_Text_SeerTimeLevel
	goto Crystal_EventScript_PokeSeer_Advice

Crystal_EventScript_PokeSeer_LevelOnly::
	message Crystal_Text_SeerNoLocation
Crystal_EventScript_PokeSeer_Advice::
	waitmessage
	waitbuttonpress
	specialvar VAR_RESULT, Crystal_PokeSeerAdvice
	switch VAR_RESULT
	case 1, Crystal_EventScript_PokeSeer_MoreConfident
	case 2, Crystal_EventScript_PokeSeer_MuchStrength
	case 3, Crystal_EventScript_PokeSeer_Mighty
	case 4, Crystal_EventScript_PokeSeer_Impressed
	message Crystal_Text_SeerMoreCare
	waitmessage
	return

Crystal_EventScript_PokeSeer_MoreConfident::
	message Crystal_Text_SeerMoreConfident
	waitmessage
	return

Crystal_EventScript_PokeSeer_MuchStrength::
	message Crystal_Text_SeerMuchStrength
	waitmessage
	return

Crystal_EventScript_PokeSeer_Mighty::
	message Crystal_Text_SeerMighty
	waitmessage
	return

Crystal_EventScript_PokeSeer_Impressed::
	message Crystal_Text_SeerImpressed
	waitmessage
	return

@ special CelebiShrineEvent (engine/events/celebi.asm): Celebi floats down in
@ front of the shrine before the battle.
Crystal_EventScript_CelebiShrineEvent::
	special Crystal_CelebiShrineEvent
	waitstate
	return

@ Asked once on a save that was already past the officer in Elm's lab when
@ naming the rival was added (TryStartLateRivalNaming in src/tv.c).
EventScript_LateRivalNaming::
	lockall
	msgbox Text_LateRivalNaming_Ask, MSGBOX_DEFAULT
	fadescreen FADE_TO_BLACK
	special SetRivalNickname
	waitstate
	msgbox Text_LateRivalNaming_Done, MSGBOX_DEFAULT
	releaseall
	end

Text_LateRivalNaming_Ask:
	.string "That red-haired boy who took a\n"
	.string "POKéMON from PROF.ELM's LAB…\p"
	.string "The police never wrote his name\n"
	.string "down. What was it again?$"

Text_LateRivalNaming_Done:
	.string "Right! His name was {RIVAL}.$"

@ The door of a house Crystal draws as scenery with a blank front
@ (porting/crystal_art/art.py locked_doors): it cannot be opened.
EventScript_LockedHouseDoor::
	msgbox Text_LockedHouseDoor, MSGBOX_SIGN
	end

Text_LockedHouseDoor:
	.string "It's locked.\n"
	.string "Nobody seems to be home.$"
