#!/usr/bin/env python3
"""Convert Pokemon Red/Blue/Yellow music (pret/pokered or pret/pokeyellow asm)
into the GBS song format of Pokemon Origin Jade (sound/songs/gbs/music/*.s,
macros in asm/macros/gbs.inc, engine src/gbs.c, a port of the pokecrystal
audio engine).

Usage:
  python3 -I tools/pokered2gbs.py --src <pret/pokered checkout> --song PalletTown \
      --out sound/songs/gbs/music/gbs_rb_pallettown.s
  python3 -I tools/pokered2gbs.py --src ... --all --outdir DIR      (every song)
  python3 -I tools/pokered2gbs.py --src ... --list                  (song list)
  python3 -I tools/pokered2gbs.py --src ... --fanfares --outdir DIR (the sound
      effects that Gen 1 plays as fanfares, see FANFARES)

Optional alternate entry points (Gen 1 starts some songs at another label):
  --alt Cities1Slow=1:Music_Cities1_Ch1_AlternateTempo
  makes an extra header gbs_rb_cities1slow_Header whose channel 1 starts at
  that label and whose other channels are the normal ones.

Command mapping (Gen 1 -> this repo):
  note/rest/octave/note_type/drum_speed/duty_cycle/vibrato/tempo/volume/
  duty_cycle_pattern/sound_call/sound_loop/sound_ret/pitch_sweep  same macro
  note X#                -> note Xs
  drum_note i, len       -> note k, len   with toggle_noise <kit> at channel 4 start
                            (Gen 1 noise instruments 1-19 are byte identical to
                            the Crystal drum kits 0, 1 and 2, see KITS)
  toggle_perfect_pitch   -> pitch_offset 1 / pitch_offset 0 (alternating)
  pitch_slide l, o, p    -> raw bytes (repo macro uses Crystal pitch numbering)
  stereo_panning l, r    -> per channel stereo_panning (Gen 1 mask is global)
  execute_music          -> dropped (only matters on SFX channels)
  tempo on an SFX channel -> dropped; Gen 1 always runs SFX channels at
                            tempo 256 (Audio1_SetSfxTempo), so every fanfare
                            starts with tempo 256 and volume 7, 7
  SFX channels 5-8       -> GB channels 1-4 (gbs_switch 0-3): a fanfare plays on
                            its own player while the BGM is stopped
  note_type on ch3 with wave 5 -> wave pattern 10 (bank 1 data, Lavender) or
                            15/16 (bank 3/2 data, must exist in src/data/gbs.h)
"""
import argparse
import os
import re
import sys

NOTE_MAP = {'C_': 'C_', 'C#': 'Cs', 'D_': 'D_', 'D#': 'Ds', 'E_': 'E_', 'F_': 'F_',
            'F#': 'Fs', 'G_': 'G_', 'G#': 'Gs', 'A_': 'A_', 'A#': 'As', 'B_': 'B_'}

# Crystal drum kits as in src/data/gbs.h sNoiseDataGroup0..2, expressed as
# Gen 1 noise instrument numbers (index 1..12). Verified byte for byte against
# pokered audio/sfx/noise_instrumentNN_1.asm.
KITS = {
    0: [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12],
    1: [8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19],
    2: [1, 17, 18, 19, 5, 6, 7, 8, 9, 10, 11, 12],
}

# Gen 1 "wave 5" is not a real instrument, it reads bytes that follow the
# table in each audio bank. Bank 1 bytes equal repo pattern 10.
WAVE5_BY_BANK = {1: 10, 2: 16, 3: 15}
EXTRA_WAVES = {
    15: "0x21, 0xE2, 0x33, 0x28, 0xE1, 0x22, 0xFF, 0x22, 0xF7, 0x24, 0x22, 0xF7, 0x34, 0x24, 0xF7, 0x44",  # bank 3, Pokemon Tower
    16: "0xEC, 0x02, 0x20, 0x91, 0x07, 0xC0, 0x20, 0x81, 0x07, 0xD0, 0x20, 0x91, 0x07, 0xC0, 0x2C, 0xA1",  # bank 2, unused by music
}


