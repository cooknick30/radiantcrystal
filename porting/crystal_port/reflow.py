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


def _ends_box(box):
    last = re.split(r'\\[nl]', box)[-1].strip()
    return not last or re.search(r'[.!?…"\')]$|\\"$', last) is not None or _keeps_break(last)


def _join(lines):
    """Join a box's source lines into chunks that may be re-wrapped freely."""
    chunks, cur = [], ''
    for line in lines:
        line = line.strip()
        if cur and not cur.endswith('-'):
            cur += ' '
        cur += line
        if _keeps_break(line):
            chunks.append(cur)
            cur = ''
    if cur:
        chunks.append(cur)
    return chunks


def _wrap(chunk, limit):
    words, lines, cur = chunk.split(' '), [], ''
    for word in words:
        if not word:
            continue
        cand = cur + ' ' + word if cur else word
        if cur and width(cand) > limit:
            lines.append(cur)
            cur = word
        else:
            cur = cand
    lines.append(cur)
    return lines


def reflow(t, limit=BOX_WIDTH):
    """Reflow every box of t to fill the message box."""
    boxes = []
    for box in t.split('\\p'):
        # The Game Boy box was often full mid-sentence, so Crystal starts a new box
        # there. Only keep box breaks that end a sentence (or a line kept on purpose).
        if boxes and not _ends_box(boxes[-1]):
            boxes[-1] += '\\n' + box
        else:
            boxes.append(box)
    out = []
    for box in boxes:
        lines = re.split(r'\\[nl]', box)
        wrapped = []
        for chunk in _join(lines):
            wrapped += _wrap(chunk, limit)
        text = ''
        for i, line in enumerate(wrapped):
            text += ('' if i == 0 else '\\n' if i == 1 else '\\l') + line
        out.append(text)
    return '\\p'.join(out)


def overflows(t, limit=BOX_WIDTH):
    """Lines of t wider than the box (for checks)."""
    return [l for l in re.split(r'\\[nlp]', t) if width(l) > limit]
