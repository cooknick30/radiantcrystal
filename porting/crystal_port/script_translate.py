"""Translate pret/pokecrystal event scripts into this engine's script assembly.

Each Crystal label reachable from a map's objects, signs, coord events,
scene scripts and callbacks is translated command by command into Emerald
script commands, keeping Crystal's control flow, text, movement and flags.
Labels from other files (shared text, std scripts) are copied in under the
map's prefix, except std scripts, which live once in
data/scripts/crystal_std_scripts.inc.

Anything without an equivalent yet is kept as an "@ TODO" comment with the
original Crystal line, and listed in the map's report.
"""
import os
import re
from collections import OrderedDict

from gen_flags import engine_flag as _engine_flag, wram_var, WRAM_VARS  # noqa: E402

# Crystal engine flags the radio code in src/radio.c already keeps under another
# name (both are daily flags, as in Crystal).
ENGINE_FLAG_ALIASES = {'ENGINE_BUENAS_PASSWORD': 'FLAG_BUENAS_PASSWORD_SET',
                       'ENGINE_BUENAS_PASSWORD_2': 'FLAG_DAILY_PLAYED_BUENAS_PASSWORD'}


def engine_flag(name):
    return ENGINE_FLAG_ALIASES.get(name) or _engine_flag(name)

# Crystal engine flags that live in the engine's own flags (so the engine clears or sets
# them): Crystal resets ENGINE_KURT_MAKING_BALLS every day (wDailyFlags1), and the day-care
# man has an egg when the engine's daycare says so.
ENGINE_FLAG_ALIASES = {'ENGINE_KURT_MAKING_BALLS': 'FLAG_DAILY_KURT_MAKING_BALLS',
                       'ENGINE_DAY_CARE_MAN_HAS_EGG': 'FLAG_PENDING_DAYCARE_EGG'}
_gen_engine_flag = engine_flag


def engine_flag(name):  # noqa: F811
    return ENGINE_FLAG_ALIASES.get(name) or _gen_engine_flag(name)


# ---------------------------------------------------------------------------
# Crystal source index

LABEL_RE = re.compile(r'^([A-Za-z_]\w*)::?')
LOCAL_RE = re.compile(r'^\.(\w+):?')


def strip_comment(line):
    out, q = [], False
    for ch in line:
        if ch == '"':
            q = not q
        if ch == ';' and not q:
            break
        out.append(ch)
    return ''.join(out).strip()


def split_args(s):
    out, cur, q = [], [], False
    for ch in s:
        if ch == '"':
            q = not q
        if ch == ',' and not q:
            out.append(''.join(cur).strip())
            cur = []
        else:
            cur.append(ch)
    if cur or out:
        out.append(''.join(cur).strip())
    return out


def expand_ugdoors(lines):
    """Goldenrod Underground's switch-room doors are written with assembler loops
    (`ugdoor_def`, `for n, 1, ugdoor_n + 1` ... `endr`, `changeugdoor n, OPEN`).
    Unroll them into plain labels and changeblock commands."""
    if not any(l.lstrip().startswith('ugdoor_def') for l in lines):
        return lines
    doors, out, body, in_macro = [], [], None, False
    for raw in lines:
        c = strip_comment(raw)
        if c.startswith('MACRO'):
            in_macro = True
        if in_macro:
            in_macro = c != 'ENDM'
            continue
        if c.startswith('ugdoor_def'):
            v = [x.strip() for x in c[len('ugdoor_def'):].split(',')]
            doors.append([v[i:i + 4] for i in range(0, len(v), 4)])
            continue
        if re.fullmatch(r'for n, 1, ugdoor_n \+ 1', c):
            body = []
            continue
        if body is not None and c == 'endr':
            for n in range(1, len(doors) + 1):
                for b in body:
                    m = re.match(r'\s*changeugdoor n, (OPEN|CLOSED)', b)
                    if m:
                        for x, y, closed, opened in doors[n - 1]:
                            out.append(f'\tchangeblock {x}, {y}, {opened if m.group(1) == "OPEN" else closed}\n')
                    else:
                        b = b.replace('{d:n}', str(n))
                        # rgbds local labels in a loop have no colon
                        if re.fullmatch(r'\.\w+\s*', b):
                            b = b.rstrip() + ':\n'
                        out.append(b)
            body = None
            continue
        (out if body is None else body).append(raw)
    return out


class Source:
    """Every label block in pokecrystal's script, text and map files."""

    DIRS = ('maps', 'engine/events', 'data/text', 'data/phone', 'data/maps', 'engine/phone', 'home',
            'data/battle_tower', 'mobile')

    def scene_maps(self):
        """Map constants that have a scene variable (data/maps/scenes.asm)."""
        if not hasattr(self, '_scene_maps'):
            text = open(os.path.join(self.root, 'data/maps/scenes.asm')).read()
            self._scene_maps = set(re.findall(r'^\s*scene_var\s+(\w+)', text, re.M))
        return self._scene_maps

    def __init__(self, root):
        self.root = root
        self.blocks = OrderedDict()   # full name -> list of instruction strings
        self.order = {}               # full name -> (file, index)
        self.files = {}               # file -> [full names in order]
        self.consts = {}
        self.load_constants()
        for d in self.DIRS:
            for dp, _, fs in os.walk(os.path.join(root, d)):
                for f in sorted(fs):
                    if f.endswith('.asm'):
                        self._load(os.path.join(dp, f))

    def _load(self, path):
        rel = os.path.relpath(path, self.root)
        names = self.files.setdefault(rel, [])
        parent = cur = None
        au = None  # inside `if DEF(_CRYSTAL_AU)`: 'au' branch (skipped) or 'else' branch (kept)
        for raw in expand_ugdoors(open(path, errors='ignore').read().splitlines(True)):
            c = strip_comment(raw)
            if re.fullmatch(r'if\s+DEF\(_CRYSTAL_AU\)', c):
                au = 'au'
                continue
            if au and c in ('else', 'endc'):
                au = 'else' if c == 'else' else None
                continue
            if au == 'au':
                continue  # the Australian release's lines; this port follows the international one
            m = re.match(r'\s*DEF\s+(\w+)\s+EQU\s+(.+)', raw)
            if m:
                self.consts[m.group(1)] = strip_comment(m.group(2))
                continue
            m = LABEL_RE.match(raw)
            if m:
                parent = cur = m.group(1)
            else:
                m = LOCAL_RE.match(raw)
                if m and parent:
                    cur = f'{parent}.{m.group(1)}'
                else:
                    m = None
            if m:
                if cur in self.blocks and self.order[cur][0] != rel:
                    cur = cur + '@' + rel   # duplicate global label in another file
                self.blocks[cur] = []
                self.order[cur] = (rel, len(names))
                names.append(cur)
                rest = strip_comment(raw[m.end():])
                if rest:
                    self.blocks[cur].append(rest)
                continue
            if cur is None:
                continue
            s = strip_comment(raw)
            if s:
                self.blocks[cur].append(s)

    def load_constants(self):
        """Values of Crystal's const_def/const tables (constants/*.asm)."""
        self.cvalues = {'NUM_TMS': 50, 'NUM_HMS': 7}
        fixed = dict(self.cvalues)
        d = os.path.join(self.root, 'constants')
        for f in sorted(os.listdir(d)):
            if not f.endswith('.asm'):
                continue
            val, step = 0, 1
            for raw in open(os.path.join(d, f), errors='ignore'):
                line = strip_comment(raw)
                m = re.match(r'const_def\s*(-?\$?\w+)?\s*(?:,\s*(-?\d+))?$', line)
                if m:
                    val = parse_int(m.group(1)) if m.group(1) else 0
                    step = int(m.group(2)) if m.group(2) else 1
                    continue
                m = re.match(r'const\s+(\w+)$', line)
                if m:
                    self.cvalues[m.group(1)] = val
                    val += step
                    continue
                m = re.match(r'const_skip\s*(\d*)$', line)
                if m:
                    val += step * (int(m.group(1)) if m.group(1) else 1)
                    continue
                m = re.match(r'DEF\s+(\w+)\s+EQU\s+(.+)$', line)
                if m:
                    e = re.sub(r'\$([0-9A-Fa-f]+)', lambda mm: str(int(mm.group(1), 16)), m.group(2))
                    e = re.sub(r'[A-Za-z_]\w*', lambda mm: str(val) if mm.group(0) == 'const_value'
                               else str(self.cvalues.get(mm.group(0), mm.group(0))), e)
                    if re.fullmatch(r'[0-9()<>+*|&\s-]+', e):
                        try:
                            self.cvalues[m.group(1)] = eval(e)
                        except Exception:
                            pass

    def resolve(self, name, parent, rel):  # noqa: E301
        """Full name for a reference written as `name` inside `parent`."""
        if name.startswith('.'):
            top = parent.split('.')[0]
            return f'{top}{name}'
        dup = f'{name}@{rel}'
        return dup if dup in self.blocks else name

    def next_block(self, full):
        rel, i = self.order[full]
        names = self.files[rel]
        return names[i + 1] if i + 1 < len(names) else None

    def file_of(self, full):
        return self.order[full][0] if full in self.order else None


SPECIES_ALIASES = {'FARFETCH_D': 'FARFETCHD', 'MR__MIME': 'MR_MIME', 'NIDORAN_F': 'NIDORAN_F', 'NIDORAN_M': 'NIDORAN_M'}


def species(name):
    return 'SPECIES_' + SPECIES_ALIASES.get(name, name)


def parse_int(v):
    v = v.strip()
    neg = v.startswith('-')
    v = v.lstrip('-')
    n = int(v[1:], 16) if v.startswith('$') else int(v, 0)
    return -n if neg else n


def parse(instr):
    parts = instr.split(None, 1)
    return parts[0], (split_args(parts[1]) if len(parts) > 1 else [])


# ---------------------------------------------------------------------------
# Tables

TEXT_CMDS = {'text', 'text_start', 'line', 'cont', 'para', 'next', 'done', 'prompt', 'text_end', 'text_ram',
             'text_decimal', 'text_far', 'text_promptbutton', 'text_asm', 'text_low', 'text_scroll',
             'sound_dex_fanfare_50_79', 'sound_item', 'sound_caught_mon', 'text_pause', 'text_dots',
             'text_linkpromptbutton', 'text_today', 'text_buffer', 'text_bcd', 'text_move', 'page'}
MOVEMENT_CMDS = {'step', 'slow_step', 'big_step', 'jump_step', 'fast_jump_step', 'slow_jump_step', 'turn_head',
                 'turn_step', 'slide_step', 'fix_facing', 'remove_fixed_facing', 'set_sliding', 'remove_sliding',
                 'hide_object', 'show_object', 'step_sleep', 'step_end', 'step_bump', 'teleport_from',
                 'teleport_to', 'skyfall', 'skyfall_top', 'step_dig', 'step_loop', 'turn_waterfall',
                 'tree_shake', 'rock_smash', 'return_dig', 'hide_emote', 'show_emote', 'step_wait_end',
                 'half_step', 'fish_got_bite', 'fish_cast_rod', 'remove_object', 'step_shake', 'bounce',
                 'slow_slide_step', 'fast_slide_step', 'movement_43', 'step_stop'}

DIRS = {'UP': 'up', 'DOWN': 'down', 'LEFT': 'left', 'RIGHT': 'right'}
EMERALD_DIR = {'UP': 'DIR_NORTH', 'DOWN': 'DIR_SOUTH', 'LEFT': 'DIR_WEST', 'RIGHT': 'DIR_EAST'}
CRYSTAL_DIR_VALUE = {'DOWN': 0, 'UP': 1, 'LEFT': 2, 'RIGHT': 3}
STRING_BUFFERS = {'STRING_BUFFER_3': '0', 'STRING_BUFFER_4': '1', 'STRING_BUFFER_5': '2'}  # STR_VAR_1..3
TEXT_RAM = {'wStringBuffer3': '{STR_VAR_1}', 'wStringBuffer4': '{STR_VAR_2}', 'wStringBuffer5': '{STR_VAR_3}',
            'wPlayerName': '{PLAYER}', 'wRivalName': '{RIVAL}',
            'wcd49': '{STR_VAR_1}',  # Battle Tower room menu: the uber's name
            'wStringBuffer2': '{STR_VAR_3}'}
TIMES = {'MORN': 'TIME_MORNING', 'DAY': 'TIME_DAY', 'NITE': 'TIME_NIGHT'}
WEEKDAYS = {'SUNDAY': 0, 'MONDAY': 1, 'TUESDAY': 2, 'WEDNESDAY': 3, 'THURSDAY': 4, 'FRIDAY': 5, 'SATURDAY': 6}
MONEY = {'HAVE_MORE': 'TRUE', 'HAVE_AMOUNT': 'TRUE', 'HAVE_LESS': 'FALSE'}

