"""Render a synchronized 30 Hz walk. Streamline needs a normal presentation clock."""
from pathlib import Path
import subprocess
import json
import os
import tempfile
import re
import sys

root = Path(__file__).resolve().parents[1]
demo = '--demo' in sys.argv
laundry = '--laundry' in sys.argv
shops = '--shops' in sys.argv
windows = shops or '--windows' in sys.argv
landscape = '--landscape' in sys.argv
soundscape = '--soundscape' in sys.argv
out = root / 'build' / ('film' if demo else 'linen' if laundry else 'rooms' if windows else 'sound' if soundscape else 'land' if landscape else 'quality')
out.mkdir(parents=True, exist_ok=True)
frames = Path(tempfile.mkdtemp(prefix='reel-', dir=os.environ.get('KOWLOON_FRAME_DIR', out)))
audio = frames / 'mix.avi'
movie = out / ('Kowloon-Demo.mp4' if demo else 'Kowloon-Laundry.mp4' if laundry else 'Kowloon-Shops.mp4' if shops else 'Kowloon-Windows.mp4' if windows else 'Kowloon-Soundscape.mp4' if soundscape else 'Kowloon-Exterior.mp4' if landscape else 'Kowloon-Walk.mp4')


def play(stem, resolution, name, options, user_args):
    exe = Path(os.environ.get('KOWLOON_WINDOWS', root / 'Windows')).resolve() / (stem + '.exe')
    if demo:
        user_args = ['--demo', *user_args]
    elif laundry:
        user_args = ['--laundry', *user_args]
    elif windows:
        user_args = ['--shops' if shops else '--windows', *user_args]
    elif soundscape:
        user_args = ['--soundscape', *user_args]
    elif landscape:
        user_args = ['--landscape', *user_args]
    log = out / (name + '.log')
    subprocess.run([str(exe), '--resolution', resolution, '--borderless', '--disable-vsync',
                    '--quit-after', '4800' if demo else '900', '--log-file', str(log), *options, '--',
                    '--reel', *user_args], cwd=exe.parent, check=True, timeout=720 if demo else 400)
    report = log.read_text('utf8', errors='replace')
    if 'REEL complete' not in report or 'ERROR:' in report:
        raise RuntimeError(report[-1600:])
    print(name, 'complete', flush=True)
    return report


# The same path, steps and indoor/outdoor volumes drive both passes.
print('Working directory', frames, flush=True)
play('Kowloon-City', '640x360', 'audio', ['--fixed-fps', '30', '--write-movie', str(audio)], [])
video = play('Kowloon-RTX', '1920x1080' if demo else '2560x1440', 'video', ['--max-fps', '30', '--audio-driver', 'Dummy'],
     ['--frames', str(frames), '--ultra'])
images = sorted(frames.glob('*.jpg'))
count = int(re.search(r'DEMO frames (\d+)',video)[1]) if demo else 697
fade = count / 30 - .75 if demo else 22.48
# Short black fades separate the demo shots. Check the lit intervals as well.
if abs(len(images) - count) > 1 or any(f.stat().st_size < (8000 if demo else 100000) for f in images) or (demo and sum(f.stat().st_size < 100000 for f in images) > count*.12):
    raise RuntimeError('Missing or blank frames in ' + str(frames))
subprocess.run(['ffmpeg', '-hide_banner', '-loglevel', 'error', '-y', '-framerate', '30',
                '-i', str(frames / '%04d.jpg'), '-i', str(audio),
                '-map', '0:v:0', '-map', '1:a:0',
                '-vf', f'crop=trunc(min(iw/16\\,ih/9)/2)*32:trunc(min(iw/16\\,ih/9)/2)*18,scale=1920:1080:flags=lanczos,fade=t=in:st=0:d=0.52,fade=t=out:st={fade}:d=0.58,format=yuv420p',
                '-c:v', 'libx264', '-crf', '17', '-preset', 'fast',
                '-c:a', 'aac', '-b:a', '192k',
                '-af', f'volume=4dB,afade=t=in:st=0:d=0.54,afade=t=out:st={fade}:d=0.58',
                '-movflags', '+faststart', str(movie)], check=True)
report = subprocess.check_output(['ffprobe', '-v', 'error', '-show_entries',
    'stream=codec_name,width,height,duration,nb_frames', '-of', 'json', str(movie)])
streams = json.loads(report)['streams']
assert (streams[0]['width'], streams[0]['height']) == (1920,1080)
assert streams[1]['codec_name'] == 'aac'
print(movie, streams)
