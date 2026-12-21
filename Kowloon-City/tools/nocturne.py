"""九龍夜雨 / Night Rain in Kowloon. Original score and offline instrument render.
Python 3, numpy, scipy, ffmpeg (libvorbis and libmp3lame). No samples or MIDI files.
"""
from pathlib import Path
import subprocess
import wave

import numpy as np
from scipy import signal

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / 'build' / 'sound'
BUILD.mkdir(exist_ok=True, parents=True)
SR = 44100
TAU = np.pi * 2
rng = np.random.default_rng(199003)
rand = rng.uniform
# Thirty-two bars of 6/8. A little extra time at each cadence.
lengths = np.tile([3.00, 2.96, 3.0, 3.05, 2.95, 2.92, 3.00, 3.12], 4)
starts = np.r_[0., lengths.cumsum()]
N = round(starts[-1] * SR)
mix = np.zeros((2, N))
send = np.zeros_like(mix)


def time(beat):
    bar = int(beat // 6)
    return starts[bar % 32] + starts[-1] * (bar // 32) + lengths[bar % 32] * (beat % 6) / 6


def place(x, seconds, pan, room):
    i = round(seconds * SR) % N
    # An actual periodic mix. Ringing strings, pedals and reverb tails survive bar 32.
    for index, level in enumerate(np.sqrt([1-pan, 1+pan])):
        for buf, gain in ((mix, level), (send, room*level)):
            n = min(len(x), N-i)
            buf[index, i:i+n] += x[:n]*gain
            if n < len(x):
                buf[index, :len(x)-n] += x[n:]*gain


def noise(t, lo, hi):
    sos = signal.butter(2, [lo, hi], btype='band', fs=SR, output='sos')
    a = signal.sosfilt(sos, rng.standard_normal(len(t)))
    return a / np.std(a)


def bell(note, beat, dur, level, silk=False):
    # Two coupled piano wires with stretched partials, duplex resonance,
    # felt attack and pedal release. A brighter plucked string answers at right.
    hold = time(beat+dur) - time(beat)
    t = np.arange(round(SR * (hold + (1.3 if silk else 1.95)))) / SR
    f = 440 * 2 ** ((note - 69 + rand(-.018,.018))/12)
    strength = level * rand(.93,1.05)
    x = np.zeros_like(t)
    if silk:
        weights = [.66, .54, .21, .30, .22, .05, .09, .08, .03, .04]
        # Short upwards pressure bend, falling back to pitch.
        phase = TAU*f*(t + .00064*np.tanh(t*19) + .0015*np.maximum(t-.22,0)**.5)
    else:
        weights = [1., .64, .31, .147, .13, .06, .016, .041, .02, .023, .009]
        phase = TAU*f*t
    stiff = (.000076 if silk else .00014) * (1 + (f/745)**2)
    for k, a in enumerate(weights, 1):
        p = phase * k * np.sqrt(1 + stiff*k*k) + rand(-.6,.6)
        damping = (.72 + f/675 + k*.24) * (1.42 if silk else .65)
        partial = np.sin(p) + .68*np.sin(p*1.00145 + .26)
        x += a * partial * np.exp(-t*damping) * (1 + .4*np.exp(-12*t)) / 1.68
    x *= 1 - np.exp(-t*(825 if silk else 215))
    x += (.097 if silk else .052) * noise(t, 400, 3900 if silk else 1750) * np.exp(-37*t) * (1-np.exp(-650*t))
    x *= np.exp(-np.maximum(t-hold, 0) * (8 if silk else 5.5))
    pan = .37 if silk else np.clip((note-63)*.012-.18,-.49,.21)
    place(x*strength, time(beat)+rand(-.012,.012), pan, .63 if silk else .43)


def bow(note, beat, dur, gain, kind='erhu', slide=0):
    """Legato fiddle, small string section or a breathy bamboo flute."""
    length = time(beat+dur) - time(beat)
    t = np.arange(round(SR*(length+.18))) / SR
    flute, pad = kind=='flute', kind=='section'
    f = 440*2**((note-69)/12)
    breath = rand(0, TAU)
    slow = np.sin(t*TAU*.81 + breath)
    vib = np.sin(t*TAU*rand(4.84,5.52) + .47*slow + breath)
    depth = (.085 if pad or flute else .204) * np.minimum(t/.44,1) * (.87+.13*slow)
    curve = np.exp(-(t/min(.104,length*.22))**2)
    drift = .038*slow + vib*depth + (.032 if pad else .012)*np.sin(t*15)
    drift += (.25*slide-.14)*curve - .085*np.maximum(0, t/length-.76)*4
    p = TAU*f/SR*np.cumsum(np.exp2(drift/12))
    if pad:
        weights = [1,.57,.34,.23,.14,.087,.04,.03]
        attack, release, pan = .52, .59, rand(-.58,.58)
    elif flute:
        weights = [1,.17,.11,.039,.027,.017,.009]
        attack, release, pan = .098,.23,.22
    else:
        weights = [.83,.62,.33,.39,.18,.14,.12,.08,.06,.035,.034,.02,.018,.012]
        attack, release, pan = .115,.19,.04
    x = np.zeros_like(t)
    for k, a in enumerate(weights,1):
        arg = p*k + rand(0,TAU)
        color = 1 + (.12 if k>1 else .03)*np.sin(9.4*t + k)
        if pad:
            v = .49*np.sin(arg*.9961) + .55*np.sin(arg*1.0047+1.4) + .44*np.sin(arg)
        else:
            v = np.sin(arg)
        x += v*a*color
    x += (.069 if flute else .023)*noise(t, 780 if flute else 1000, 4400)
    if flute:
        x += .078*noise(t, 3000, 6800)*np.exp(-14*t)
    env = np.sin(np.pi*.5*np.minimum(t/min(attack,length*.42),1))**1.45
    env *= np.sin(np.pi*.5*np.clip((length+.16-t)/min(release+.16,length*.48+.16),0,1))**2
    env *= (.94 + .06*slow + .033*vib) * (1-.23*t/length)
    place(x*env*gain, time(beat)-.052, pan, .81 if pad else .64)


# Bass, open LH fifth/tenth, inner voices. Inversions carry the descending bass.
chords = {
    'Dm9': (38,45,53,60,64), 'C6': (36,43,52,57,62),
    'Bb': (34,41,53,57,62), 'A7': (33,45,52,55,61),
    'Gm9': (31,43,50,58,65), 'F/A': (33,45,53,60,65),
    'Edim': (40,46,55,58,62), 'Dm': (38,45,53,57,62),
    'F': (29,41,52,57,60), 'C/E': (40,48,55,60,64),
    'Dm/C': (36,45,53,57,62), 'Bb6': (34,46,50,55,65),
    'Gm/Bb': (34,43,50,58,65), 'Asus': (33,45,52,55,62),
    'Am': (33,45,52,60,64), 'Dm/F': (41,48,53,57,64)
}
harmony = """
Dm9 C6 Bb A7    Gm9 F/A Edim A7
Dm9 Am Bb F/A   Gm9 Dm/F Bb6 Asus
F C/E Dm Dm/C   Bb F/A Gm9 A7
Dm9 C6 Bb Am    Gm/Bb Dm/F A7 Dm
""".split()
# Relative eighth-note timing, MIDI pitch and sustained length, grouped in breaths.
theme = [
    [(1,69,1.38),(2.5,72,.49),(3,74,2.48),(5.5,77,.46)],
    [(0,76,1.42),(1.5,74,.96),(2.5,72,2.45)],
    [(.5,69,.48),(1,67,1.87),(3,65,1.47),(4.5,62,1.12)],
    [(0,64,3.63),(4.5,61,.46),(5,64,.92)],
    [(0,67,2.38),(2.5,69,.45),(3,72,1.45),(4.5,70,.48),(5,69,.87)],
    [(0,65,2.62),(3,62,1.22),(4.5,60,.98)],
    [(0,62,.96),(1,64,1.36),(2.5,67,.45),(3,70,1.83),(5,69,.95)],
    [(0,67,1.44),(1.5,64,2.23)],
    [(0,62,2.37),(2.5,65,.44),(3,69,2.46),(5.5,72,.46)],
    [(0,76,1.92),(2,74,.95),(3,72,2.48)],
    [(0,69,.96),(1,72,.87),(2,74,1.84),(4,77,1.43)],
    [(0,76,1.43),(1.5,72,2.7)],
    [(.5,69,.46),(1,70,1.96),(3,69,.98),(4,67,1.72)],
    [(0,65,2.88),(3,64,.86),(4,62,1.48)],
    [(0,65,1.43),(1.5,67,.48),(2,69,.87),(3,74,2.3)],
    [(0,76,2.28),(2.5,74,.47),(3,73,1.67)],
    [(0,77,2.45),(2.5,76,.47),(3,72,1.4),(4.5,69,1.45)],
    [(0,67,1.94),(2,69,.87),(3,72,2.29),(5.5,76,.42)],
    [(0,81,2.19),(2.5,79,.42),(3,77,1.9),(5,76,.88)],
    [(0,74,3.7),(4,72,1.43)],
    [(0,70,1.47),(1.5,72,.45),(2,74,.96),(3,77,2.66)],
    [(0,76,.93),(1,72,1.75),(3,69,1.84),(5,65,.89)],
    [(0,67,1.9),(2,69,.9),(3,70,1.38),(4.5,74,1.35)],
    [(0,73,2.34),(2.5,69,.45),(3,67,1.62),(5,64,.8)],
    [(0,65,.94),(1,69,1.41),(2.5,72,.43),(3,74,2.86)],
    [(0,76,1.47),(1.5,74,.9),(2.5,72,2.69)],
    [(.51,69,.46),(1,67,1.86),(3,65,1.46),(4.5,62,.95)],
    [(0,64,3.32),(4.5,65,.47),(5,69,.9)],
    [(0,70,1.87),(2,69,.92),(3,67,2.22)],
    [(0,65,2.1),(2.5,64,.46),(3,62,1.52),(5,60,.8)],
    [(0,61,1.42),(1.5,64,1.29),(3,69,1.33),(4.5,67,.46),(5,64,.8)],
    [(0,62,3.8)]
]


def play_score():
    previous = 0
    for bar, (chord, melody) in enumerate(zip(harmony, theme, strict=True)):
        base = bar * 6
        notes = chords[chord]
        intensity = np.interp(bar, [0,3,7,8,13,16,18,23,26,30,31],
                              [.81,.74,.87,.88,.87,1,1.1,.95,.84,.74,.69])
        print(bar+1, chord, flush=True)
        # Comping changes with the melody. Leave gaps for the street and rain.
        rhythm = [
            [(0,0),(1,1),(2,2),(3,3),(4.5,1)],
            [(0,0),(.94,1),(1.96,3),(3,2),(3.04,4),(5,1)],
            [(0,0),(1.45,1),(1.94,2),(3,3),(4,4),(5,3)],
            [(0,0),(.96,1),(1.45,2),(2,3),(3,4),(4.5,2)]
        ][bar%4]
        if bar in (7,15,27,31):
            rhythm = [(0,0),(.09,1),(.17,2),(.22,3)]
        if bar in (3,15,23,30):
            bell(61, base+3.11, 2.73,.195)
        for pos, voice in rhythm:
            if bar==15 and voice==4: continue
            bell(notes[voice], base+pos, 6.48-pos, (.26,.18,.171,.146,.134)[voice]*intensity)
        if 3 <= bar <= 29:
            for k in (0,2,3):
                bow(notes[k],base+.08*k,6.08,.117*intensity*(1 if k==0 else .69),'section')
        lead = ('keys' if bar<4 or bar>=28 else 'flute' if 12<=bar<16 or 24<=bar<28 else 'erhu')
        for pos,note,duration in melody:
            beat = base + pos
            vol = intensity * (.74 if duration<.7 else 1.02 if pos in (0,3) else .93)
            if lead == 'keys':
                bell(note,beat,duration+1.03,.45*vol)
            else:
                bow(note,beat,duration,(.218 if lead=='flute' else .199)*vol,lead,
                    np.clip(previous-note, -4,4) if previous else 0.)
                if pos in (0,3) and duration>1.8:
                    bell(note-12, beat+.046,duration,.139*vol)
            previous = note
        if bar in (1,3,5,7,9,11,13,15,19,21,23,25,27,29):
            for pos, idx in [(4.07,2),(5,3),(5.54,4)]:
                bell(notes[idx]+12, base+pos,2.,(.126 if idx==2 else .097)*intensity,True)
        if bar in (8,10,18,20,26):
            bell(notes[4]+12,base+1,2.35,.115*intensity,True)
        if 16<=bar<24:
            # A quiet countermelody behind the upper phrase.
            bow([60,64,65,57,62,60,58,57][bar-16],base+.45,5.12,.099,'flute')


def finish():
    # Stereo room: asymmetric wall reflections and a dark diffuse 3 s tail.
    t = np.arange(SR*3)/SR
    for side in range(2):
        ir = noise(t,165,4200)*np.exp(-2.44*t)*(1-np.exp(-t*31))
        ir[:int(.038*SR)] = 0
        ir *= .69/np.linalg.norm(ir)
        for delay, weight in ((.027,.21),(.048,.17),(.087,-.14),(.133,.105),(.226,-.11)):
            ir[round((delay+side*.009)*SR)] += weight
        wet = signal.oaconvolve(send[side]*.76+send[1-side]*.24,ir)
        mix[side] += wet[:N]
        mix[side,:len(ir)-1] += wet[N:]
    sos = signal.butter(2, [36,9000], btype='band',fs=SR,output='sos')
    y = signal.sosfilt(sos,np.pad(mix,((0,0),(SR,0)),mode='wrap'),axis=1)[:,SR:]
    y = np.tanh(y * (.136 / y.std()))
    y *= .86/np.max(np.abs(y))
    wav = BUILD/'Nocturne.wav'
    with wave.open(str(wav),'wb') as output:
        output.setparams((2,2,SR,N,'NONE',''))
        output.writeframes(np.int16(y.T*32767).tobytes())
    for path, codec, quality in [('Godot/assets/nocturne.ogg','libvorbis','6'),
                                  ('Preview/Kowloon-Nocturne.mp3','libmp3lame','1')]:
        subprocess.run(['ffmpeg','-y','-loglevel','error','-i',str(wav),'-metadata',
                        'title=九龍夜雨 · Night Rain in Kowloon','-c:a',codec,'-q:a',quality,
                        str(ROOT/path)],check=True)
    print('Duration', N/SR, 'RMS (dBFS)',20*np.log10(y.std()))


if __name__ == '__main__':
    play_score()
    finish()