# Sound effects: Emerald playse, or a fanfare (played with playfanfare/waitfanfare)
SFX = {
    'SFX_ENTER_DOOR': 'SE_DOOR', 'SFX_EXIT_BUILDING': 'SE_EXIT', 'SFX_WARP_FROM': 'SE_WARP_OUT',
    'SFX_WARP_TO': 'SE_WARP_IN', 'SFX_TRANSACTION': 'SE_SHOP', 'SFX_TINGLE': 'SE_M_HEAL_BELL',
    'SFX_KINESIS': 'SE_M_TELEPORT', 'SFX_READ_TEXT_2': 'SE_SELECT', 'SFX_READ_TEXT': 'SE_SELECT',
    'SFX_BOOT_PC': 'SE_PC_ON', 'SFX_SHUT_DOWN_PC': 'SE_PC_OFF', 'SFX_CHOOSE_PC_OPTION': 'SE_PC_LOGIN',
    'SFX_FULL_HEAL': 'SE_USE_ITEM', 'SFX_POTION': 'SE_USE_ITEM', 'SFX_SAVE': 'SE_SAVE', 'SFX_PUSH_BUTTON': 'SE_SELECT',
    'SFX_STRENGTH': 'SE_M_STRENGTH', 'SFX_EMBER': 'SE_M_EMBER', 'SFX_THUNDER': 'SE_THUNDER',
    'SFX_EGG_HATCH': 'SE_EGG_HATCH', 'SFX_BUMP': 'SE_WALL_HIT', 'SFX_JUMP_OVER_LEDGE': 'SE_LEDGE',
    'SFX_ELEVATOR_END': 'SE_DING_DONG', 'SFX_ELEVATOR': 'SE_ELEVATOR', 'SFX_DEX_FANFARE_50_79': 'SE_SUCCESS',
    'SFX_BALL_POOF': 'SE_BALL_OPEN', 'SFX_GRASS_RUSTLE': 'SE_SELECT', 'SFX_MENU': 'SE_SELECT',
    'SFX_PLACE_PUZZLE_PIECE_DOWN': 'SE_SELECT', 'SFX_ENTER_DOOR_2': 'SE_DOOR', 'SFX_TRAIN_ARRIVED': 'SE_DING_DONG',
    'SFX_FLY': 'SE_M_FLY', 'SFX_SURF': 'SE_M_SURF', 'SFX_ESCAPE_ROPE': 'SE_WARP_IN', 'SFX_WRONG': 'SE_FAILURE',
    'SFX_CALL': 'SE_PHONE_CALL', 'SFX_HANG_UP': 'SE_PHONE_CLICK', 'SFX_TWINKLE': 'SE_M_MORNING_SUN',
}
FANFARES = {
    'SFX_GET_BADGE': 'MUS_OBTAIN_BADGE', 'SFX_ITEM': 'MUS_OBTAIN_ITEM', 'SFX_KEY_ITEM': 'MUS_OBTAIN_ITEM',
    'SFX_GET_TM': 'MUS_OBTAIN_TMHM', 'SFX_GET_EGG': 'MUS_OBTAIN_EGG', 'SFX_CAUGHT_MON': 'MUS_CAUGHT',
    'SFX_LEVEL_UP': 'MUS_LEVEL_UP', 'SFX_REGISTER_PHONE_NUMBER': 'MUS_REGISTER_PHONE',
    'SFX_DEX_FANFARE_230_PLUS': 'MUS_OBTAIN_ITEM', 'SFX_DEX_FANFARE_80_109': 'MUS_OBTAIN_ITEM',
}
SCRIPT_MUSIC = {
    'MUSIC_RIVAL_ENCOUNTER': 'MUS_ENCOUNTER_RIVAL', 'MUSIC_RIVAL_AFTER': 'MUS_RIVAL_EXIT',
    'MUSIC_HEAL': 'MUS_HEAL', 'MUSIC_NONE': 'MUS_NONE', 'MUSIC_ROCKET_ENCOUNTER': 'MUS_ENCOUNTER_ROCKET',
    'MUSIC_SAGE_ENCOUNTER': 'MUS_ENCOUNTER_SAGE', 'MUSIC_KIMONO_ENCOUNTER': 'MUS_ENCOUNTER_KIMONO',
    'MUSIC_OFFICER_ENCOUNTER': 'MUS_ENCOUNTER_OFFICER', 'MUSIC_BEAUTY_ENCOUNTER': 'MUS_ENCOUNTER_FEMALE',
    'MUSIC_LASS_ENCOUNTER': 'MUS_ENCOUNTER_LASS', 'MUSIC_HIKER_ENCOUNTER': 'MUS_ENCOUNTER_MALE',
    'MUSIC_YOUNGSTER_ENCOUNTER': 'MUS_ENCOUNTER_MALE', 'MUSIC_SHOW_ME_AROUND': 'MUS_FOLLOW_ME',
    'MUSIC_PROF_OAK': 'MUS_OAKS_THEME', 'MUSIC_MOM': 'MUS_MOMS_THEME', 'MUSIC_RUINS_OF_ALPH_RADIO': 'MUS_UNOWN_RADIO',
    'MUSIC_HALL_OF_FAME': 'MUS_HALL_OF_FAME_ROOM', 'MUSIC_POKEMON_MARCH': 'MUS_POKEMON_MARCH',
    'MUSIC_POKEMON_LULLABY': 'MUS_POKEMON_LULLABY', 'MUSIC_BUENAS_PASSWORD': 'MUS_BUENAS_THEME',
    'MUSIC_ROCKET_OVERTURE': 'MUS_ROCKET_TAKEOVER', 'MUSIC_DANCING_HALL': 'MUS_ENCOUNTER_KIMONO',
    'MUSIC_BICYCLE': 'MUS_CYCLING', 'MUSIC_SURF': 'MUS_SURF',
    'MUSIC_MYSTICALMAN_ENCOUNTER': 'MUS_ENCOUNTER_MYSTICALMAN', 'MUSIC_CLAIR': 'MUS_CLAIR',
    'MUSIC_JOHTO_TRAINER_BATTLE': 'MUS_VS_JOHTO_TRAINER',
    'MUSIC_POKEMON_TALK': 'MUS_OAKS_LAB',   # what the Pokégear plays for Oak's Pokémon Talk
}
# Crystal special -> list of Emerald lines (None: no equivalent yet)
SPECIALS = {
    'HealParty': ['special HealPlayerParty'],
    'RestartMapMusic': ['fadedefaultbgm'],
    'FadeOutMusic': ['fadeoutbgm 0'],
    'FadeOutToWhite': ['fadescreen FADE_TO_WHITE'],
    'FadeInFromWhite': ['fadescreen FADE_FROM_WHITE'],
    'FadeBlackQuickly': ['fadescreen FADE_TO_BLACK'],
    'FadeInQuickly': ['fadescreen FADE_FROM_BLACK'],
    'FadeOutPalettes': ['fadescreen FADE_TO_BLACK'],
    'FadeInPalettes': ['fadescreen FADE_FROM_BLACK'],
    'PlaceMoneyTopRight': ['showmoneybox 0, 0, 0'],
    'UpdatePlayerSprite': [], 'SetPlayerPalette': [], 'ReloadSpritesNoPalettes': [],
    'RefreshSprites': [], 'StopMusic': ['fadeoutbgm 0'],
    'PlayMapMusic': ['fadedefaultbgm'], 'PlayMapMusicBike': ['fadedefaultbgm'],
    'InitRoamMons': ['special InitRoamer'],
    'PlaySlowCry': ['waitmoncry'],
    'TryQuickSave': ['setvar VAR_RESULT, TRUE'],
    'LoadUsedSpritesGFX': ['special Crystal_LoadUsedSpritesGFX'],
    # The GBA clock runs from the cartridge RTC, so there is no day or DST to set by hand.
    'SetDayOfWeek': [],
    'InitialSetDSTFlag': ['message Crystal_Text_DSTOn', 'waitmessage'],
    'InitialClearDSTFlag': ['message Crystal_Text_DSTOff', 'waitmessage'],
    'FadeOutToBlack': ['fadescreen FADE_TO_BLACK'], 'FadeInFromBlack': ['fadescreen FADE_FROM_BLACK'],
    'UpdateSprites': [], 'ClearBGPalettes': [],
    # Bug-Catching Contest: wrappers around the engine's contest (src/crystal_bug_contest_bridge.c)
    'CheckFirstMonIsEgg': ['specialvar VAR_RESULT, Crystal_CheckFirstMonIsEgg'],
    'ContestDropOffMons': ['specialvar VAR_RESULT, Crystal_ContestDropOffMons'],
    'GiveParkBalls': ['special Crystal_GiveParkBalls'],
    'SelectRandomBugContestContestants': ['special Crystal_SelectRandomBugContestContestants'],
    'BugContestJudging': ['call Crystal_EventScript_BugContestJudging'],
    'ContestReturnMons': ['special Crystal_ContestReturnMons'],
    'CheckPartyFullAfterContest': ['specialvar VAR_RESULT, Crystal_CheckPartyFullAfterContest'],
    # Party-menu specials (data/scripts/crystal_script_support.inc, src/crystal_script_specials.c)
    'BillsGrandfather': ['call Crystal_EventScript_BillsGrandfather'],
    'DaisysGrooming': ['call Crystal_EventScript_DaisysGrooming'],
    'PlayCurMonCry': ['special Crystal_PlayCurMonCry', 'waitmoncry'],
    'NameRater': ['call Crystal_EventScript_NameRater'],
    'MonCheck': ['specialvar VAR_RESULT, Crystal_MonCheck'],
    'BeastsCheck': ['specialvar VAR_RESULT, Crystal_BeastsCheck'],
    'GetFirstPokemonHappiness': ['specialvar VAR_RESULT, Crystal_GetFirstPokemonHappiness'],
    # Events a Crystal guide sends the player to (data/scripts/crystal_script_support.inc,
    # src/crystal_script_specials.c, and the engine's own early-game specials)
    'OlderHaircutBrother': ['call Crystal_EventScript_OlderHaircut'],
    'YoungerHaircutBrother': ['call Crystal_EventScript_YoungerHaircut'],
    'GiveShuckle': ['specialvar VAR_RESULT, Crystal_GiveShuckle'],
    'ReturnShuckie': ['call Crystal_EventScript_ReturnShuckie'],
    'FindPartyMonThatSpecies': ['specialvar VAR_RESULT, Crystal_FindPartyMonThatSpecies'],
    'FindPartyMonThatSpeciesYourTrainerID': ['specialvar VAR_RESULT, Crystal_FindPartyMonThatSpeciesYourTrainerID'],
    'CheckMagikarpLength': ['call Crystal_EventScript_CheckMagikarpLength'],
    'MagikarpHouseSign': ['call Crystal_EventScript_MagikarpHouseSign'],
    'GiveDratini': ['special Crystal_GiveDratiniMoves'],
    # Emerald's Move Deleter, whole (the room's only person is object 1 in both games)
    'MoveDeletion': ['goto LilycoveCity_MoveDeletersHouse_EventScript_MoveDeleter'],
    # the engine's Bank of Mom menu; it ends the conversation itself
    'BankOfMom': ['call NewBarkTown_PlayersHouse_1F_EventScript_MomBank', 'closemessage', 'releaseall', 'end'],
    'NameRival': ['fadescreen FADE_TO_BLACK', 'special SetRivalNickname', 'waitstate'],
    # Crystal's trainer rankings are stubbed out: nothing to do
    'StubbedTrainerRankings_Healings': [],
    # The engine's Pokédex rating (Prof. Oak's PC) and diploma. There is no Game Boy
    # Printer, so printing the diploma shows it again.
    'ProfOaksPCBoot': ['call PokedexRating_EventScript_RatePokedex'],
    'Diploma': ['special Crystal_ShowDiploma', 'waitstate'],
    'PrintDiploma': ['special Crystal_ShowDiploma', 'waitstate'],
    # Battle Tower (src/crystal_battle_tower.c, data/scripts/crystal_battle_tower.inc)
    'BattleTowerAction': ['specialvar VAR_RESULT, Crystal_BattleTowerAction'],
    'CheckForBattleTowerRules': ['call Crystal_EventScript_CheckForBattleTowerRules'],
    'BattleTowerRoomMenu': ['call Crystal_EventScript_BattleTowerRoomMenu'],
    'Menu_ChallengeExplanationCancel': ['call Crystal_EventScript_ChallengeExplanationCancel'],
    'LoadOpponentTrainerAndPokemonWithOTSprite': ['special Crystal_LoadBattleTowerOpponent'],
    'BattleTowerBattle': ['call Crystal_EventScript_BattleTowerBattle'],
    'BattleTowerFade': ['fadescreen FADE_TO_WHITE'],
    'LoadMapPalettes': [],
    'AskRememberPassword': ['call Crystal_EventScript_AskRememberPassword'],
    'BuenasPassword': ['call Crystal_EventScript_BuenasPassword'],
    'BuenaPrize': ['call Crystal_EventScript_BuenaPrize'],
    # Gold/Silver leftover: Crystal always runs on a Game Boy Color (GBCHECK_CGB)
    'GameboyCheck': ['setvar VAR_RESULT, 2'],
    # Carrie (Goldenrod Dept Store 5F) adds MYSTERY GIFT to the main menu
    'UnlockMysteryGift': ['setflag FLAG_SYS_MYSTERY_GIFT_ENABLE'],
    # the bedroom PC: item storage, mailbox, decorations (Emerald's BedroomPC)
    'PlayersHousePC': ['call Crystal_EventScript_PlayersHousePC'],
    # the player's room decorations (src/crystal_decorations.c)
    'ToggleDecorationsVisibility': ['special Crystal_ToggleDecorationsVisibility'],
    'ToggleMaptileDecorations': ['call Crystal_EventScript_ToggleMaptileDecorations'],
    # Only the Battle Tower's "save and end the session" resets the game in Crystal.
    'Reset': ['special Crystal_BattleTowerSaveAndReset'],
    # Kurt: the engine's Apricorn menu (src/apricorn_menu.c); VAR_RESULT = the Apricorn given, or 0
    'SelectApricornForKurt': ['call Crystal_EventScript_SelectApricornForKurt'],
    # Ruins of Alph (src/crystal_ruins_of_alph.c, src/ruins_of_alph_puzzle.c)
    'UnownPuzzle': ['special Crystal_UnownPuzzle', 'waitstate'],
    'DisplayUnownWords': ['call Crystal_EventScript_DisplayUnownWords'],
    'HoOhChamber': ['special Crystal_HoOhChamber'],
    'OmanyteChamber': ['special Crystal_OmanyteChamber'],
    # Crystal prints the Unown with the Game Boy Printer, which the GBA has no equivalent for.
    'UnownPrinter': [],
    # Game corners (src/crystal_game_corner.c, data/scripts/crystal_game_corner.inc)
    'DisplayCoinCaseBalance': ['special Crystal_DisplayCoinCaseBalance'],
    'DisplayMoneyAndCoinBalance': ['special Crystal_DisplayMoneyAndCoinBalance'],
    'SlotMachine': ['call Crystal_EventScript_SlotMachine'],
    'CardFlip': ['call Crystal_EventScript_CardFlip'],
    # givemon registers the prize Pokémon as seen and caught; Crystal also opens its
    # Pokédex page, which this engine only has inside battles.
    'GameCornerPrizeMonCheckDex': [],
    # Lucky Number Show: the engine's lottery (src/lottery_corner.c) keeps Crystal's weekly
    # number and resets the weekly prize flag itself whenever the number is read.
    'CheckLuckyNumberShowFlag': ['setvar VAR_RESULT, FALSE'],
    'ResetLuckyNumberShowFlag': [],
    'PrintTodaysLuckyNumber': ['special RetrieveLotteryNumber', 'special BufferLottoTicketNumber'],
    'CheckForLuckyNumberWinners': ['call Crystal_EventScript_CheckForLuckyNumberWinners'],
    # Goldenrod's move tutor: the engine's party menu teaches the move.
    'MoveTutor': ['call Crystal_EventScript_MoveTutor'],
    # Vermilion's Snorlax wakes to the Pokégear's Poké Flute channel (src/crystal_script_specials.c)
    'SnorlaxAwake': ['specialvar VAR_RESULT, Crystal_SnorlaxAwake'],
    # The Magnet Train ride: a fade (Crystal plays its train animation here), then
    # `warpcheck` takes the player through the warp they stand on.
    'MagnetTrain': ['call Crystal_EventScript_MagnetTrain'],
    # A radio on a shelf: the station in VAR_RESULT plays in the message box until A or B.
    'MapRadio': ['call Crystal_EventScript_MapRadio'],
    # Cianwood's photographer, Cianwood's seer and the Ilex Forest shrine (src/crystal_events.c)
    'PhotoStudio': ['call Crystal_EventScript_PhotoStudio'],
    'PokeSeer': ['call Crystal_EventScript_PokeSeer'],
    'CelebiShrineEvent': ['call Crystal_EventScript_CelebiShrineEvent'],
    'CheckCaughtCelebi': ['specialvar VAR_RESULT, Crystal_CheckCaughtCelebi'],
    # The Trainer House's Mystery Gift opponent: there is no Mystery Gift, so it is always Cal.
    'TrainerHouse': ['setvar VAR_RESULT, FALSE'],
}
# Specials whose script helper leaves a result in VAR_RESULT
SPECIAL_RESULTS = {'BugContestJudging', 'BillsGrandfather', 'DaisysGrooming',
                   'CheckForBattleTowerRules', 'BattleTowerRoomMenu', 'Menu_ChallengeExplanationCancel',
                   'BattleTowerBattle', 'AskRememberPassword', 'BuenasPassword', 'BuenaPrize', 'PlayersHousePC'}
