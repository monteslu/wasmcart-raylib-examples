"""Render original loop arrangements and arcade cues with additive synthesis."""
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


def classics():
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


# Each phrase is eight eighth notes in the tonic's natural minor scale.
# The final two bars of each section answer the motif in a new register.
scores = {
    'hydra': (39, 142, '03605243', ['0-0--4--','-620-4--','0-2-3-6-','--5-120-'], 'abyss'),
    'palm': (43, 96, '03650245', ['-4-2-6-5','3-4--2--','02-5--4-','---2-0--'], 'keys'),
    'breaks': (34, 164, '00620533', ['4--4---6','------20','2--3----','-064-2--'], 'breaks'),
    'hydro': (42, 125, '03642513', ['4-62-451','-4421-2-','6-45-432','-120-41-'], 'surf'),
    'neon': (38, 111, '05230625', ['0--42--1','-6--4-21','4--6-5-4','32-12---'], 'analog'),
    'wildwood': (45, 94, '25362103', ['2-4-5--4','-2-1-04-','6-54-2--','14--21--'], 'wood'),
    'crystal': (39, 71, '03605243', ['0----4--','-65-----','2---3--6','--5-1---'], 'glass'),
    'starbreaker': (40, 137, '05036234', ['0-004--2','6-6--54-','2-32-6-4','-54-321-'], 'orbit'),
    'ironworks': (37, 103, '01035314', ['04--0-1-','0--621--','-14-34--','1-03-1--'], 'steel'),
}