# Gen 1 sound effects that the game plays as fanfares: pokered SFX name -> file
# name (gbs_rb_sfx_<name>.s). Item, key item, level up and dex rating exist
# once per audio bank with the same notes; the overworld bank 1 copy is used.
FANFARES = [
    ('Level_Up', 'levelup'),             # bank 2 (battle), the only copy
    ('Get_Item1_1', 'getitem1'),         # item, TM
    ('Get_Item2_1', 'getitem2'),         # evolution done (engine/pokemon/evos_moves.asm)
    ('Get_Key_Item_1', 'getkeyitem'),
    ('Pokedex_Rating_1', 'pokedexrating'),
    ('Caught_Mon', 'caughtmon'),
    ('Pokeflute', 'pokeflute'),          # channel 3 only, the overworld flute
]


def num(tok):
    tok = tok.strip()
    tok = re.sub(r'%([01]+)', r'0b\1', tok)
    tok = re.sub(r'\$([0-9A-Fa-f]+)', r'0x\1', tok)
    return tok


def ival(tok):
    return int(eval(num(tok), {"__builtins__": {}}))  # only digits and 0x/0b literals reach here


def read_headers(src):
    songs = {}
    for bank in (1, 2, 3):
        path = os.path.join(src, 'audio', 'headers', 'musicheaders%d.asm' % bank)
        if not os.path.exists(path):
            continue
        cur = None
        for line in open(path):
            line = line.split(';')[0].rstrip()
            m = re.match(r'^(Music_\w+)::', line)
            if m:
                cur = m.group(1)[len('Music_'):]
                songs[cur] = {'bank': bank, 'channels': []}
                continue
            m = re.match(r'\s*channel\s+(\d+),\s*(\w+)', line)
            if m and cur:
                songs[cur]['channels'].append((int(m.group(1)), m.group(2)))
    return songs


def read_sfx_headers(src):
    sfx = {}
    for bank in (1, 2, 3):
        path = os.path.join(src, 'audio', 'headers', 'sfxheaders%d.asm' % bank)
        if not os.path.exists(path):
            continue
        cur = None
        for line in open(path):
            line = line.split(';')[0].rstrip()
            m = re.match(r'^SFX_(\w+)::', line)
            if m:
                cur = m.group(1)
                sfx[cur] = {'bank': bank, 'channels': [], 'sfx': True}
                continue
            m = re.match(r'\s*channel\s+(\d+),\s*(\w+)', line)
            if m and cur:
                sfx[cur]['channels'].append((int(m.group(1)), m.group(2)))
    return sfx


def music_files(src):
    d = os.path.join(src, 'audio', 'music')
    return [os.path.join(d, f) for f in sorted(os.listdir(d)) if f.endswith('.asm')]


def sfx_files(src):
    d = os.path.join(src, 'audio', 'sfx')
    return [os.path.join(d, f) for f in sorted(os.listdir(d)) if f.endswith('.asm')]


def label_index(src):
    """global label -> file path"""
    idx = {}
    for f in music_files(src) + sfx_files(src):
        for line in open(f):
            m = re.match(r'^((?:Music|SFX)_\w+)::?', line)
            if m:
                idx[m.group(1)] = f
    return idx


def conv_label(name):
    if name.startswith('Music_'):
        return 'gbs_rb_' + name[len('Music_'):]
    if name.startswith('SFX_'):
        return 'gbs_rb_sfx_' + name[len('SFX_'):]
    return name


