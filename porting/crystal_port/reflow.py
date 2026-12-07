"""Reflow Crystal text (written for the Game Boy's 18-character text box) to fill
Emerald's message box, measured in pixels with the game's own message font.

Text is in this engine's .string syntax: \\n (second line of the box), \\l (scroll
a line), \\p (new box), {PLACEHOLDERS} and escaped quotes. Boxes (\\p) are kept.
Inside a box the lines are joined and re-wrapped, except for breaks that look
intentional: after a line that is only an ellipsis or dots, and after a line
ending in a colon (a list or a sign's heading follows).
"""
import os
import re

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))

# Emerald's standard message box: window 26 tiles wide (208 px), text from x = 0.
# The "more text" arrow is printed right after the last character, so leave room
# for it. Font 2's widths already include the gap between letters (measured in game).
BOX_WIDTH = 198
LETTER_SPACING = 0
# Widest text a placeholder can expand to (names are up to 7 characters; string
# buffers hold item, move and Pokémon names).
PLACEHOLDER_WIDTH = {'PLAYER': 7 * 6, 'RIVAL': 7 * 6, 'STR_VAR_1': 12 * 6, 'STR_VAR_2': 12 * 6,
                     'STR_VAR_3': 12 * 6}

_widths = None
_charmap = None


def _load():
    global _widths, _charmap
    if _widths is not None:
        return
    _widths = []
    for line in open(os.path.join(ROOT, 'graphics/fonts/font2_latin_widths.inc')):
        _widths += [int(v) for v in re.findall(r'\d+', line.split('@')[0])]
    _charmap = {}
    for line in open(os.path.join(ROOT, 'charmap.txt'), encoding='utf-8'):
        m = re.match(r"^'(\\?.)'\s*=\s*([0-9A-Fa-f]{2})\s*(@.*)?$", line.strip())
        if m:
            ch = m.group(1)[-1] if m.group(1).startswith('\\') else m.group(1)
            _charmap.setdefault(ch, int(m.group(2), 16))


def tokens(s):
    """Split .string text into printable characters and {placeholders}."""
    out, i = [], 0
    while i < len(s):
        if s[i] == '{':
            j = s.index('}', i)
            out.append(s[i:j + 1])
            i = j + 1
        elif s[i] == '\\' and i + 1 < len(s):
            out.append(s[i:i + 2])
            i += 2
        else:
            out.append(s[i])
            i += 1
    return out


def width(s):
    """Pixel width of a single line of .string text in the message font."""
    _load()
    w = 0
    for t in tokens(s):
        if t.startswith('{'):
            w += PLACEHOLDER_WIDTH.get(t[1:-1], 0)
            continue
        ch = t[-1] if t.startswith('\\') else t
        b = _charmap.get(ch)
        w += (_widths[b] if b is not None and b < len(_widths) else 6) + LETTER_SPACING
    return w


def _keeps_break(line):
    plain = line.strip()
    return (not plain or re.fullmatch(r'[.…!?\s]+', plain) is not None or plain.endswith(':'))


# Word parts that never stand as half of a hyphenated compound.
_PREFIXES = {'com', 'con', 'de', 'dis', 'en', 'ex', 'im', 'in', 'per', 'pre', 'pro', 're', 'un'}
_SUFFIXES = {'ed', 'ence', 'ences', 'er', 'ers', 'est', 'ing', 'ings', 'less', 'lings', 'ly', 'ment',
             'ments', 'ness', 'tion', 'tions'}


def _join(lines, vocab):
    """Join source lines into chunks that may be re-wrapped freely."""
    return [c for c, _ in _join_breaks([(l, '') for l in lines], vocab)]


