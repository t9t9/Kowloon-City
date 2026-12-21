"""Original twin turbofan source. Godot applies distance, direction and Doppler."""
from pathlib import Path
import wave

import numpy as np
from scipy.signal import butter, sosfilt

rate = 44100
samples = rate * 9
rng = np.random.default_rng(7331)
t = np.arange(samples) / rate
turn = 2 * np.pi * t


def air(lo, hi):
    noise = rng.normal(size=samples)
    # Warm the bandpass with the end of the same cycle for a seamless loop.
    filt = butter(3, (lo, hi), btype='bandpass', fs=rate, output='sos')
    bed = sosfilt(filt, np.r_[noise[-rate:], noise])[rate:]
    return bed / bed.std()


roar = (.42 * air(33, 86) + .74 * air(65, 190) + .61 * air(136, 496))
roar *= 1 + .086 * air(1, 4) + .03 * air(7, 22)
roar += (.32 * air(480, 1170) + .21 * air(1050, 3600) + .093 * air(2800, 7400)) * (1 + .073 * air(3, 10))
for i, rpm in enumerate((2874, 2899)):
    freq = round(rpm * 9 / 60) / 9
    phase = freq * turn + .036 * np.sin(turn * (3+i)/9 + i) + .017 * np.sin(turn * 7/9)
    fan = sum(a * np.sin(phase*k+rng.uniform(0, 6.28)) for k, a in
              [(1, .144), (2, .142), (3, .088), (5, .073), (7, .039), (12, .03), (21, .039), (22, .047)])
    roar += fan + .142 * air(freq * 20, freq * 23)
    roar += .16 * air(freq * 3.2, freq * 3.6)
roar = np.tanh(.42 * roar)
out = Path(__file__).resolve().parents[1] / 'Godot/assets/airliner.wav'
with wave.open(str(out), 'wb') as f:
    f.setparams((1, 2, rate, samples, 'NONE', ''))
    f.writeframes(np.int16(roar * 30720).tobytes())

