"""Cut a one-minute 1080p60 gameplay reel from full Romdev runs with sound."""
from pathlib import Path
from subprocess import run
import argparse

# Folder, start in seconds, length in seconds. The two city jobs and the
# airlock get longer sequences so a cut never skips the change of controls.
clips = [
    ('city', 2, 2), ('yard', 4.4, 2), ('gallery', 6, 2), ('gallery', 9, 2), ('press', 7, 2),
    ('court', 1.6, 4),
    ('wildwood', 7.35, 2), ('wildwood', 28.9, 2),
    ('circuit', 18, 4),
    ('brine', 21, 2), ('brine', 31, 2),
    ('hydro', 7.7, 2), ('hydro', 28.5, 2),
    ('reef', 12.8, 4),
    ('ironworks', 8, 2), ('ironworks', 26, 2),
    ('moth', 22.75, 4),
    ('sunskip', 1.4, 2), ('sunskip', 17.1, 2),
    ('crystal', 13, 2), ('crystal', 23.9, 2),
    ('starbreaker', 4, 2), ('starbreaker', 20.5, 4), ('starbreaker', 26, 2),
    ('starbreaker', 31, 2),
]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source', type=Path, default=Path('out/gate'))
    parser.add_argument('--output', type=Path, default=Path('dist/showcase.mp4'))
    args = parser.parse_args()
    command = ['ffmpeg', '-v', 'error', '-filter_complex_threads', '2']
    filters = []
    streams = []
    for index, (folder, start, length) in enumerate(clips):
        path = args.source / folder / 'full.mp4'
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
        '-c:v', 'libx264', '-threads', '4', '-crf', '17', '-preset', 'veryfast',
        '-c:a', 'aac', '-b:a', '224k', '-movflags', '+faststart', '-y', str(args.output),
    ], check=True)


if __name__ == '__main__':
    main()
