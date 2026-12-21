"""Synthesize the two rescue scores. Run from the repository root."""
import numpy as np
from audio import rate, export


def arrangement(name, bpm, bars):
    random = np.random.default_rng(717)
    beat = round(rate * 60 / bpm)
    music = np.zeros(beat * bars * 4)
    returns = np.zeros_like(music)

    def play(start, length, pitch, gain, voice):
        i = np.arange(round(length * beat))
        t = i / rate
        u = i / len(i)
        phase = 2 * np.pi * 440 * 2 ** ((pitch - 69) / 12) * t
        attack, release = .016, .14
        if voice == 'choir':
            attack, release = .94, .58
            bend = .34 * np.sin(t * 3.1)
            sound = (np.sin(phase + bend) + np.sin(phase * 1.0049 - bend)
                     + .16 * np.sin(phase * 1.997)) * .42
        elif voice == 'glass':
            sound = np.sin(phase + 1.7 * np.exp(-3*t) * np.sin(phase * 2.414))
            sound *= np.exp(-1.63*t)
        elif voice == 'cello':
            attack, release = .24, .32
            bow = phase + .12 * np.sin(t * 28)
            sound = sum(np.sin(bow * h) / h**1.4 for h in range(1, 7))
        elif voice == 'drum':
            attack = .003
            sound = (np.sin(2*np.pi*(55*t - 2.6*np.exp(-25*t))) +
                     .12 * random.standard_normal(len(t))) * np.exp(-5*t)
        elif voice == 'horn':
            attack = .105
            sound = np.sin(phase + .34*np.sin(phase)*np.sin(np.pi*u)) + .33*np.sin(phase*2)
        else:
            attack, release = .01, .05
            sound = (np.sin(phase) + .42*np.sin(phase*2.008)) * np.exp(-6*t)
        signal = (gain * sound * np.minimum(1,t/attack)
                  * np.minimum(1,(1-u)*len(i)/rate/release))
        indices = (round(start * beat) + i) % len(music)
        music[indices] += signal
        if voice in ('glass','horn','choir'):
            returns[indices] += signal

    if name == 'brine':
        for bar, root in enumerate([33,33,29,29,26,26,32,32,33,33,36,36,29,29,28,28]):
            start = bar * 4
            play(start-.42, 5.2, root, .077, 'cello')
            play(start-.23, 5.8, root+19, .05, 'choir')
            play(start+.6, 4.5, root+(13 if bar in (6,7,14,15) else 15), .028, 'choir')
            if bar % 4 in (0,3):
                play(start + .35, 4, root+36, .058, 'glass')
                play(start + 2.1, 4, root+31, .039, 'glass')
            if bar >= 8:
                play(start, 1.5, 0, .098, 'drum')
                play(start+.52, 1, 0, .052, 'drum')
    else:
        for bar in range(32):
            start = bar*4
            root = [38,34,41,36,38,34,31,33][bar%8]
            third = 3 if root in (38,31) else 4
            play(start,4.1,root,.105,'cello')
            for h in (7,12+third,19):
                play(start-.35,4.9,root+h,.044,'choir')
            for j, h in enumerate([12,19,12+third,24,19,12+third,7,19]):
                if bar % 8 != 7 or j < 4:
                    play(start+j*.5,.68,root+h,.07 if j%3 else .104,'pluck')
            if bar < 16 or bar >= 24:
                for j in ([0, 1.5, 3] if bar%2 else [0, 2, 2.75]):
                    play(start+j,1.2,0,.165 if j == 0 else .095,'drum')
            phrase = [(0,2,19),(2.5,1.5,24)] if bar%2 == 0 else [(0,3.4,12+third)]
            for offset,duration,h in phrase:
                play(start+offset,duration,root+h,.082,'glass' if 16<=bar<24 else 'horn')
    for n, delay in enumerate([.375,.75,1.125,1.5,2.25]):
        music += np.roll(returns, round(delay*beat)) * .29 * .72**n
    export('games/'+name+'/story.ogg', music)


if __name__ == '__main__':
    arrangement('brine', 56, 16)
    arrangement('sunskip', 108, 32)