# Specials above whose VAR_RESULT is an item id (ifequal compares it with Crystal item names).
ITEM_RESULT_SPECIALS = {'SelectApricornForKurt'}
# Crystal variables that hold an item quantity -> the engine variable that holds it.
ITEM_QTY_VARS = {'VAR_KURT_APRICORNS': 'VAR_KURT_GIVEN_APRICORN_QTY'}
# Specials above whose result is left in VAR_RESULT by a support script.
SPECIALS_RESULT = {'TrainerHouse', 'CheckForLuckyNumberWinners', 'MoveTutor', 'OlderHaircutBrother', 'YoungerHaircutBrother',
                   'ReturnShuckie', 'CheckMagikarpLength'}
# Crystal engine flags the converted scripts share with engine code under another name.
ENGINE_FLAG_ALIASES = {'ENGINE_LUCKY_NUMBER_SHOW': 'FLAG_CRYSTAL_WEEKLY_LOTTERY_CLAIMED'}


def script_engine_flag(name):
    return ENGINE_FLAG_ALIASES.get(name) or engine_flag(name)


# Crystal common texts used by the hand-written support scripts: label -> Crystal label.
SUPPORT_TEXTS = {'Crystal_Text_NoCoins': '_NoCoinsText', 'Crystal_Text_NoCoinCase': '_NoCoinCaseText',
                 'Crystal_Text_LuckyNumberMatchParty': '_LuckyNumberMatchPartyText',
                 'Crystal_Text_LuckyNumberMatchPC': '_LuckyNumberMatchPCText'}
# text_ram buffers that hold something else in one particular Crystal text.
TEXT_RAM_LOCAL = {'_LuckyNumberMatchPartyText': {'wStringBuffer1': '{STR_VAR_1}'},
                  '_LuckyNumberMatchPCText': {'wStringBuffer1': '{STR_VAR_1}'},
                  # Time Capsule rejections: the Pokémon's name, then the move's name
                  'Text_RejectNewMon': {'wStringBuffer1': '{STR_VAR_1}'},
                  'Text_RejectMonWithNewMove': {'wStringBuffer1': '{STR_VAR_1}', 'wStringBuffer2': '{STR_VAR_2}'},
                  'Text_RejectMonWithMail': {'wStringBuffer1': '{STR_VAR_1}'}}
# Text labels whose Crystal text is generated at build time (build_text.py), not stored
# in the repository: name -> (kind, a, b). 'tr': Translator text block a;
# 'map': text label b of Crystal map a; 'std': text label b of Crystal's std scripts.
EXTERNAL_TEXT = True
# Crystal variable sprites that change during the story -> Emerald's spare variable-graphics slots
# (B, C and D are not used by any other script).
VAR_SPRITES = {'SPRITE_AZALEA_ROCKET': 'VAR_OBJ_GFX_ID_B', 'SPRITE_OLIVINE_RIVAL': 'VAR_OBJ_GFX_ID_C',
               'SPRITE_WEIRD_TREE': 'VAR_OBJ_GFX_ID_D',
               # the player's room decorations (Crystal_ToggleDecorationsVisibility)
               'SPRITE_CONSOLE': 'VAR_OBJ_GFX_ID_6', 'SPRITE_DOLL_1': 'VAR_OBJ_GFX_ID_7',
               'SPRITE_DOLL_2': 'VAR_OBJ_GFX_ID_8', 'SPRITE_BIG_DOLL': 'VAR_OBJ_GFX_ID_9',
               # Fuchsia Gym's disguised trainers (2, 4, 5 and A are only used by Hoenn's
               # contest hall and Battle Frontier, which the Crystal port does not reach)
               'SPRITE_FUCHSIA_GYM_1': 'VAR_OBJ_GFX_ID_2', 'SPRITE_FUCHSIA_GYM_2': 'VAR_OBJ_GFX_ID_4',
               'SPRITE_FUCHSIA_GYM_3': 'VAR_OBJ_GFX_ID_5', 'SPRITE_FUCHSIA_GYM_4': 'VAR_OBJ_GFX_ID_A'}
SPRITE_GFX = None  # set by convert_maps.py: SPRITE_x -> OBJ_EVENT_GFX_y
TEXT_REGISTRY = OrderedDict()
TEXT_REGISTRY.update((k, ('tr', v, '')) for k, v in SUPPORT_TEXTS.items())
# Crystal static menus (loadmenu + verticalmenu): name -> (menu header label, item count).
# convert_maps.py writes them into the engine's multichoice table; build_text.py writes the
# item strings at build time.
MENUS = OrderedDict()


def menu_item_text(src, s):
    """A static menu item with its number fields ({4d:CONST}, prices) filled in, or None."""
    def field(m):
        v = src.consts.get(m.group(2), m.group(2))
        if not str(v).strip().isdigit():
            raise ValueError(m.group(2))
        return str(int(v)).rjust(int(m.group(1) or 0))
    try:
        return re.sub(r'\{(\d*)d:(\w+)\}', field, s) if '{' not in re.sub(r'\{\d*d:\w+\}', '', s) else None
    except ValueError:
        return None


def text_asm(name, t):
    """An Emerald text label for string t."""
    parts = [p for p in re.split(r'(?<=\\n|\\l|\\p)', t) if p != ''] or ['']
    parts[-1] += '$'
    return [f'{name}::'] + [f'\t.string "{p}"' for p in parts]


# Crystal special phone calls the engine already has as forced calls.
FORCED_CALLS = {'SPECIALCALL_ROBBED': 'FLAG_FORCED_CALL_ELM_STOLEN_MON',
                'SPECIALCALL_ASSISTANT': 'FLAG_FORCED_CALL_ELM_AIDE_IN_VIOLET',
                'SPECIALCALL_BIKESHOP': 'FLAG_FORCED_CALL_BIKE_SHOP',
                'SPECIALCALL_SSTICKET': 'FLAG_FORCED_CALL_ELM_SS_TICKET',
                'SPECIALCALL_MASTERBALL': 'FLAG_FORCED_CALL_ELM_MASTER_BALL',
                'SPECIALCALL_WORRIED': 'FLAG_FORCED_CALL_MOM_WORRIED',
                'SPECIALCALL_WEIRDBROADCAST': 'FLAG_FORCED_CALL_ELM_ROCKETS'}
_HEAL = None


def heal_locations():
    """HEAL_LOCATION_* constants of the engine (run from the repository root)."""
    global _HEAL
    if _HEAL is None:
        path = 'include/constants/heal_locations.h'
        _HEAL = set(re.findall(r'#define\s+(HEAL_LOCATION_\w+)', open(path).read())) if os.path.exists(path) else set()
    return _HEAL


# Crystal phone contacts that this engine has a phone card flag for.
PHONE_CARDS = {'PHONE_MOM': 'FLAG_PHONE_CARD_MOM', 'PHONE_ELM': 'FLAG_PHONE_CARD_ELM',
               'PHONE_BILL': 'FLAG_PHONE_CARD_BILL'}
# Specials for link/mobile features Crystal has and this engine does differently.
LINK_SPECIALS = {'WaitForOtherPlayerToExit', 'CloseLink', 'WaitForLinkedFriend', 'CheckMobileAdapterStatusSpecial',
                 'CheckLinkTimeout_Receptionist', 'CheckBothSelectedSameRoom', 'Function101220', 'Function1011f1',
                 'FailedLinkToPast', 'AskMobileOrCable', 'SetBitsForTimeCapsuleRequest',
                 'SetBitsForLinkTradeRequest', 'SetBitsForBattleRequest', 'Mobile_SelectThreeMons',
                 'GetMysteryGiftItem', 'Function103780', 'EnterTimeCapsule', 'DisplayLinkRecord',
                 'CheckTimeCapsuleCompatibility', 'CheckMysteryGift', 'TradeCenter', 'Colosseum',
                 'BattleTowerMobileError'}

# Crystal events this engine already tracks another way: event -> (var, value)
VAR_ALIASES = {
    'EVENT_GOT_CHIKORITA_FROM_ELM': ('VAR_STARTER_MON', 0),
    'EVENT_GOT_TOTODILE_FROM_ELM': ('VAR_STARTER_MON', 1),
    'EVENT_GOT_CYNDAQUIL_FROM_ELM': ('VAR_STARTER_MON', 2),
}

TERMINATORS = {'end', 'endall', 'endcallback', 'sjump', 'farsjump', 'jumptext', 'farjumptext',
               'jumptextfaceplayer', 'jumpstd', 'return', 'sdefer_end', 'jumpopenedtext', 'warpcheck_end',
               'describedecoration', 'conditional_event'}


class Ctx:
    """Where a label is used from: an entry (talk/step/scene), a call, or a map callback."""
    TOP, SUB, CALLBACK = 'top', 'sub', 'cb'
    # A map callback called from a chain of callbacks of one kind: callback
    # semantics, but it returns to the chain instead of ending the script.
    CALLBACK_SUB = 'cbsub'