class Converter:
    def __init__(self, song, info, warn):
        self.song = song
        self.info = info
        self.bank = info['bank']
        self.warn = warn
        # SFX channels 5-8 become GB channels 1-4 (see the module doc)
        self.sfx = info.get('sfx', False)
        self.shift = 4 if self.sfx and min(ch for ch, _ in info['channels']) >= 5 else 0
        self.first_label = info['channels'][0][1]
        self.chan_of_label = {lab: ch - self.shift for ch, lab in info['channels']}
        self.perfect = {}
        self.kit = None
        self.waves_used = set()

    def pick_kit(self, text):
        drums = sorted(set(int(x) for x in re.findall(r'^\s*drum_note\s+(\d+)', text, re.M)))
        if not drums:
            return None
        for k in (0, 1, 2):
            if set(drums) <= set(KITS[k]):
                return k
        self.warn('%s: drum instruments %s fit no Crystal kit, add a new noise group' % (self.song, drums))
        return 0

    def convert_file(self, path, out, entry_prologue):
        text = open(path).read()
        self.kit = self.pick_kit(text) if self.kit is None else self.kit
        glob = None
        chan = None
        for raw in text.splitlines():
            line, _, comment = raw.partition(';')
            line = line.rstrip()
            cmt = ('\t@' + comment) if comment.strip() else ''
            if not line.strip():
                out.append(raw.strip() and ('\t@' + comment) or '')
                continue
            m = re.match(r'^((?:Music|SFX)_\w+)::?$', line.strip())
            if m:
                glob = m.group(1)
                if glob in self.chan_of_label:
                    chan = self.chan_of_label[glob]
                elif glob in entry_prologue:
                    chan = entry_prologue[glob]
                else:
                    mm = re.search(r'_Ch(\d)', glob)
                    if mm:
                        chan = int(mm.group(1)) - self.shift
                if glob in self.chan_of_label or glob in entry_prologue:
                    c = chan
                    out.append('%s_gbs:' % conv_label(glob))
                    out.append('\tgbs_switch %d' % (c - 1))
                    if self.sfx and glob == self.first_label:
                        out.append('\ttempo 256\t@ Gen 1 SFX tempo')
                        out.append('\tvolume 7, 7')
                    if c == 4 and self.kit is not None:
                        out.append('\ttoggle_noise %d\t@ Crystal drum kit %d = Gen 1 instruments %s' % (self.kit, self.kit, KITS[self.kit]))
                self.perfect[chan] = False
                out.append('%s:%s' % (conv_label(glob), cmt))
                continue
            m = re.match(r'^(\.\w+):$', line.strip())
            if m:
                out.append('%s%s:%s' % (conv_label(glob), m.group(1), cmt))
                continue
            out.append(self.convert_cmd(line.strip(), glob, chan) + cmt)

    def ref(self, tok, glob):
        tok = tok.strip()
        if tok.startswith('.'):
            return conv_label(glob) + tok
        return conv_label(tok)

    def convert_cmd(self, line, glob, chan):
        parts = line.split(None, 1)
        cmd = parts[0]
        args = [a.strip() for a in parts[1].split(',')] if len(parts) > 1 else []
        if cmd == 'note':
            return '\tnote %s, %s' % (NOTE_MAP[args[0]], args[1])
        if cmd == 'tempo' and self.sfx:
            return '\t@ tempo %s (Gen 1 SFX channels always run at tempo 256)' % ', '.join(args)
        if cmd == 'volume' and self.sfx:
            return '\t@ volume %s (set at the start)' % ', '.join(args)
        if cmd in ('rest', 'octave', 'drum_speed', 'duty_cycle', 'tempo'):
            return '\t%s %s' % (cmd, ', '.join(num(a) for a in args))
        if cmd == 'note_type':
            if chan == 3 and len(args) == 3:
                wave = ival(args[2])
                if wave >= 5:
                    wave = WAVE5_BY_BANK[self.bank]
                    self.waves_used.add(wave)
                return '\tnote_type %s, %s, %d' % (num(args[0]), num(args[1]), wave)
            return '\tnote_type %s' % ', '.join(num(a) for a in args)
        if cmd in ('vibrato', 'volume', 'duty_cycle_pattern', 'pitch_sweep'):
            return '\t%s %s' % (cmd, ', '.join(num(a) for a in args))
        if cmd == 'drum_note':
            inst, length = ival(args[0]), args[1]
            k = KITS[self.kit].index(inst) + 1
            return '\tnote %d, %s\t@ Gen 1 drum %d' % (k, length, inst)
        if cmd == 'toggle_perfect_pitch':
            self.perfect[chan] = not self.perfect.get(chan, False)
            return '\tpitch_offset %d\t@ toggle_perfect_pitch' % (1 if self.perfect[chan] else 0)
        if cmd == 'pitch_slide':
            length, octv, pitch = ival(args[0]), ival(args[1]), NOTE_MAP[args[2]]
            return '\t.byte _pitch_slide, %d, ((8 - %d) << 4) | %s\t@ pitch_slide %s' % (length - 1, octv, pitch, ', '.join(args))
        if cmd == 'stereo_panning':
            lmask, rmask = ival(args[0]), ival(args[1])
            bit = 1 << (chan - 1)
            self.warn('%s: stereo_panning is global in Gen 1, applied to channel %d only' % (self.song, chan))
            return '\tstereo_panning %s, %s\t@ Gen 1 global mask %s' % (
                'TRUE' if lmask & bit else 'FALSE', 'TRUE' if rmask & bit else 'FALSE', ', '.join(args))
        if cmd == 'execute_music':
            return '\t@ execute_music (no effect on music channels)'
        if cmd == 'sound_call':
            return '\tsound_call %s' % self.ref(args[0], glob)
        if cmd == 'sound_loop':
            return '\tsound_loop %s, %s' % (num(args[0]), self.ref(args[1], glob))
        if cmd == 'sound_ret':
            return '\tsound_ret'
        self.warn('%s: unknown command %r' % (self.song, line))
        return '\t@ UNCONVERTED ' + line


