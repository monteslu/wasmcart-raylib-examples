"""Cut a one-minute 1080p60 gameplay reel from full Romdev runs with sound."""
from pathlib import Path
from subprocess import run
import argparse

# Recording folder, start in seconds, duration in seconds.
clips = [
    ('glass', 1.55, 3), ('skyjack', 1.83, 3), ('gallery', 8.75, 3),
    ('court', 1.6, 5),
    ('wildwood', 6.433, 3), ('bloom', 15.8, 3),
    ('circuit', 18, 5),
    ('brine', 21, 2), ('brine', 31, 3),
    ('hydro', 1.817, 3),
    ('reef', 12.8, 5),
    ('crane', 7.066, 3),
    ('moth', 22.75, 5),
    ('sunskip', 1.4, 2), ('sunskip', 17.1, 3),
    ('crystal', 23.5, 3),
    ('starbreaker', 2.067, 3), ('starbreaker', 23.5, 3),
]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source', type=Path, default=Path('out/gate'))
    parser.add_argument('--output', type=Path, default=Path('dist/showcase.mp4'))
    parser.add_argument('--highlights', type=Path, help='Optional directory of pre-cut 3-second Romdev clips')
    args = parser.parse_args()
    command = ['ffmpeg', '-v', 'error', '-filter_complex_threads', '2']
    filters = []
    streams = []
    for index, (folder, start, length) in enumerate(clips):
        path = args.source / folder / 'full.mp4'
        if args.highlights and length == 3:
            name = 'flight' if folder == 'starbreaker' and start < 3 else folder
            clip = args.highlights / name / 'clip.mp4'
            if clip.is_file():
                path, start = clip, 0
        if not path.is_file():
            parser.error(f'Missing recording {path}')
        command.extend(['-threads', '2', '-ss', str(start), '-t', str(length), '-i', str(path)])
        filters.extend([
            f'[{index}:v]trim=end_frame={60*length},setpts=PTS-STARTPTS[v{index}]',
            f'[{index}:a]atrim=duration={length},asetpts=PTS-STARTPTS,'
            f'afade=t=in:d=0.018,afade=t=out:st={length-.05}:d=0.05[a{index}]',
        ])
        streams.append(f'[v{index}][a{index}]')
    filters.append(''.join(streams) + f'concat=n={len(clips)}:v=1:a=1[v][a]')
    args.output.parent.mkdir(parents=True, exist_ok=True)
    run(command + [
        '-filter_complex', ';'.join(filters), '-map', '[v]', '-map', '[a]',
        '-c:v', 'libx264', '-threads', '4', '-crf', '19', '-preset', 'veryfast',
        '-c:a', 'aac', '-b:a', '224k', '-movflags', '+faststart', '-y', str(args.output),
    ], check=True)


if __name__ == '__main__':
    main()