def _join_breaks(src, vocab):
    """Like _join, for (line, break after it) pairs; returns (chunk, break after it)."""
    chunks, cur = [], ''
    for line, brk in src:
        line = line.strip()
        if cur.endswith('-') and line[:1].isalpha():
            # A word the Game Boy split across lines ("effec-" + "tive"): rejoin it,
            # unless it reads as a real compound (both halves are words, the joined
            # word never appears) such as "far-off".
            head = re.search(r'([A-Za-z]+)-$', cur)
            tail = re.match(r'[A-Za-z]+', line)
            if head and tail and head.group(1)[-1:].isupper() == tail.group(0)[:1].isupper():
                h, w = head.group(1).lower(), tail.group(0).lower()
                if (h + '-' + w) not in vocab and ((h + w) in vocab or not (h in vocab and w in vocab)
                                                   or h in _PREFIXES or w in _SUFFIXES):
                    cur = cur[:-1]
        elif cur and not cur.endswith('-'):
            cur += ' '
        cur += line
        if _keeps_break(line):
            chunks.append((cur, brk))
            cur = ''
    if cur:
        chunks.append((cur, ''))
    return chunks


def _words(chunk):
    """Words to wrap, as (text, space before it). A hyphenated word may wrap after a hyphen."""
    out = []
    for word in chunk.split(' '):
        parts = re.findall(r'[^-]+-|[^-]+$|-', word) if '-' in word and '{' not in word else [word]
        for i, part in enumerate(p for p in parts if p):
            out.append((part, i == 0))
    return [(w, sp) for w, sp in out if w]


def _wrap(chunk, limit):
    lines, cur = [], ''
    for word, space in _words(chunk):
        cand = cur + (' ' if space and cur else '') + word
        if cur and width(cand) > limit:
            lines.append(cur)
            cur = word
        else:
            cur = cand
    lines.append(cur)
    return lines


def vocabulary(texts):
    """Lower-case words (and one-line hyphenated compounds) used in texts, to tell a word
    the Game Boy split across lines from a hyphenated one."""
    words = set()
    for t in texts:
        t = re.sub(r'\\[nlp]|\{[^}]*\}', ' ', t)
        words.update(w.lower() for w in re.findall(r'(?<![A-Za-z-])[A-Za-z]+(?![A-Za-z-])', t))
        # hyphenated words written on one line are real compounds
        words.update(w.lower() for w in re.findall(r'(?<![A-Za-z-])[A-Za-z]+-[A-Za-z]+(?![A-Za-z-])', t))
    return words


def _ends_sentence(line):
    return re.search(r'[.!?…"\')]$|\\"$', line.strip()) is not None


def reflow(t, limit=BOX_WIDTH, vocab=frozenset()):
    """Refill t's lines to the message box and re-paginate it.

    All of a text's lines and boxes are one flow. Lines are filled to the box
    width; after two lines a new box starts (\\p) where the last line ends a
    sentence, otherwise the text scrolls on (\\l), as Emerald's own text does.
    Breaks kept on purpose (an ellipsis-only line, a line ending in a colon)
    stay line breaks, and a box break right after one stays a box break.
    """
    # Source lines with the break that followed each; Crystal's boxes are joined too.
    parts = re.split(r'(\\[nlp])', t)
    src = [(parts[i], parts[i + 1] if i + 1 < len(parts) else '') for i in range(0, len(parts), 2)]
    lines, hard = [], []  # wrapped lines; hard[i]: a box break must follow line i
    for chunk, brk in _join_breaks(src, vocab):
        lines += _wrap(chunk, limit)
        hard += [False] * (len(lines) - len(hard))
        if brk == '\\p' and _keeps_break(chunk):
            hard[-1] = True
    text, in_box = '', 0
    for i, line in enumerate(lines):
        if i == 0:
            in_box = 1
        elif hard[i - 1] or (in_box >= 2 and _ends_sentence(lines[i - 1])):
            text += '\\p'
            in_box = 1
        elif in_box == 1:
            text += '\\n'
            in_box = 2
        else:
            text += '\\l'
        text += line
    return text


def overflows(t, limit=BOX_WIDTH):
    """Lines of t wider than the box (for checks)."""
    return [l for l in re.split(r'\\[nlp]', t) if width(l) > limit]