def header_lines(name, labels):
    hl = 'gbs_rb_%s_Header' % name.lower()
    out = ['', '\t.align 4', '\t.global %s' % hl, '%s:' % hl,
           '\t.byte %d\t@ NumTrks' % len(labels), '\t.byte 0\t@ NumBlks', '\t.byte 0\t@ Priority', '\t.byte 0\t@ Reverb', '',
           '\t.int voicegroup000', '']
    out += ['\t.int %s_gbs' % conv_label(lab) for lab in labels]
    return out


def convert_song(src, songs, idx, song, alts, warn, name=None):
    info = songs[song]
    name = name or song
    conv = Converter(song, info, warn)
    files = []
    for _, lab in info['channels']:
        f = idx.get(lab)
        if f is None:
            raise SystemExit('label %s not found' % lab)
        if f not in files:
            files.append(f)
    entry_prologue = {}
    alt_headers = []
    for altname, spec in alts:
        labels = [lab for _, lab in info['channels']]
        for item in spec.split(','):
            c, lab = item.split(':')
            entry_prologue[lab] = int(c)
            labels[int(c) - 1] = lab
            if idx.get(lab) not in files:
                files.append(idx[lab])
        alt_headers.append((altname, labels))
    kind = 'sound effect' if info.get('sfx') else 'music'
    out = ['\t.include "asm/macros.inc"', '',
           '@ Pokemon Red/Blue %s "%s" (audio bank %d), converted from pret %s' % (
               kind, song, info['bank'], ', '.join(os.path.relpath(f, src) for f in files)),
           '@ by pokered2gbs.py. Do not edit by hand, convert again instead.', '',
           '\t.section .rodata', '\t.align 1', '']
    for f in files:
        conv.convert_file(f, out, entry_prologue)
    out += header_lines(name, [lab for _, lab in info['channels']])
    for altname, labels in alt_headers:
        out += header_lines(altname, labels)
    # verify every referenced label is defined
    defined = set(re.findall(r'^([\w.]+):', '\n'.join(out), re.M))
    for m in re.finditer(r'(?:sound_call|sound_loop \w+,|\.int)\s+(gbs_rb_[\w.]+)', '\n'.join(out)):
        if m.group(1) not in defined:
            warn('%s: label %s used but not defined (cross song reference)' % (song, m.group(1)))
    return '\n'.join(out) + '\n', conv.waves_used, conv.kit


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--src', required=True)
    ap.add_argument('--song')
    ap.add_argument('--out')
    ap.add_argument('--all', action='store_true')
    ap.add_argument('--outdir')
    ap.add_argument('--list', action='store_true')
    ap.add_argument('--alt', action='append', default=[])
    ap.add_argument('--fanfares', action='store_true')
    a = ap.parse_args()
    songs = read_headers(a.src)
    idx = label_index(a.src)
    warnings = []
    warn = warnings.append
    if a.fanfares:
        sfx = read_sfx_headers(a.src)
        for s, name in FANFARES:
            text, _, _ = convert_song(a.src, sfx, idx, s, [], warn, name='sfx_' + name)
            path = os.path.join(a.outdir, 'gbs_rb_sfx_%s.s' % name)
            open(path, 'w').write(text)
            print('%s -> %s' % (s, path))
        for w in warnings:
            print('WARNING', w, file=sys.stderr)
        return
    if a.list:
        for s, i in songs.items():
            print('%-22s bank %d  %d ch' % (s, i['bank'], len(i['channels'])))
        return
    alts = [tuple(x.split('=', 1)) for x in a.alt]
    todo = list(songs) if a.all else [a.song]
    for s in todo:
        text, waves, kit = convert_song(a.src, songs, idx, s, alts if not a.all else [], warn)
        path = a.out if not a.all else os.path.join(a.outdir, 'gbs_rb_%s.s' % s.lower())
        open(path, 'w').write(text)
        extra = [w for w in waves if w in EXTRA_WAVES]
        print('%s -> %s  kit=%s  extra_waves=%s' % (s, path, kit, extra))
    for w in warnings:
        print('WARNING', w, file=sys.stderr)


if __name__ == '__main__':
    main()