def score_game(name):
    root, bpm, chords, phrases, style = scores[name]
    step = round(rate*30/bpm)
    mix = np.zeros(32*8*step)
    echo = np.zeros_like(mix)
    scale = (0, 2, 4, 5, 7, 9, 11) if style=='keys' else (0, 2, 3, 5, 7, 8, 10)
    rand = np.random.default_rng(root)
    def key(degree):
        return root+scale[degree % 7]+12*(degree//7)

    def event(at, duration, degree, gain, voice):
        idx = np.arange(round(duration*step))
        t = idx/rate
        sec = duration*step/rate
        phase = 2*np.pi*440*2**((key(degree)-69)/12)*t
        attack, release = .006, min(.12, sec*.43)
        bus = mix
        if voice == 'bass':
            note = np.sin(phase)+.26*np.sin(2*phase)+.14*np.sin(3*phase)*np.exp(-t*6)
        elif voice == 'rhodes':
            attack, release = .004, .083
            note = np.sin(phase+.63*np.sin(2*phase)*np.exp(-9*t))
            note += .17*np.sin(4.02*phase)*np.exp(-11*t)
            note *= np.exp(-4*t)
        elif voice == 'reese':
            attack = .035
            note = np.tanh(1.6*(np.sin(phase)+np.sin(phase*.985)))
            note += .28*np.sin(phase*2+.65*np.sin(t*27))
        elif voice == 'wash':
            attack, release = .36, .85
            note = (np.sin(phase)+np.sin(phase*1.003)+np.sin(phase*.998))/3
            note += .085*np.sin(phase*2+.7*np.sin(3*t))
        elif voice == 'kick':
            note = np.sin(310*t-18*np.exp(-52*t))*np.exp(-12*t)
            attack = .001
        elif voice in ('snare','hat','brush'):
            noise = rand.standard_normal(len(t))
            note = np.diff(noise,prepend=0)*.34
            if voice != 'hat':
                note += .25*np.sin(1180*t)*np.exp(-22*t)+noise*.28
            note *= np.exp(-t*({'snare':19,'hat':46,'brush':12}[voice]))
        else:
            bus = echo
            attack = .009 if style!='orbit' else .042
            d = np.exp(-t*(2.7 if style!='glass' else 1.2))
            note = np.sin(phase+.012*np.sin(35*t))
            if style=='steel': note += .52*np.sin(2.71*phase)*d+.24*np.sin(4.08*phase)*d*d
            if style=='wood': note += .28*np.sin(2*phase)*d+.16*np.sin(4*phase)*d*d
            if style=='analog': note += .55*np.sin(phase*1.005)+.22*np.sin(phase*2.01)
            if style=='surf': note = np.sin(phase+.9*d*np.sin(phase*2))+.2*np.sin(2*phase)
            if style=='glass': note += .21*np.sin(3.006*phase)+.09*np.sin(5*phase)
            if style=='orbit': note += .48*np.sin(.996*phase)+.27*np.sin(phase*2)
            note *= d
        env = np.minimum(1,t/attack)*np.minimum(1,(sec-t)/release)
        bus[(idx+round(at*step)) % len(mix)] += gain*note*env

    quiet = style in ('wood','glass')
    for bar in range(32):
        base = bar*8
        chord = int(chords[bar%8])
        section = bar//8
        chord += -7 if chord > 4 else 0
        if style == 'abyss':
            # Dark counterpoint to the 71 BPM exploration theme. The bass
            # follows the chamber progression at double time.
            for k in (0,2,4):
                event(base+.08*k,9,chord+k+7,.067,'wash')
            for k in (0,3,6):
                event(base+k,1.6,0,.26,'kick')
                event(base+k,1.3,chord,.14,'reese')
                event(base+k+1,.65,chord+4,.095,'bass')
            for k in (2,4.5,7.5):
                event(base+k,.75,0,.128,'brush')
            if section!=2:
                for k,c in enumerate(phrases[bar%4]):
                    if c!='-': event(base+k,1.87,int(c)+14,.09,'glass')
            continue
        if style == 'keys':
            # Offbeat electric-piano sevenths over syncopated bass and rim taps.
            for k in (1, 3.33, 5, 7.12):
                for j in (0,2,4,6):
                    event(base+k+.016*j,1.45,chord+j+7,.085,'rhodes')
            for k,deg in ((0,0),(2.5,4),(4,7),(6.5,4)):
                event(base+k,1.65,chord+deg,.17,'bass')
            for k in (0,3,5.5):
                event(base+k,1.3,0,.21,'kick')
                event(base+k+1.45,1,0,.1,'brush')
            for k in range(8):
                event(base+k+.13*(k%2),.4,0,.035,'hat')
            if section!=2:
                for k,c in enumerate(phrases[bar%4]):
                    if c!='-': event(base+k+.12*(k%2),2,int(c)+14,.11,'wood')
            continue
        if style == 'breaks':
            # A two-bar broken beat with ghost snares, bass drops and half-time bridges.
            for k in ([0,5] if section==2 else [0,1.5,5] if bar%2 else [0,3.5,5.5]):
                event(base+k,1.3,0,.28,'kick')
            for k in ([4] if section==2 else [2,6]):
                event(base+k,1,0,.21,'snare')
                event(base+k-.5,.45,0,.052,'snare')
            for k in range(16):
                event(base+k*.5,.42,0,.028 if k%2 else .054,'hat')
            if bar%8!=7:
                event(base,3.5,chord,.16,'reese')
                event(base+4.5,2.5,chord+(7 if bar%2 else 2),.14,'reese')
            for k in (0,2,4):
                event(base,8,chord+k+7,.052,'wash')
            for k,c in enumerate(phrases[bar%4]):
                if c!='-': event(base+k,1.65,int(c)+14,.11,'steel')
            continue
        for k in (0,2,4,8 if quiet else 6):
            event(base+k*.017,10,chord+k+7,.058,'wash')
        pattern = [0,5] if quiet else [0,3,4.5,6] if style in ('steel','surf') else [0,1.5,3,4,6,7]
        for i,start in enumerate(pattern):
            event(base+start,2.7 if quiet else 1.1,chord+(7 if i%3==1 else 0),.13,'bass')
        if section != 2 or bar%8>=4:
            for k in ([0] if quiet else [0,3.5,5] if style=='steel' else [0,2,4,6]):
                event(base+k,1.3,0,.14 if quiet else .27,'kick')
            for k in ([4] if quiet else [2,6]):
                event(base+k,1,0,.09 if quiet else .17,'brush' if quiet else 'snare')
            for k in range(1,8,2):
                event(base+k+.03,.5,0,.03 if quiet else .07,'hat')
        pattern=phrases[(bar+section)%4]
        for j,char in enumerate(pattern):
            if char=='-' or (bar%8==7 and j>3): continue
            deg=int(char)+(2 if bar%8 in (5,6) else 0)
            event(base+j+.05*(j%2),3.4 if quiet else 2,deg+14,.094,style)
        if section in (1,3):
            for j,k in enumerate((4,2,0,2)):
                event(base+2*j+.5,1.6,chord+14+k,.044,style)
    mix += echo + .26*np.roll(echo,3*step)+.12*np.roll(echo,5*step)
    path = 'games/neon/'+name+'.ogg' if name in ('breaks','palm') else 'games/'+name+'/theme.ogg'
    if name == "hydra": path = "games/crystal/hydra.ogg"
    export(path, mix)


if __name__ == '__main__':
    import sys
    if len(sys.argv)==1:
        classics()
    for game in sys.argv[1:] or scores:
        score_game(game)
