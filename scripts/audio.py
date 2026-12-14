"""Render twelve loop arrangements and arcade cues with additive synthesis."""
from pathlib import Path
import subprocess
import numpy as np

rate = 24000
rng = np.random.default_rng(82)


def export(path, wave):
    path = Path(path)
    path.parent.mkdir(exist_ok=True, parents=True)
    subprocess.run(['ffmpeg', '-loglevel', 'error', '-y', '-f', 'f32le', '-ar',
                    str(rate), '-ac', '1', '-i', '-', str(path)],
                   input=np.tanh(wave).astype('<f4').tobytes(), check=True)


def tune(path, root, bpm, changes, melody, style):
    tick = round(30 * rate / bpm)
    song = np.zeros(tick * 128)

    def play(step, length, pitch, vol, mode):
        idx = np.arange(round(tick * length))
        t = idx / rate
        u = idx / len(idx)
        phase = 2*np.pi*t*440*2**((pitch-69)/12)
        signal = np.sin(phase) + .24*np.sin(2*phase) + .13*np.sin(3*phase)
        if mode == 'pluck':
            signal = np.sin(phase + (style % 4)*np.sin(phase*2)*np.exp(-t*10))
        if mode == 'drum':
            signal = np.sin(300*t - 20*np.exp(-t*40))
        if mode == 'hat':
            signal = rng.normal(size=len(idx))*.45
        env = np.minimum(1, t*200)*np.exp(-u*4)*(1-u**4)
        song[(step*tick+idx) % len(song)] += signal * vol * env

    for i in range(128):
        j = i % 8
        chord = changes[(i//8) % len(changes)]
        bass = root + chord
        third = 3 if chord in (0, 5, 7) else 4
        if j in (0, 3, 6):
            play(i, 3, bass+(7 if j == 6 else 0), .22, 'bass')
        if j in (0, 5):
            for k in (0, third, 7):
                play(i, 6, bass+12+k, .067, 'keys')
        if style != 1 or i >= 64:
            if j in (0, 4, 7 if style % 2 else 5):
                play(i, 1, 0, .32, 'drum')
            play(i, .7 if j in (2,6) else .24, 0, .19 if j in (2,6) else .065, 'hat')
        note = melody[(i + (4 if 80 <= i < 96 else 0)) % len(melody)]
        if note >= 0:
            play(i, 2.4, root+24+note+(12 if i >= 96 and j > 4 else 0), .14, 'pluck')
    export(path if path.endswith('.ogg') else path+'/theme.ogg', song + .24*np.roll(song, 3*tick))


for style, args in enumerate([
    ('games/brine', 38, 88, [0,8,3,10], [7,-1,12,14,-1,15,-1,7,5,-1,3,-1,10,-1,-1,-1]),
    ('games/moth', 45, 74, [0,5,8,3], [15,14,-1,7,-1,3,-1,-1,10,-1,7,5,-1,3,-1,-1]),
    ('games/sunskip', 40, 126, [0,3,8,10], [0,7,12,-1,10,7,-1,5,3,-1,7,10,-1,14,12,-1]),
    ('games/court', 43, 118, [0,10,5,8], [12,-1,7,12,-1,3,5,7,-1,10,7,-1,5,3,-1,0]),
    ('ports/rainbow/assets', 41, 148, [0,8,5,10], [0,12,7,3,10,7,3,7,0,12,15,14,-1,10,7,-1]),
    ('ports/rink/assets/sfx', 42, 98, [3,8,10,0], [7,-1,3,7,-1,10,12,-1,15,12,-1,10,-1,7,-1,-1]),
    ('ports/road/assets/data/music', 36, 140, [0,0,8,10], [0,7,0,3,7,10,12,7,0,7,0,5,10,14,15,10]),
    ('ports/road/assets/data/music/menu', 39, 108, [0,5,10,3], [3,7,-1,5,3,-1,0,-1,7,-1,10,7,-1,12,-1,-1]),
    ('games/court/match.ogg', 38, 136, [3,5,0,10], [7,3,0,-1,5,7,10,-1,12,10,-1,5,7,3,5,-1]),
    ('games/reef', 40, 105, [0,5,3,10], [3,-1,7,3,5,7,10,-1,14,12,-1,7,3,0,7,-1]),
    ('games/sunskip/match.ogg', 45, 153, [0,8,10,5], [0,3,7,12,15,7,10,-1,3,7,10,12,14,10,7,5]),
    ('games/circuit', 36, 160, [0,7,5,10], [12,0,-1,7,12,0,3,-1,10,0,7,5,3,10,7,0]),
]):
    tune(*args, style)

for n, name in enumerate(['select.ogg', 'move_player.ogg', 'confirmation.ogg',
                          'sliding_platform.ogg', 'select_platform.ogg', 'win.wav']):
    t = np.arange(3000+n*700)/rate
    cue = .4*np.sin(2*np.pi*(220+88*n)*t*(1+t*(-1 if n%2 else 2)))*np.exp(-24*t)
    if n == 5:
        cue = np.concatenate([cue[::1], cue[::2], cue[::3], cue[::4]])
    export('ports/rink/assets/sfx/'+name, cue)
    if n == 1:
        export('ports/rainbow/assets/hit.ogg', cue)