class Translator:
    def __init__(self, src, prefix, rel, objects=None, obj_flags=None, map_id=None, report=None,
                 flag_name=None, item_name=None, block_metatiles=None, std_prefix='Crystal_Std_',
                 standalone=False, trainer_ids=None):
        """
        src: Source; prefix: label prefix for copied labels (map name);
        rel: the Crystal file this unit comes from; objects: [object const names] in order;
        obj_flags: {local id: flag}; map_id(const) -> (MAP_id or None);
        flag_name(EVENT_x) -> FLAG_x; item_name(NAME) -> ITEM_x or None;
        block_metatiles(block, quadrant) -> (metatile id, solid) for changeblock.
        """
        self.src, self.prefix, self.rel = src, prefix, rel
        self.objects = objects or []
        self.obj_flags = obj_flags or {}
        self.map_id = map_id or (lambda c: None)
        self.report = report or (lambda sec, line: None)
        self.flag_name = flag_name or (lambda e: 'FLAG_' + e[len('EVENT_'):])
        self.item_name = item_name or (lambda n: 'ITEM_' + n)
        self.block_metatiles = block_metatiles
        self.std_prefix = std_prefix
        self.standalone = standalone
        self.out = OrderedDict()       # emitted name -> [lines]
        self.queue = []
        self.done = set()
        self.entry_state = {}
        self.todo = 0
        self.marts = {}
        self.trainer_ids = trainer_ids or {}
        self.trainer_events = trainer_events(src, self.trainer_ids)

    # ---- naming ---------------------------------------------------------
    def label(self, full):
        base = full.split('@')[0].replace('.', '_')
        if self.standalone:
            return self.prefix + base
        if base.startswith(self.prefix):
            return base
        return f'{self.prefix}_{base}'

    def script_name(self, full, ctx):
        n = self.label(full)
        if ctx == Ctx.CALLBACK_SUB:
            return n + '_CallbackSub'
        return n + '_Call' if ctx == Ctx.SUB else n + '_Callback' if ctx == Ctx.CALLBACK else n

    def want(self, kind, full, ctx=None, state=None):
        key = (kind, full, ctx)
        if key not in self.done:
            self.done.add(key)
            self.queue.append(key)
            if state is not None:
                self.entry_state[key] = state
        if kind == 'script':
            return self.script_name(full, ctx)
        return self.label(full)

    def run(self):
        while self.queue:
            kind, full, ctx = self.queue.pop(0)
            getattr(self, 'emit_' + kind)(full, ctx)

    # ---- entry points ---------------------------------------------------
    def entry(self, crystal_label, kind):
        """kind: 'object', 'sign', 'coord', 'scene', 'callback'. Returns the Emerald label."""
        full = self.src.resolve(crystal_label, crystal_label, self.rel)
        if full not in self.src.blocks:
            return None
        if kind == 'object' and self._is_movement(full):
            return None  # Crystal points the object at movement data; talking does nothing
        ctx = {'callback': Ctx.CALLBACK, 'callback_sub': Ctx.CALLBACK_SUB}.get(kind, Ctx.TOP)
        name = self.script_name(full, ctx)
        key = ('script', full, ctx)
        if key not in self.done:
            self.done.add(key)
            self.queue.append(key)
            self.entry_state[key] = None
        self.lock_kind = getattr(self, 'lock_kind', {})
        self.lock_kind[(full, ctx)] = {'object': 'lock', 'sign': 'lockall', 'coord': 'lockall',
                                       'scene': 'lockall', 'callback': None, 'callback_sub': None}[kind]
        self.run()
        return name

    # ---- objects ----------------------------------------------------------
    def obj(self, name):
        if name == 'PLAYER':
            return 'OBJ_EVENT_ID_PLAYER'
        if name == 'LAST_TALKED':
            return 'VAR_LAST_TALKED'
        if name in self.objects:
            return str(self.objects.index(name) + 1)
        if name.isdigit():
            return str(int(name) - 1)
        return None

    def num(self, v):
        v = v.strip()
        if v in self.src.consts:
            return self.num(self.src.consts[v])
        if v.startswith('$') and re.fullmatch(r'\$[0-9A-Fa-f]+', v):
            return str(int(v[1:], 16))
        if re.search(r'[()<>+*|&-]', v):
            e = re.sub(r'\$([0-9A-Fa-f]+)', lambda m: str(int(m.group(1), 16)), v)
            e = re.sub(r'[A-Za-z_]\w*', lambda m: str(self.src.cvalues.get(m.group(0), self.src.consts.get(m.group(0), m.group(0)))), e)
            if re.fullmatch(r'[0-9()<>+*|&\s-]+', e):
                return str(eval(e))
        return v

    # ---- text -------------------------------------------------------------
    def text_string(self, full, depth=0):
        parts = []
        for ins in self.src.blocks.get(full, []):
            m = re.match(r'(text|line|cont|para|next|page)\s+"(.*)"\s*$', ins)
            if m:
                cmd, s = m.groups()
                s = re.sub(r'\{d:(\w+)\}', lambda mm: str(self.src.cvalues.get(mm.group(1), self.num(mm.group(1)))), s)
                s = convert_chars(s)
                m_c = re.search(r'<?\w*[A-Z]_[A-Z]\w*>?', s.replace('{STR_VAR_', ''))
                if m_c:
                    self.report('Text', f'{full}: unresolved constant {m_c.group(0)}')
                parts.append({'text': '', 'line': '\\n', 'next': '\\n', 'cont': '\\l', 'para': '\\p',
                              'page': '\\p'}[cmd] + s)
                continue
            m = re.match(r'db\s+"(.*)"\s*$', ins)
            if m:
                parts.append(convert_chars(m.group(1).replace('@', '')))
                if '@' in m.group(1):
                    return ''.join(parts)
                continue
            cmd, args = parse(ins)
            if cmd in ('text', 'text_start'):
                continue
            if cmd in ('line', 'next'):
                parts.append('\\n')
            elif cmd == 'cont':
                parts.append('\\l')
            elif cmd in ('para', 'page'):
                parts.append('\\p')
            elif cmd in ('done', 'prompt', 'text_end'):
                return ''.join(parts)
            elif cmd == 'text_ram' and args and args[0] in TEXT_RAM_LOCAL.get(full, {}):
                parts.append(TEXT_RAM_LOCAL[full][args[0]])
            elif cmd == 'text_ram' and args and args[0] in TEXT_RAM:
                parts.append(TEXT_RAM[args[0]])
            elif cmd == 'text_decimal' and args and args[0] in TEXT_RAM:
                parts.append(TEXT_RAM[args[0]])
            elif cmd == 'text_far' and args and depth < 4:
                t = self.text_string(self.src.resolve(args[0], full, self.src.file_of(full)), depth + 1)
                if t is None:
                    return None
                parts.append(t)
            elif cmd in ('text_promptbutton', 'text_linkpromptbutton'):
                parts.append('\\p')
            elif cmd in ('sound_dex_fanfare_50_79', 'sound_item', 'sound_caught_mon', 'text_pause', 'text_dots'):
                continue
            else:
                return None
        return ''.join(parts)

    def static_menu(self, header):
        """A Crystal MenuHeader with a plain list of strings, as a multichoice list.
        Returns (MULTI_ constant, left, top, default index, B disabled) or None."""
        hb = self.src.blocks.get(header)
        if not hb or len(hb) < 3:
            return None
        coords = re.match(r'menu_coords\s+(\d+),\s*(\d+)', hb[1])
        data = re.match(r'dw\s+(\S+)', hb[2])
        if not coords or not data:
            return None
        md = self.src.blocks.get(self.src.resolve(data.group(1), header, self.rel))
        if not md or len(md) < 2:
            return None
        cnt = re.match(r'db\s+(\d+)', md[1])
        items = [re.match(r'db\s+"(.*)@"\s*$', x) for x in md[2:]]
        if not cnt or len(items) < int(cnt.group(1)) or not all(items[:int(cnt.group(1))]):
            return None
        n = int(cnt.group(1))
        if any(menu_item_text(self.src, m.group(1)) is None for m in items[:n]):
            return None  # fields other than plain numbers need porting by hand
        base = re.sub(r'\W', '_', header.replace('.', '_')).upper()
        name = f'MULTI_CRYSTAL_{base}'
        MENUS[name] = (header, n)
        for i in range(n):
            TEXT_REGISTRY[f'gCrystalMenu_{base}_{i}'] = ('menu', header, str(i))
        default = re.match(r'db\s+(\d+)', hb[3]) if len(hb) > 3 else None
        x, y = int(coords.group(1)), int(coords.group(2))
        # Crystal's screen is 20x18 tiles, Emerald's 30x20.
        return name, min(x * 3 // 2, 29), y, max(int(default.group(1)) - 1, 0) if default else 0, 'DISABLE_B' in md[0]

    def elevator(self, data):
        """Crystal's `elevator` (engine/events/elevator.asm) as a subroutine for this
        elevator: ask which floor ("Now on:" window, floor list), and point the
        elevator door's dynamic warp at the floor picked. VAR_RESULT is TRUE if the
        elevator moves. Returns the subroutine's label, or None."""
        db = self.src.blocks.get(data)
        floors = []
        for ins in (db or [])[1:]:
            m = re.match(r'elevfloor\s+(FLOOR_\w+),\s*(\w+),\s*(\w+)', ins)
            if m:
                mid = self.map_id(m.group(3))
                if not mid:
                    return None
                floors.append((m.group(1), int(self.num(m.group(2))), mid))
        if not floors:
            return None
        lab = self.label(data)
        base = re.sub(r'\W', '_', data).upper()
        name = f'MULTI_CRYSTAL_{base}'
        MENUS[name] = (data, len(floors))
        names = {'FLOOR_ROOF': 'ROOF'}
        for i, (fl, _, _) in enumerate(floors):
            TEXT_REGISTRY[f'gCrystalMenu_{base}_{i}'] = ('str', names.get(fl, fl[len('FLOOR_'):]), '')
        out = [f'{lab}::', '\tspecialvar VAR_RESULT, Crystal_GetElevatorOrigin']
        for i, (fl, _, mid) in enumerate(floors):
            out += [f'\tsetvar VAR_0x8006, ELEVATOR_FLOORNUM_{fl[len("FLOOR_"):].replace("ROOF", "ROOFTOP")}',
                    f'\tsetvar VAR_0x8007, {i}', f'\tcompare VAR_RESULT, {mid}', f'\tgoto_if_eq {lab}_Ask']
        out += ['\tsetvar VAR_RESULT, FALSE', '\treturn', f'{lab}_Ask:',
                '\tspecial DrawElevatorCurrentFloorWindow',
                '\tmessage Crystal_Text_AskFloorElevator', '\twaitmessage',
                # the engine's "Now on:" window is at the top right, so the floor list goes left
                f'\tmultichoicedefault 0, 0, {name}, 0, FALSE',
                '\tspecial CloseDeptStoreElevatorWindow',
                '\tcompare VAR_RESULT, VAR_0x8007', f'\tgoto_if_eq {lab}_Stay']
        for i in range(len(floors)):
            out += [f'\tcompare VAR_RESULT, {i}', f'\tgoto_if_eq {lab}_{i}']
        out += [f'{lab}_Stay:', '\tsetvar VAR_RESULT, FALSE', '\treturn']
        for i, (_, warp, mid) in enumerate(floors):
            out += [f'{lab}_{i}:', f'\tsetdynamicwarp {mid}, {warp - 1}, 0, 0',
                    '\tsetvar VAR_RESULT, TRUE', '\treturn']
        self.out[lab] = out
        return lab

    def emit_text(self, full, _ctx):
        name = self.label(full)
        if EXTERNAL_TEXT:
            # Crystal's text is not copied into the repository: build_text.py writes it
            # into data/text/crystal_text.inc from the local pokecrystal checkout.
            if self.text_string(full) is None:
                self.report('Text', f'{full}: text uses commands that need porting by hand; shows a placeholder')
            TEXT_REGISTRY[name] = ('tr', full, '')
            self.out[name] = []
            return
        t = self.text_string(full)
        if t is None:
            self.report('Text', f'{full}: text uses commands that need porting by hand; shows a placeholder')
            t = "(" + re.sub(r"[^A-Za-z0-9 ]", " ", full.split("@")[0]) + ": text not ported yet)"
        parts = [p for p in re.split(r'(?<=\\n|\\l|\\p)', t) if p != ''] or ['']
        parts[-1] += '$'
        self.out[name] = [f'{name}:'] + [f'\t.string "{p}"' for p in parts]

    def text_ref(self, name, parent):
        full = self.src.resolve(name, parent, self.src.file_of(parent))
        if full not in self.src.blocks:
            self.report('Text', f'{name}: label not found')
            return None
        return self.want('text', full)

    # ---- movement -----------------------------------------------------------
    def emit_movement(self, full, _ctx):
        name = self.label(full)
        lines = [f'{name}:']
        nxt = full
        seen = set()
        while nxt and nxt not in seen:
            seen.add(nxt)
            ended = False
            for ins in self.src.blocks.get(nxt, []):
                cmd, args = parse(ins)
                d = DIRS.get(args[0]) if args else None
                if cmd == 'step_end':
                    lines.append('\tstep_end')
                    ended = True
                    break
                elif cmd == 'step' and d:
                    lines.append(f'\twalk_{d}')
                elif cmd == 'slow_step' and d:
                    lines.append(f'\twalk_slow_{d}')
                elif cmd == 'big_step' and d:
                    lines.append(f'\twalk_fast_{d}')
                elif cmd in ('jump_step', 'fast_jump_step', 'slow_jump_step') and d:
                    lines.append(f'\tjump_2_{d}')
                elif cmd == 'turn_head' and d:
                    lines.append(f'\tface_{d}')
                elif cmd == 'turn_step' and d:
                    lines.append(f'\twalk_in_place_{d}')
                elif cmd in ('slide_step', 'fast_slide_step', 'slow_slide_step') and d:
                    lines.append(f'\tslide_{d}')
                elif cmd == 'fix_facing':
                    lines.append('\tlock_facing_direction')
                elif cmd == 'remove_fixed_facing':
                    lines.append('\tunlock_facing_direction')
                elif cmd == 'hide_object':
                    lines.append('\tset_invisible')
                elif cmd == 'show_object':
                    lines.append('\tset_visible')
                elif cmd == 'show_emote':
                    lines.append('\temote_exclamation_mark')
                elif cmd == 'skyfall_top':
                    lines.append('\tfly_up')
                elif cmd == 'teleport_from':
                    # Crystal spins counterclockwise (down, right, up, left; 4 frames a
                    # facing) for 16 frames, then keeps spinning while rising out of sight.
                    lines.append('\t@ teleport_from: spin, then rise out of sight')
                    lines += [f'\t{a}' for _ in range(2) for d in ('down', 'right', 'up', 'left')
                              for a in (f'face_{d}', 'delay_2')]
                    lines.append('\tfly_up')
                elif cmd == 'step_sleep' and args:
                    lines += delays(int(self.num(args[0])))
                elif cmd in ('set_sliding', 'remove_sliding', 'hide_emote', 'step_wait_end'):
                    lines.append(f'\t@ {ins}: no walking animation in Crystal; Emerald walks normally')
                elif cmd in MOVEMENT_CMDS:
                    lines.append(f'\t@ TODO: {ins}')
                    self.todo += 1
                    self.report('Movement', f'{full}: `{ins}` has no Emerald movement yet; skipped')
                else:
                    break
            if ended:
                break
            nxt = self.src.next_block(nxt)
            if nxt and not self._is_movement(nxt):
                break
        else:
            pass
        if lines[-1] != '\tstep_end':
            lines.append('\tstep_end')
        self.out[name] = lines

    def _is_movement(self, full):
        b = self.src.blocks.get(full) or []
        return bool(b) and parse(b[0])[0] in MOVEMENT_CMDS

    # ---- scripts ------------------------------------------------------------
    def emit_script(self, full, ctx):
        name = self.script_name(full, ctx)
        out = [f'{name}::']
        lk = getattr(self, 'lock_kind', {}).get((full, ctx))
        first = self.src.blocks.get(full, [''])[0] if self.src.blocks.get(full) else ''
        if first.startswith('trainer ') and self.is_real_trainer(full):
            lk = None
        if lk:
            out.append(f'\t{lk}')
        state = self.entry_state.get(('script', full, ctx))
        st = {'cond': state, 'sound': None, 'winloss': None, 'trainer': None, 'money_box': False}
        terminated = False
        body = list(self.src.blocks.get(full, []))
        # sdefer runs its script after the current one ends: move it after the commands
        # that follow it (BattleTower* scenes: `sdefer Script; setscene NOOP`).
        for i, ins in enumerate(body):
            if parse(ins)[0] == 'sdefer':
                j = i + 1
                while j < len(body) and parse(body[j])[0] not in TERMINATORS:
                    j += 1
                body.insert(j - 1, body.pop(i))
                break
        for ins in body:
            cmd, args = parse(ins)
            lines, terminated = self.command(cmd, args, ins, full, ctx, st)
            out += lines
            if terminated:
                break
        if not terminated:
            nxt = self.src.next_block(full)
            if nxt and nxt in self.src.blocks and self._is_script(nxt):
                out.append(f'\tgoto {self.want("script", nxt, ctx, st["cond"])}')
            else:
                out += self.end_lines(ctx)
        self.out[name] = out

    def is_real_trainer(self, full):
        b = self.src.blocks.get(full) or []
        if not b or not b[0].startswith('trainer '):
            return False
        a = split_args(b[0].split(None, 1)[1])
        return f'{a[0]},{a[1]}' in self.trainer_ids

    def _is_script(self, full):
        b = self.src.blocks.get(full) or []
        if not b:
            return False
        c = parse(b[0])[0]
        if re.match(r'db\s+"', b[0]):
            return False
        return c not in TEXT_CMDS and c not in MOVEMENT_CMDS and c not in ('db', 'dw', 'dbw', 'object_event')

    def end_lines(self, ctx):
        if ctx in (Ctx.SUB, Ctx.CALLBACK_SUB):
            return ['\treturn']
        if ctx == Ctx.CALLBACK:
            return ['\tend']
        return ['\treleaseall', '\tend']

    def jump(self, target, full, ctx, st):
        t = self.src.resolve(target, full, self.src.file_of(full))
        if t not in self.src.blocks:
            self.report('Scripts', f'{full}: jump to unknown label {target}')
            return None
        return self.want('script', t, ctx, st['cond'])

    def todo_line(self, ins, full, why=''):
        self.todo += 1
        self.report('Scripts', f'{full.split("@")[0]}: `{ins}` {why or "has no equivalent yet; skipped"}')
        return [f'\t@ TODO: {ins}']

    def cond_jump(self, truth, target, full, ctx, st):
        dest = self.jump(target, full, ctx, st)
        if dest is None:
            return []
        c = st['cond']
        if c and c[0] == 'flag':
            return [f'\tgoto_if_{"set" if truth else "unset"} {c[1]}, {dest}']
        if c and c[0] == 'alias':
            return [f'\tcompare {c[1]}, {c[2]}', f'\tgoto_if_{"eq" if truth else "ne"} {dest}']
        if c and c[0] == 'trainer':
            return [f'\tgoto_if_{"defeated" if truth else "not_defeated"} {c[1]}, {dest}']
        if c and c[0] == 'time':
            return [f'\tcompare VAR_RESULT, {c[1]}', f'\tgoto_if_{"eq" if truth else "ne"} {dest}']
        return ['\tcompare VAR_RESULT, FALSE', f'\tgoto_if_{"ne" if truth else "eq"} {dest}']

    def value(self, v, st):
        c = st['cond']
        v = v.strip()
        if c and c[0] == 'facing' and v in CRYSTAL_DIR_VALUE:
            return str(CRYSTAL_DIR_VALUE[v])
        if c and c[0] == 'money' and v in MONEY:
            return MONEY[v]
        if c and c[0] == 'item' and v not in ('FALSE', 'TRUE', '0') and self.item_name(v):
            return self.item_name(v)
        if v in WEEKDAYS:
            return str(WEEKDAYS[v])
        if self.objects and v in self.objects:
            return str(self.objects.index(v) + 1)
        n = self.num(v)
        if n in self.src.cvalues:
            return str(self.src.cvalues[n])
        return n

    def command(self, cmd, a, ins, full, ctx, st):
        """Return (lines, terminated)."""
        T = []
        obj = self.obj
        if cmd == 'warpcheck':
            return ['\tcall Crystal_EventScript_WarpCheck'], False
        if cmd == 'itemnotify' and st.get('given'):
            # Crystal says which pocket the item just given went into.
            return [f'\tsetvar VAR_0x8000, {st["given"]}', '\tcall Crystal_EventScript_ItemNotify'], False
        if cmd == 'credits':
            # RedCredits: fade to white, play the credits without saving, then the
            # game goes on outside the Mt. Silver Pokemon Center (SPAWN_MT_SILVER)
            return ['\tfadescreen FADE_TO_WHITE', '\tspecial Crystal_RedCredits', '\twaitstate'], False
        if cmd in ('opentext', 'endifjustbattled', 'itemnotify', 'dontrestartmapmusic', 'reanchormap',
                   'refreshscreen', 'closepokepic', 'loademote', 'encountermusic',
                   'checkjustbattled', 'wait_for_link', 'writeunusedbyte', 'variablesprite'):
            if cmd == 'encountermusic':
                return [f'\t@ {ins}: the trainer music plays with the battle'], False
            if cmd == 'variablesprite':
                var, gfx = VAR_SPRITES.get(a[0]), SPRITE_GFX(a[1]) if SPRITE_GFX else None
                if var and gfx:
                    return [f'\tsetvar {var}, {gfx}'], False
                return [f'\t@ {ins}: this variable sprite keeps its first look for now'], False
            return [], False
        if cmd in ('writetext', 'farwritetext'):
            t = self.text_ref(a[0], full)
            return ([f'\tmessage {t}', '\twaitmessage'] if t else []), False
        if cmd in ('waitbutton', 'promptbutton'):
            return ['\twaitbuttonpress'], False
        if cmd == 'closetext':
            lines = ['\tclosemessage']
            if st['money_box']:
                lines.append('\thidemoneybox')
                st['money_box'] = False
            return lines, False
        if cmd in ('jumptext', 'farjumptext', 'jumptextfaceplayer', 'jumpopenedtext'):
            t = self.text_ref(a[0], full)
            lines = ['\tfaceplayer'] if cmd == 'jumptextfaceplayer' else []
            if t:
                lines += [f'\tmessage {t}', '\twaitmessage', '\twaitbuttonpress', '\tclosemessage']
            return lines + self.end_lines(ctx), True
        if cmd == 'showtext' or cmd == 'showtextfaceplayer':
            t = self.text_ref(a[0], full)
            lines = ['\tfaceplayer'] if cmd == 'showtextfaceplayer' else []
            return lines + ([f'\tmessage {t}', '\twaitmessage', '\twaitbuttonpress', '\tclosemessage'] if t else []), False
        if cmd in ('end', 'endall'):
            if cmd == 'endall' and ctx == Ctx.SUB:
                return ['\treleaseall', '\tend'], True
            return self.end_lines(ctx), True
        if cmd == 'endcallback':
            return (['\treturn'] if ctx == Ctx.SUB else ['\tend']), True
        if cmd == 'return':
            return ['\treturn'], True
        if cmd in ('sjump', 'farsjump'):
            if self.is_std(a[0], full):
                return [f'\tgoto {self.std_label(a[0], ctx)}'], True
            d = self.jump(a[0], full, ctx, st)
            return ([f'\tgoto {d}'] if d else self.end_lines(ctx)), True
        if cmd in ('scall', 'farscall'):
            if self.is_std(a[0], full):
                return [f'\tcall {self.std_label(a[0], Ctx.SUB)}'], False
            d = self.jump(a[0], full, Ctx.SUB, st)
            st['cond'] = None
            return ([f'\tcall {d}'] if d else []), False
        if cmd in ('jumpstd', 'callstd'):
            if cmd == 'callstd':
                return [f'\tcall {self.std_label(a[0], Ctx.SUB)}'], False
            return [f'\tgoto {self.std_label(a[0], ctx)}'], True
        if cmd == 'sdefer' or cmd == 'prioritysjump':
            d = self.jump(a[0], full, ctx, st)
            return ([f'\tgoto {d}'] if d else self.end_lines(ctx)), True
        if cmd in ('iftrue', 'iffalse'):
            return self.cond_jump(cmd == 'iftrue', a[0], full, ctx, st), False
        if cmd in ('ifequal', 'ifnotequal', 'ifgreater', 'ifless'):
            d = self.jump(a[1], full, ctx, st)
            if not d:
                return [], False
            v = self.value(a[0], st)
            op = {'ifequal': 'eq', 'ifnotequal': 'ne', 'ifgreater': 'gt', 'ifless': 'lt'}[cmd]
            c = st['cond']
            if c and c[0] == 'flag':  # a flag result compared as a value
                return ([f'\tgoto_if_{"set" if (v in ("1", "TRUE")) == (op == "eq") else "unset"} {c[1]}, {d}']), False
            return [f'\tcompare VAR_RESULT, {v}', f'\tgoto_if_{op} {d}'], False

        # ---- flags and variables
        if cmd == 'checkevent' and a[0] in VAR_ALIASES:
            st['cond'] = ('alias',) + VAR_ALIASES[a[0]]
            return [], False
        if cmd == 'setevent' and a[0] in VAR_ALIASES:
            return [f'\tsetvar {VAR_ALIASES[a[0]][0]}, {VAR_ALIASES[a[0]][1]}'], False
        if cmd == 'checkevent' and a[0] in self.trainer_events:
            st['cond'] = ('trainer', self.trainer_events[a[0]])
            return [], False
        if cmd in ('setevent', 'clearevent') and a[0] in self.trainer_events:
            return [f'\t{"set" if cmd == "setevent" else "clear"}trainerflag {self.trainer_events[a[0]]}'], False
        if cmd == 'checkevent':
            st['cond'] = ('flag', self.flag_name(a[0]))
            return [], False
        if cmd in ('setevent', 'clearevent'):
            return [f'\t{"setflag" if cmd == "setevent" else "clearflag"} {self.flag_name(a[0])}'], False
        if cmd == 'checkflag':
            if a[0] == 'ENGINE_PLAYER_IS_FEMALE':
                st['cond'] = ('var',)
                return ['\tcheckplayergender'], False
            st['cond'] = ('flag', script_engine_flag(a[0]))
            return [], False
        if cmd in ('setflag', 'clearflag'):
            return [f'\t{cmd} {script_engine_flag(a[0])}'], False
        if cmd == 'checkscene':
            st['cond'] = ('var',)
            return [f'\tcopyvar VAR_RESULT, {self.scene_var(None)}'], False
        if cmd == 'setscene':
            var = self.scene_var(None)
            if var == 'VAR_RESULT' and a[0].startswith('SCENE_'):
                # a std script (e.g. BugContestResultsScript): the scene constant names the map
                owner = a[0][len('SCENE_'):].rsplit('_', 1)[0]
                for m in self.src.scene_maps():
                    if m.replace('_', '') == owner:
                        var = f'VAR_SCENE_{m}'
            return [f'\tsetvar {var}, {self.num(a[0])}'], False
        if cmd == 'setmapscene':
            if a[0] not in self.src.scene_maps():
                return [f'\t@ {ins} (that map has no scene variable in Crystal either)'], False
            return [f'\tsetvar VAR_SCENE_{a[0]}, {self.num(a[1])}'], False
        if cmd == 'checkmapscene':
            st['cond'] = ('var',)
            return [f'\tcopyvar VAR_RESULT, VAR_SCENE_{a[0]}'], False
        if cmd == 'setval':
            st['cond'] = ('var',)
            return [f'\tsetvar VAR_RESULT, {self.value(a[0], st)}'], False
        if cmd == 'addval':
            return [f'\taddvar VAR_RESULT, {self.num(a[0])}'], False
        if cmd == 'random':
            st['cond'] = ('var',)
            return [f'\trandom {self.num(a[0])}'], False
        if cmd == 'readvar':
            v = a[0]
            st['cond'] = ('var',)
            if v == 'VAR_BADGES':
                return ['\tspecialvar VAR_RESULT, Crystal_CountBadges'], False
            if v == 'VAR_FACING':
                st['cond'] = ('facing',)
                return ['\tspecialvar VAR_RESULT, Crystal_GetPlayerFacing'], False
            if v == 'VAR_WEEKDAY':
                return ['\tspecialvar VAR_RESULT, Crystal_GetWeekday'], False
            if v == 'VAR_PARTYCOUNT':
                return ['\tgetpartysize'], False
            if v == 'VAR_CONTESTMINUTES':
                return ['\tspecialvar VAR_RESULT, Crystal_GetContestMinutes'], False
            if v == 'VAR_BOXSPACE':
                return ['\tspecialvar VAR_RESULT, Crystal_GetBoxSpace'], False
            simple = {'VAR_HOUR': 'Crystal_GetHour', 'VAR_DEXCAUGHT': 'Crystal_GetDexCaught',
                      'VAR_XCOORD': 'Crystal_GetPlayerX', 'VAR_YCOORD': 'Crystal_GetPlayerY'}
            if v in simple:
                return [f'\tspecialvar VAR_RESULT, {simple[v]}'], False
            if v == 'VAR_BLUECARDBALANCE':
                return ['\tcopyvar VAR_RESULT, VAR_BLUE_CARD_BALANCE'], False
            if v == 'VAR_UNOWNCOUNT':
                return ['\tspecialvar VAR_RESULT, Crystal_GetUnownCount'], False
            return self.todo_line(ins, full), False
        if cmd == 'checkver':
            st['cond'] = ('var',)
            return ['\tsetvar VAR_RESULT, 0  @ GS_VERSION: this is Crystal'], False
        if cmd == 'checktime':
            st['cond'] = ('time', TIMES.get(a[0], 'TIME_DAY'))
            return ['\tspecialvar VAR_RESULT, Crystal_GetTimeOfDay'], False
        if cmd == 'yesorno':
            st['cond'] = ('var',)
            return ['\tyesnobox 20, 8'], False

        # ---- items and money
        if cmd in ('giveitem', 'verbosegiveitem') and a[0] == 'ITEM_FROM_MEM':
            # the item is in the script result (Battle Tower prize)
            st['cond'] = ('var',)
            q = self.value(a[1], st) if len(a) > 1 else '1'
            q = {'BATTLETOWER_REWARD_QUANTITY': '5'}.get(q, q)
            return [f'\t{"additem" if cmd == "giveitem" else "giveitem"} VAR_RESULT, {q}'], False
        if cmd in ('checkitem', 'verbosegiveitem', 'giveitem', 'takeitem'):
            it = self.item_name(a[0])
            q = self.num(a[1]) if len(a) > 1 else '1'
            if not it:
                st['cond'] = ('var',)
                return self.todo_line(ins, full, f'item {a[0]} is not in the engine yet; treated as not '
                                      'there') + ['\tsetvar VAR_RESULT, FALSE'], False
            st['cond'] = ('var',)
            if cmd == 'giveitem':
                st['given'] = it
            return [{'checkitem': f'\tcheckitem {it}, {q}', 'verbosegiveitem': f'\tgiveitem {it}, {q}',
                     'giveitem': f'\tadditem {it}, {q}', 'takeitem': f'\tremoveitem {it}, {q}'}[cmd]], False
        if cmd == 'verbosegiveitemvar' and len(a) > 1 and a[1] in ITEM_QTY_VARS:
            # Kurt's balls: the quantity is the number of Apricorns given to him.
            it = self.item_name(a[0])
            st['cond'] = ('var',)
            if not it:
                return self.todo_line(ins, full) + ['\tsetvar VAR_RESULT, FALSE'], False
            return [f'\tgiveitem {it}, {ITEM_QTY_VARS[a[1]]}'], False
        if cmd in ('checkmoney', 'givemoney', 'takemoney'):
            amount = self.num(a[1])
            if cmd == 'checkmoney':
                st['cond'] = ('money',)
                return [f'\tcheckmoney {amount}, 0'], False
            if cmd == 'givemoney':
                return [f'\taddmoney {amount}, 0'], False
            return [f'\tremovemoney {amount}, 0', '\tupdatemoneybox 0, 0'] if st['money_box'] else \
                [f'\tremovemoney {amount}, 0'], False
        if cmd == 'checkcoins':
            # Crystal's HAVE_MORE 0, HAVE_AMOUNT 1, HAVE_LESS 2 (src/crystal_game_corner.c)
            st['cond'] = ('var',)
            return [f'\tsetvar VAR_0x8004, {self.num(a[0])}', '\tspecialvar VAR_RESULT, Crystal_CheckCoins'], False
        if cmd in ('givecoins', 'takecoins'):
            # Crystal caps givecoins at MAX_COINS, and takecoins takes nothing if short;
            # the engine's addcoins and removecoins do the same.
            return [f'\t{"addcoins" if cmd == "givecoins" else "removecoins"} {self.num(a[0])}'], False
        if cmd == 'pokemart' and a[0] == 'MARTTYPE_BARGAIN':
            return ['\tspecial BargainShop', '\twaitstate'], False   # src/field_specials.c: Crystal's stock and prices
        if cmd == 'pokemart' and a[0] == 'MARTTYPE_ROOFTOP':
            return ['\tspecial GoldenrodRooftopSale', '\twaitstate'], False
        if cmd == 'catchtutorial':
            st.pop('wild', None)   # the Dude's Lv.5 Rattata is built into the tutorial battle
            return ['\tspecial StartDudeTutorialBattle', '\twaitstate'], False
        if cmd == 'givepokemail':
            return [], False   # the letter comes with Kenya (GivePlayerSpecialGiftMon)
        if cmd == 'checkpokemail':
            st['cond'] = ('var',)
            return ['\tcall Crystal_EventScript_CheckPokeMail'], False
        if cmd == 'pokemart':
            mart = self.mart(a[1])
            if not mart:
                return self.todo_line(ins, full), False
            return ['\tmessage gText_HowMayIHelpYou', '\twaitmessage', f'\tpokemart {mart}',
                    '\tmsgbox gText_PleaseComeAgain, MSGBOX_DEFAULT'], False
        if cmd in ('getmonname', 'getitemname', 'getstring', 'getcurlandmarkname', 'gettrainername',
                   'getnum', 'getlandmarkname'):
            buf = STRING_BUFFERS.get(a[0], '0')
            if cmd == 'getmonname':
                return [f'\tbufferspeciesname {buf}, {species(a[1])}'], False
            if cmd == 'getitemname' and a[1] == 'USE_SCRIPT_VAR':
                return [f'\tbufferitemname {buf}, VAR_RESULT'], False
            if cmd == 'getitemname':
                it = self.item_name(a[1])
                return ([f'\tbufferitemname {buf}, {it}'] if it else self.todo_line(ins, full)), False
            if cmd == 'getstring':
                t = self.text_ref(a[1], full)
                return ([f'\tbufferstring {buf}, {t}'] if t else []), False
            if cmd == 'getnum':
                return [f'\tbuffernumberstring {buf}, VAR_RESULT'], False
            if cmd == 'getcurlandmarkname' and buf == '0':
                return ['\tspecial Crystal_BufferLandmarkName'], False
            if cmd == 'gettrainername' and len(a) > 2:
                nm = '{RIVAL}' if a[1].startswith('RIVAL') else re.sub(r'\d+$', '', a[2])
                nm = nm.replace('LT_', 'LT.').replace('_', ' ')
                lab = f'{self.prefix}{"" if self.standalone else "_"}TrainerName_{a[2]}'
                self.out.setdefault(lab, [f'{lab}:', f'\t.string "{nm}$"'])
                return [f'\tbufferstring {buf}, {lab}'], False
            return self.todo_line(ins, full), False

        # ---- objects and movement
        if cmd == 'faceplayer':
            return ['\tfaceplayer'], False
        if cmd == 'turnobject':
            o = obj(a[0])
            return ([f'\tturnobject {o}, {EMERALD_DIR[a[1]]}'] if o and a[1] in EMERALD_DIR
                    else self.todo_line(ins, full)), False
        if cmd in ('applymovement', 'applymovementlasttalked'):
            o, mv = ('VAR_LAST_TALKED', a[0]) if cmd == 'applymovementlasttalked' else (obj(a[0]), a[1])
            mfull = self.src.resolve(mv, full, self.src.file_of(full))
            if not o or mfull not in self.src.blocks:
                return self.todo_line(ins, full), False
            m = self.want('movement', mfull)
            return [f'\tapplymovement {o}, {m}', f'\twaitmovement 0'], False
        if cmd in ('disappear', 'appear'):
            o = obj(a[0])
            if not o:
                return self.todo_line(ins, full), False
            flag = self.obj_flags.get(o)
            if ctx in (Ctx.CALLBACK, Ctx.CALLBACK_SUB):
                if not flag or flag == '0':
                    return self.todo_line(ins, full, 'needs the object to have an event flag'), False
                return [f'\t{"setflag" if cmd == "disappear" else "clearflag"} {flag}'], False
            if cmd == 'disappear':
                return [f'\tremoveobject {o}'], False
            return ([f'\tclearflag {flag}'] if flag and flag != '0' else []) + [f'\taddobject {o}'], False
        if cmd == 'moveobject':
            o = obj(a[0])
            return ([f'\tsetobjectxyperm {o}, {self.num(a[1])}, {self.num(a[2])}'] if o
                    else self.todo_line(ins, full)), False
        if cmd == 'setlasttalked':
            o = obj(a[0])
            return ([f'\tsetvar VAR_LAST_TALKED, {o}'] if o else self.todo_line(ins, full)), False
        if cmd == 'showemote':
            o = obj(a[1])
            if not o:
                return self.todo_line(ins, full), False
            mv = {'EMOTE_SHOCK': 'Crystal_Movement_EmoteShock', 'EMOTE_QUESTION': 'Crystal_Movement_EmoteQuestion',
                  'EMOTE_HAPPY': 'Crystal_Movement_EmoteHappy', 'EMOTE_HEART': 'Crystal_Movement_EmoteHappy'
                  }.get(a[0], 'Crystal_Movement_EmoteShock')
            frames = int(self.num(a[2])) * 2 if len(a) > 2 else 0
            lines = [f'\tapplymovement {o}, {mv}', '\twaitmovement 0']
            return lines + ([f'\tdelay {frames}'] if frames > 48 else []), False
        if cmd == 'stopfollow':
            return ['\tspecial Crystal_StopFollow'], False
        if cmd == 'follow':
            # src/crystal_follow.c: the follower steps onto each tile the leader leaves.
            lines = []
            for var, o in (('VAR_0x8004', self.obj(a[0])), ('VAR_0x8005', self.obj(a[1]))):
                if o is None:
                    return self.todo_line(ins, full, 'unknown object'), False
                lines.append(f'\tcopyvar {var}, {o}' if o.startswith('VAR_') else f'\tsetvar {var}, {o}')
            return lines + ['\tspecial Crystal_StartFollow'], False
        if cmd == 'faceobject':
            a0, a1 = self.obj(a[0]), self.obj(a[1])
            if not a0 or not a1 or a0.startswith('VAR_') or a1.startswith('VAR_'):
                return self.todo_line(ins, full), False
            return [f'\tsetvar VAR_0x8004, {a0}', f'\tsetvar VAR_0x8005, {a1}', '\tspecial Crystal_FaceObject'], False
        if cmd == 'battletowertext':
            which = {'BATTLETOWERTEXT_INTRO': 1, 'BATTLETOWERTEXT_WIN_TEXT': 2, 'BATTLETOWERTEXT_LOSS_TEXT': 3}.get(a[0], 1)
            return [f'\tsetvar VAR_0x8004, {which}', '\tspecial Crystal_BattleTowerText',
                    '\tmessage gStringVar4', '\twaitmessage'], False
        if cmd == 'warpsound':
            st['sound'] = 'se'
            return ['\tplayse SE_EXIT'], False
        if cmd == 'readmem' and a and a[0] == 'wNrOfBeatenBattleTowerTrainers':
            st['cond'] = ('var',)
            return ['\tspecialvar VAR_RESULT, Crystal_GetBattleTowerBeaten'], False
        if cmd == 'callasm' and a and a[0].endswith('asm_load_battle_room'):
            st['cond'] = ('var',)
            return ['\tspecialvar VAR_RESULT, Crystal_GetBattleTowerLevelGroup'], False

        # ---- sound and music
        if cmd == 'playsound':
            if a[0] in FANFARES:
                st['sound'] = 'fanfare'
                return [f'\tplayfanfare {FANFARES[a[0]]}'], False
            st['sound'] = 'se'
            se = SFX.get(a[0])
            if not se:
                self.report('Sound', f'{a[0]} has no Emerald sound yet; using SE_SELECT')
                se = 'SE_SELECT'
            return [f'\tplayse {se}'], False
        if cmd == 'waitsfx':
            return [{'fanfare': '\twaitfanfare', 'cry': '\twaitmoncry'}.get(st['sound'], '\twaitse')], False
        if cmd == 'cry':
            if not re.fullmatch(r'[A-Z][A-Z_0-9]*', a[0]) or a[0][0].isdigit():
                return self.todo_line(ins, full), False
            st['sound'] = 'cry'
            return [f'\tplaymoncry {species(a[0])}, 0'], False
        if cmd == 'playmusic':
            song = SCRIPT_MUSIC.get(a[0])
            if not song:
                self.report('Music', f'{a[0]} (script music) has no GBA arrangement yet; skipped')
                return [f'\t@ TODO: {ins}'], False
            return [f'\tplaybgm {song}, FALSE'], False
        if cmd in ('playmapmusic', 'musicfadeout'):
            return ['\tfadedefaultbgm'] if cmd == 'playmapmusic' else ['\tfadeoutbgm 0'], False
        if cmd == 'pause':
            return [f'\tdelay {int(self.num(a[0])) * 2}'], False
        if cmd == 'special':
            if a[0] == 'ToggleMaptileDecorations' and self.block_metatiles:
                return self.maptile_decorations(full, ctx), False
            if a[0] == 'FadeOutToWhite' and st.pop('bt_battle', False):
                # The battle already returned to the reloaded map; Crystal's
                # FadeOutToWhite + reloadmap pair would leave a white screen.
                return [], False
            if a[0] in SPECIALS:
                lines = SPECIALS[a[0]]
                if a[0] == 'BattleTowerBattle':
                    st['bt_battle'] = True
                if a[0] in ITEM_RESULT_SPECIALS:  # VAR_RESULT holds an item, compared with item names
                    st['cond'] = ('item',)
                    return [f'\t{l}' for l in lines], False
                if a[0] == 'PlaceMoneyTopRight':
                    st['money_box'] = True
                if lines and (lines[-1].startswith('specialvar VAR_RESULT') or a[0] in SPECIAL_RESULTS
                              or a[0] in SPECIALS_RESULT):
                    st['cond'] = ('var',)
                return [f'\t{l}' for l in lines], False
            if a[0] in LINK_SPECIALS:
                return [f'\t@ TODO(link): {ins}'], False
            return self.todo_line(ins, full), False

        # ---- trainers (battles come from the trainer converter)
        if cmd == 'winlosstext':
            st['winloss'] = a[0]
            st['loss'] = a[1] if len(a) > 1 else '0'
            return [], False
        if cmd == 'loadtrainer':
            st['trainer'] = f'{a[0]}, {a[1]}'
            return [], False
        if cmd == 'loadwildmon':
            st['wild'] = (a[0], self.num(a[1]))
            return [], False
        if cmd == 'loadvar' and len(a) > 1 and a[0] == 'VAR_CALLERID':
            hook = phone_npc_hook(a[1])
            if hook:
                # The engine's phone system (src/crystal_phone*.c) runs the whole
                # number / rematch / gift exchange for this trainer.
                idx, script = hook
                return [f'\tsetvar VAR_0x8008, {idx}', f'\tcall {script}'] + self.end_lines(ctx), True
        if cmd == 'loadmenu' and a:
            header = self.src.resolve(a[0], full, self.rel)
            menu = self.static_menu(header)
            if menu:
                st['menu'] = menu
                return [], False
        if cmd == 'verticalmenu' and st.get('menu'):
            name, left, top, default, no_b = st.pop('menu')
            st['menu_done'] = True
            st['cond'] = ('var',)
            # Emerald's multichoice is 0-based; Crystal's verticalmenu result is 1-based.
            return [f'\tmultichoicedefault {left}, {top}, {name}, {default}, {"TRUE" if no_b else "FALSE"}',
                    '\taddvar VAR_RESULT, 1'], False
        if cmd == 'closewindow' and st.pop('menu_done', False):
            return [], False  # the multichoice window closes itself
        if cmd == 'loadvar' and a and a[0] == 'VAR_BATTLETYPE':
            if a[1] == 'BATTLETYPE_FORCESHINY':
                st['shiny'] = True
                return [], False
            if a[1] == 'BATTLETYPE_FORCEITEM':
                st['forceitem'] = True   # the wild mon holds its base-data item 1
                return [], False
            return [f'\t@ {ins}: Emerald scripted wild battles cannot be run from'], False
        if cmd == 'trade' and a and a[0] in self.src.cvalues:
            # Crystal's NPCTrade with the engine's in-game trade (crystal_script_support.inc)
            return [f'\tsetvar VAR_0x8008, {self.src.cvalues[a[0]]}  @ {a[0]}',
                    '\tcall Crystal_EventScript_NPCTrade'], False
        if cmd == 'elevator' and a:
            lab = self.elevator(self.src.resolve(a[0], full, self.rel))
            if lab:
                st['cond'] = ('var',)
                return [f'\tcall {lab}'], False
        if cmd == 'giveegg':
            # Crystal checks the party size itself before giveegg; the engine's giveegg
            # sets VAR_RESULT like givemon does.
            return [f'\tgiveegg {species(a[0])}'], False
        if cmd == 'givepoke' and len(a) > 3 and a[0] == 'SPEAROW':
            # Kenya: Randy's Spearow with its name, OT and letter (src/trade.c)
            st['cond'] = ('var',)
            return ['\tsetvar VAR_0x8004, INGAME_TRADE_GIFT_SPEAROW', '\tspecial GivePlayerSpecialGiftMon'], False
        if cmd == 'givepoke':
            it = self.item_name(a[2]) if len(a) > 2 and a[2] not in ('0', 'NO_ITEM') else None
            st['cond'] = ('var',)
            return [f'\tgivemon {species(a[0])}, {self.num(a[1])}, {it or "ITEM_NONE"}',
                    f'\tsetvar VAR_0x8004, {species(a[0])}',
                    '\tcall Crystal_EventScript_GivePokeResult'], False
        if cmd == 'startbattle' and st.get('wild'):
            mon, lvl = st.pop('wild')
            held = 'ITEM_NONE'
            if st.pop('forceitem', False):
                stats = os.path.join(self.src.root, 'data/pokemon/base_stats', mon.lower() + '.asm')
                m = os.path.exists(stats) and re.search(r'db (\w+), \w+ ; items', open(stats).read())
                if m and m.group(1) != 'NO_ITEM':
                    held = self.item_name(m.group(1)) or held
            out = [f'\tsetwildbattle {species(mon)}, {lvl}, {held}']
            if st.pop('shiny', False):
                out.append('\tspecial Crystal_MakeScriptedWildMonShiny')
            # Crystal leaves WIN/LOSE/DRAW in the script result for `ifequal LOSE`.
            return out + ['\tdowildbattle', '\tspecial Crystal_GetBattleResult'], False
        if cmd == 'startbattle' and st['trainer'] and st['trainer'].replace(' ', '') in self.trainer_ids:
            tid = self.trainer_ids[st['trainer'].replace(' ', '')]
            win = self.text_ref(st['winloss'], full) if st['winloss'] and st['winloss'] != '0' else None
            loss = st.get('loss')
            loss = self.text_ref(loss, full) if loss and loss != '0' else None
            win = win or 'Crystal_Text_Empty'
            if loss:
                return [f'\ttrainerbattle_wintext {tid}, 0, {win}, {loss}'], False
            # The engine leaves B_OUTCOME_WON (1) in VAR_RESULT after a battle, which a
            # converted `ifequal TRUE` (lost) would read as a loss: fetch Crystal's result.
            return [f'\ttrainerbattle_no_intro {tid}, {win}', '\tspecial Crystal_GetBattleResult'], False
        if cmd == 'startbattle':
            lines = [f'\t@ TODO(trainers): loadtrainer {st["trainer"] or "?"}',
                     '\tcall Crystal_EventScript_BattlePlaceholder']
            if st['winloss'] and st['winloss'] != '0':
                t = self.text_ref(st['winloss'], full)
                if t:
                    lines += [f'\tmessage {t}', '\twaitmessage', '\twaitbuttonpress', '\tclosemessage']
            self.report('Trainers', f'{full.split("@")[0]}: battle with {st["trainer"]} is a placeholder '
                        f'(counts as a win) until the trainer data lands')
            return lines, False
        if cmd in ('reloadmapafterbattle', 'reloadmap'):
            return [], False
        if cmd == 'trainer':
            return self.trainer(a, full, ctx, st), True

        # ---- warps and the map
        if cmd == 'warp' and a[0] == 'NONE':
            # Crystal reloads the current map where the player stands (after decorating).
            return ['\tspecial Crystal_ReloadMapAtPlayerPosition', '\twaitstate'], True
        if cmd in ('warp', 'warpfacing'):
            facing = None
            if cmd == 'warpfacing':
                facing, a = a[0], a[1:]
            mid = self.map_id(a[0])
            if not mid:
                self.report('Warps', f'{full.split("@")[0]}: `{ins}` goes to a map not converted yet; skipped')
                return [f'\t@ TODO: {ins} (map not converted yet)'], False
            lines = [f'\twarp {mid}, 255, {self.num(a[1])}, {self.num(a[2])}', '\twaitstate']
            if self.prefix.startswith('BattleTower'):
                # Crystal scripts keep running on the new map after a warp; Emerald's
                # warp ends the script. Battle Tower scripts rely on it (results and
                # the prize are given on 1F), so resume at a label after the warp.
                self._warp_n = getattr(self, '_warp_n', 0) + 1
                lbl = f'{self.script_name(full, ctx)}_AfterWarp{self._warp_n}'
                lines = [f'\tloadword 0, {lbl}', '\tcallnative Crystal_SetWarpContinuation'] + lines
                lines += [f'{lbl}:', '\tlockall']
                if facing in ('UP', 'DOWN', 'LEFT', 'RIGHT'):
                    d = {'UP': 'NORTH', 'DOWN': 'SOUTH', 'LEFT': 'WEST', 'RIGHT': 'EAST'}[facing]
                    lines.append(f'\tturnobject OBJ_EVENT_ID_PLAYER, DIR_{d}')
            return lines, False
        if cmd == 'changeblock':
            return self.changeblock(a, ins, full), False
        if cmd == 'describedecoration':
            slot = {'DECODESC_POSTER': 0, 'DECODESC_LEFT_DOLL': 1, 'DECODESC_RIGHT_DOLL': 2,
                    'DECODESC_BIG_DOLL': 3, 'DECODESC_CONSOLE': 4}[a[0]]
            return ([f'\tsetvar VAR_0x8004, {slot}', '\tcall Crystal_EventScript_DescribeDecoration']
                    + self.end_lines(ctx)), True
        if cmd == 'conditional_event':
            # A BGEVENT_IFSET sign only reacts while the event is set, a
            # BGEVENT_IFNOTSET one (the Rocket Base's locked doors) until it is.
            d = self.jump(a[1], full, ctx, st)
            own = full.split('.')[0].split('@')[0]
            path = os.path.join(self.src.root, self.src.file_of(full) or self.rel)
            unset = os.path.isfile(path) and bool(
                re.search(r'BGEVENT_IFNOTSET,\s*%s\b' % re.escape(own), open(path).read()))
            return [f'\tgoto_if_{"unset" if unset else "set"} {self.flag_name(a[0])}, {d}'] + self.end_lines(ctx), True
        if cmd in ('reloadmappart', 'refreshmap'):
            return ['\tspecial DrawWholeMapView'], False
        if cmd == 'earthquake':
            return ['\tsetvar VAR_0x8004, 1', '\tsetvar VAR_0x8005, 1',
                    f'\tsetvar VAR_0x8006, {max(1, int(self.num(a[0])) // 4)}',
                    '\tsetvar VAR_0x8007, 4', '\tspecial ShakeCamera', '\twaitstate'], False
        if cmd in ('readmem', 'writemem', 'loadmem') and a and a[0] in WRAM_VARS:
            v = wram_var(a[0])
            if cmd == 'readmem':
                st['cond'] = ('var',)
                return [f'\tcopyvar VAR_RESULT, {v}'], False
            if cmd == 'writemem':
                return [f'\tcopyvar {v}, VAR_RESULT'], False
            return [f'\tsetvar {v}, {self.num(a[1])}'], False
        if cmd == 'halloffame':
            # Crystal's machine animation, the Hall of Fame record and the credits (GameClear)
            return ['\tdofieldeffect FLDEFF_HALL_OF_FAME_RECORD', '\twaitfieldeffect FLDEFF_HALL_OF_FAME_RECORD',
                    '\tdelay 40', '\tsetrespawn HEAL_LOCATION_NEW_BARK_TOWN', '\tfadescreenspeed FADE_TO_BLACK, 24',
                    '\tspecial GameClear', '\twaitstate'], False
        if cmd == 'specialphonecall' and a and a[0] in FORCED_CALLS:
            return [f'\tsetflag {FORCED_CALLS[a[0]]}'], False
        if cmd == 'newloadmap' and a and a[0] == 'MAPSETUP_TRAIN':
            # The Magnet Train's warpcheck has warped; Crystal's newloadmap stops the script.
            return ['\tend'], False
        if cmd == 'wait' and a:
            return [f'\tdelay {int(self.num(a[0])) * 6}'], False  # Crystal waits 6 frames per unit
        if cmd == 'blackoutmod' and a:
            heal = f'HEAL_LOCATION_{a[0]}'
            if heal in heal_locations():
                return [f'\tsetrespawn {heal}'], False
            return self.todo_line(ins, full, f'(no {heal} yet)'), False
        if cmd == 'writevar' and a and a[0] == 'VAR_BLUECARDBALANCE':
            return ['\tcopyvar VAR_BLUE_CARD_BALANCE, VAR_RESULT'], False
        if a and a[0] == 'PHONE_BUENA' and cmd in ('checkcellnum', 'askforphonenumber', 'addcellnum'):
            # Buena is PHONE_CONTACT_BUENA; askforphonenumber registers her number.
            if cmd == 'addcellnum':
                return [], False
            st['cond'] = ('var',)
            if cmd == 'checkcellnum':
                return ['\tspecialvar VAR_RESULT, Crystal_CheckBuenaCellNum'], False
            return ['\tyesnobox 20, 8', '\tspecialvar VAR_RESULT, Crystal_RegisterBuenaCellNum'], False
        if cmd == 'askforphonenumber' and a and a[0] in PHONE_CARDS:
            # yes/no, then the number goes on the phone list: 0 registered,
            # PHONE_CONTACTS_FULL (1), PHONE_CONTACT_REFUSED (2)
            st['cond'] = ('var',)
            return ['\tyesnobox 20, 8', f'\tsetvar VAR_0x8008, PHONE_CONTACT_{a[0][6:]}',
                    '\tspecialvar VAR_RESULT, Crystal_RegisterCellNum'], False
        if cmd in ('addcellnum', 'delcellnum', 'checkcellnum') and a and a[0] in PHONE_CARDS:
            f = PHONE_CARDS[a[0]]
            if cmd == 'addcellnum':
                return [f'\tsetflag {f}'], False
            if cmd == 'delcellnum':
                return [f'\tclearflag {f}'], False
            st['cond'] = ('flag', f)
            return [], False
        if cmd in ('checkpoke', 'pokepic', 'checkpokemail', 'givepokemail', 'catchtutorial', 'askforphonenumber', 'checkcellnum', 'delcellnum',
                   'loadmem', 'writemem', 'readmem', 'loadvar', 'callasm', 'specialphonecall',
                   'checkphonecall', 'trainertext', 'trainerflagaction', 'talkaftercancel', 'scripttalkafter',
                   'gettrainerclassname', 'halloffame', 'credits', 'newloadmap', 'warpsound', 'wildon', 'wildoff', 'xycompare', 'loadtemptrainer',
                   'readcoins', 'readmoney', 'getbuttonsound', 'memcall', 'memjump', 'ptcall', 'ptjump',
                   'ptpriorityjump', 'stopandsjump', 'swarm', 'fruittree', 'itemball', 'hiddenitem', 'callback',
                   'dw', 'db', 'dbw', 'dwb', 'dba', 'dab'):
            return self.todo_line(ins, full), cmd in ('fruittree', 'itemball', 'hiddenitem', 'dw', 'db')
        return self.todo_line(ins, full, '(unknown command) skipped'), False

    # ---- helpers ------------------------------------------------------------
    def scene_var(self, _):
        return getattr(self, 'map_scene_var', 'VAR_RESULT')

    def is_std(self, name, full):
        t = self.src.resolve(name, full, self.src.file_of(full))
        return self.src.file_of(t) == 'engine/events/std_scripts.asm' and not self.standalone

    def std_label(self, name, ctx):
        n = f'{self.std_prefix}{name}'
        return n + '_Call' if ctx in (Ctx.SUB, Ctx.CALLBACK_SUB) else n

    def mart(self, const):
        if const in self.marts:
            return self.marts[const]
        src = open(os.path.join(self.src.root, 'data/items/marts.asm')).read()
        consts = re.findall(r'const (MART_\w+)', open(os.path.join(self.src.root, 'constants/mart_constants.asm')).read())
        table = re.findall(r'^\s*dw\s+(\w+)', src.split('Marts:')[1].split('.End')[0], re.M)
        if const not in consts or consts.index(const) >= len(table):
            return None
        label = table[consts.index(const)]
        body = src.split(f'\n{label}:')[1].split('\n\n')[0]
        items = re.findall(r'^\s*db\s+(\w+)', body, re.M)[1:]
        name = self.label(label)
        lines = ['\t.align 2', f'{name}:']
        for i in items:
            it = self.item_name(i)
            if it:
                lines.append(f'\t.2byte {it}')
            else:
                self.report('Items', f'{label}: {i} is not in the engine yet; left out of the mart')
        lines.append('\t.2byte ITEM_NONE')
        self.out[name] = lines
        self.marts[const] = name
        return name

    # ToggleMaptileDecorations: Crystal decoration id -> block, per room slot (decorations.asm).
    DECO_TILES = (('VAR_CRYSTAL_DECO_BED', (0, 4), {2: 0x1b, 3: 0x1c, 4: 0x1d, 5: 0x1e}),
                  ('VAR_CRYSTAL_DECO_PLANT', (7, 4), {12: 0x20, 13: 0x21, 14: 0x22}),
                  ('VAR_CRYSTAL_DECO_POSTER', (6, 0), {16: 0x1f, 17: 0x23, 18: 0x24, 19: 0x25}))
    DECO_CARPETS = {7: 0x08, 8: 0x0b, 9: 0x0e, 10: 0x11}

    def maptile_decorations(self, full, ctx):
        base = self.script_name(full, ctx) + '_Deco'
        lines, n = [], 0
        def place(var, deco, blocks):
            nonlocal n
            n += 1
            lines.extend([f'\tcompare {var}, {deco}', f'\tgoto_if_ne {base}{n}'])
            for (x, y), b in blocks:
                lines.extend(self.changeblock([str(x), str(y), str(b)], '', full))
            lines.append(f'{base}{n}:')
        for var, xy, tiles in self.DECO_TILES:
            for deco, b in tiles.items():
                place(var, deco, [(xy, b)])
        for deco, b in self.DECO_CARPETS.items():
            place('VAR_CRYSTAL_DECO_CARPET', deco,
                  [((0, 0), b), ((0, 2), b + 1), ((2, 2), b + 2), ((4, 2), b + 1)])
        return lines

    def changeblock(self, a, ins, full):
        if not self.block_metatiles:
            return self.todo_line(ins, full)
        x, y = int(self.num(a[0])), int(self.num(a[1]))
        b = int(self.num(a[2]))
        x0, y0 = x - x % 2, y - y % 2
        lines = []
        for qi, (dx, dy) in enumerate(((0, 0), (1, 0), (0, 1), (1, 1))):
            mid, solid = self.block_metatiles(b, qi)
            lines.append(f'\tsetmetatile {x0 + dx}, {y0 + dy}, {mid}, {"TRUE" if solid else "FALSE"}')
        return lines

    def trainer(self, a, full, ctx, st):
        """`trainer CLASS, ID, EVENT, seen, beaten, loss, script`."""
        cls, tid, ev, seen, beaten = a[:5]
        after = a[6] if len(a) > 6 else '0'
        key = f'{cls},{tid}'
        seen_t, beaten_t = self.text_ref(seen, full), self.text_ref(beaten, full)
        if key in self.trainer_ids and seen_t and beaten_t:
            # Emerald reads the trainer from the first command, so nothing may come before it.
            lines = [f'\ttrainerbattle_single {self.trainer_ids[key]}, {seen_t}, {beaten_t}']
            d = self.jump(after, full, ctx, st) if after != '0' else None
            return lines + ([f'\tgoto {d}'] if d else self.end_lines(ctx))
        flag = self.flag_name(ev)
        lines = ['\tfaceplayer']
        if after != '0':
            d = self.jump(after, full, ctx, st)
            if d:
                lines.append(f'\tgoto_if_set {flag}, {d}')
        if seen_t:
            lines += [f'\tmessage {seen_t}', '\twaitmessage', '\twaitbuttonpress', '\tclosemessage']
        lines += [f'\t@ TODO(trainers): trainer {cls}, {tid}', '\tcall Crystal_EventScript_BattlePlaceholder']
        if beaten_t:
            lines += [f'\tmessage {beaten_t}', '\twaitmessage', '\twaitbuttonpress', '\tclosemessage']
        lines.append(f'\tsetflag {flag}')
        self.report('Trainers', f'{full.split("@")[0]}: {cls} {tid} has no TRAINER_ id; placeholder battle')
        return lines + self.end_lines(ctx)

    def lines(self):
        out = []
        for v in self.out.values():
            out += v + ['']
        return out


def trainer_events(src, ids):
    """{EVENT_BEAT_x: TRAINER_x} for every `trainer` line in the Crystal maps."""
    out = {}
    if not ids:
        return out
    for full, body in src.blocks.items():
        for ins in body:
            if ins.startswith('trainer '):
                a = split_args(ins.split(None, 1)[1])
                if len(a) >= 3 and f'{a[0]},{a[1]}' in ids:
                    out[a[2]] = ids[f'{a[0]},{a[1]}']
    return out


def delays(n):
    out = []
    for step in (16, 8, 4, 2, 1):
        while n >= step:
            out.append(f'\tdelay_{step}')
            n -= step
    return out


PHONE_EARLY = {'JOEY': 0, 'WADE': 1, 'RALPH': 2, 'LIZ': 3, 'ANTHONY': 4, 'TODD': 5, 'GINA': 6}
_PHONE_EXT = None
PHONE_GIFT = ('BEVERLY', 'IRWIN', 'DEREK', 'KENJI')


def phone_npc_hook(const):
    """(VAR_0x8008 value, engine script) for Crystal phone contact `const`, or None."""
    global _PHONE_EXT
    if _PHONE_EXT is None:
        path = os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../src/data/crystal_phone_rematches.h')
        names = re.findall(r'\.contact\s*=\s*PHONE_CONTACT_(?:CRYSTAL_)?(\w+)', open(path).read()) if os.path.exists(path) else []
        _PHONE_EXT = {n: i for i, n in enumerate(names)}
    name = const.split('_')[-1]
    if name in PHONE_GIFT:
        return f'CRYSTAL_PHONE_GIFT_{name}', 'CrystalPhoneGiftNpcScript'
    if name in PHONE_EARLY:
        return PHONE_EARLY[name], 'CrystalPhoneNpcScript'
    if name in _PHONE_EXT:
        return _PHONE_EXT[name], 'CrystalPhoneRematchNpcScript'
    return None


def convert_chars(s):
    from crystal import convert_chars as cc
    return cc(s)


# Std scripts written by hand in data/scripts/crystal_script_support.inc
STD_OVERRIDES = {'PokecenterNurseScript', 'SmashRockScript', 'StrengthBoulderScript',
                 'BugContestResultsWarpScript'}


def write_std(src, path, **kw):
    """Translate every Crystal std script (jumpstd/callstd targets) into one file."""
    rel = 'engine/events/std_scripts.asm'
    names = [parse(i)[1][0] for i in src.blocks.get('StdScripts', []) if i.startswith('add_stdscript')]
    issues = []
    tr = Translator(src, 'Crystal_Std_', rel, report=lambda sec, line: issues.append(f'{sec}: {line}'),
                    standalone=True, **kw)
    for n in STD_OVERRIDES:
        tr.done.add(('script', n, Ctx.TOP))
        tr.done.add(('script', n, Ctx.SUB))
    for n in names:
        if n in STD_OVERRIDES:
            continue
        for ctx in (Ctx.TOP, Ctx.SUB):
            tr.want('script', n, ctx)
    # used by the hand-written bug contest ceremony (crystal_script_support.inc)
    tr.want('script', 'BugContestResults_CopyContestantsToResults', Ctx.SUB)
    tr.want('movement', 'Movement_ContestResults_WalkAfterWarp')
    tr.run()
    out = ['@ Generated by porting/crystal_port from pret/pokecrystal engine/events/std_scripts.asm.',
           '@ Maps reach these with jumpstd (goto Crystal_Std_<Name>) or callstd (call Crystal_Std_<Name>_Call).',
           '@ "@ TODO" lines keep the Crystal commands that have no equivalent yet.', '']
    out += tr.lines()
    open(path, 'w').write('\n'.join(out))
    return issues
