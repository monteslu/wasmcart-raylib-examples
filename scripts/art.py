"""Draw the launcher collection and package the unedited GLES captures."""
from PIL import Image, ImageDraw, ImageFont, ImageColor
from pathlib import Path
import json
import math

catalog = {
    'brine': ('BRINE & BRASS', 'Reef salvage', '0fa8b2', 'ffd055', 'Below the buoy|Pearl run|Jellyfish crossing'),
    'sunskip': ('SUNSKIP', 'Sky slalom', 'f18152', 'fff1bc', 'Approach|Through the ring|Island chain'),
    'moth': ('MOTHLIGHT', 'Lantern puzzle', '147c71', 'ffcf5a', 'Golden root|Branch rotation|Twilight garden'),
    'court': ('COMET COURT', 'Orbital volleyball', '923579', '67f6db', 'First serve|Fresh point|Comet return'),
    'road': ('WHAT THE ROAD BRINGS', 'Dream-Land circuit', '972a76', 'ff9fc4', 'Starting grid|First lap|Leaving town'),
    'rink': ('RINK SLIDER', 'Ice strategy', '545979', 'ffcf21', 'Select a tile|Slide across the ice|Next move'),
    'rainbow': ('RAINBOW BULLET', 'Neon arcade', '443ba3', 'fe577d', 'First wave|Starlight|Crossfire'),
    'keyout': ('KEYOUT', 'Keyboard breaker', '185ba8', '49edff', 'Letter pair|New paddle|Next life'),
    'reef': ('REEF RAIDERS','Salvage scramble','007694','6afbe4','Pearl rush|Return to base|Dock defense'),
    'circuit': ('CIRCUIT PANIC','Grid survival','40308c','71ffe9','Electric rails|Dodge the surge|Lockdown'),
}
ink = '#11152e'
white = '#fff6de'
red = '#fc5276'
teal = '#4af0d6'


def lettering(draw, center, label, size, color, width):
    while True:
        font = ImageFont.truetype('ports/rink/assets/fonts/russo_one_regular.ttf', size)
        if font.getlength(label) <= width:
            break
        size -= 1
    draw.text(center, label, color, font, anchor='mm')


def painting(w, h, shade):
    im = Image.new('RGB', (w, h))
    d = ImageDraw.Draw(im)
    for i in range(h):
        u = math.sin(i/h*math.pi)**1.5
        rgb = tuple(round(a*(1-u)+b*u) for a,b in zip(ImageColor.getrgb(ink), ImageColor.getrgb(shade)))
        d.line((0,i,w,i), rgb)
    for i in range(92):
        x,y = i*371%w,(i*i*199+300)%h
        d.ellipse((x,y,x+i%5,y+i%5),white)
    return im


def symbol(name, accent):
    im = Image.new('RGBA',(512,512))
    d = ImageDraw.Draw(im)
    def disk(x,y,r,c):
        d.ellipse((x-r,y-r,x+r,y+r),c)
    def rect(x,y,w,h,c,r=10):
        d.rounded_rectangle((x,y,x+w,y+h),r,c)
    def poly(c,*points):
        d.polygon(points,c)
    disk(256,256,181,ink)
    d.arc((88,88,424,424),-85,236,accent,4)
    if name == 'brine':
        rect(218,158,40,95,white)
        disk(238,154,19,red)
        poly(red, (83,203),(186,264),(83,324))
        rect(120,190,290,152,accent,76)
        disk(325,264,62,ink)
        disk(325,264,46,teal)
        disk(340,247,14,white)
        rect(163,218,75,14,white)
        for i in range(3):
            disk(370+26*i,184-i*36,7+3*i,white)
    if name == 'court':
        for i in range(18):
            disk(108+12*i,380-i*12,10+i*3,red if i<12 else accent)
        disk(322,162,54,white)
        rect(220,302,150,78,accent,38)
        rect(248,319,94,42,ink,18)
        for x in (267,304):
            rect(x,328,12,22,white)
    if name == 'sunskip':
        d.ellipse((130,106,382,358),outline='#ff693d',width=27)
        poly(white,(36,361),(256,202),(475,361),(256,314))
        poly('#f95847',(256,212),(291,310),(256,388),(221,310))
    if name == 'moth':
        for j in [-1,1]:
            for y,r in [(207,76),(307,47)]:
                disk(256+j*r,y,r,accent)
                disk(256+j*r,y,r-24,'#f58a48')
                disk(256+j*r,y,r-35,ink)
                disk(256+j*r,y,12,white)
            d.line((256,205,256+j*40,119),white,7)
        rect(239,166,34,197,white,17)
    if name == 'road':
        disk(256,202,85,accent)
        poly('#6b548e',(43,384),(233,229),(279,229),(464,384))
        rect(142,277,228,82,red)
        poly(red,(166,280),(206,224),(306,224),(346,280))
        poly(ink,(185,275),(209,234),(303,234),(327,275))
        for x in [145,322]:
            rect(x,339,45,36,ink)
            rect(x+5,294,37,21,white)
        rect(213,323,86,16,ink)
    if name == 'rink':
        for i in range(3):
            for j in range(3):
                rect(134+i*84,134+j*84,76,76,accent if i==j else white)
        disk(256,253,45,ink)
        disk(256,243,37,red)
        disk(246,227,9,white)
    if name == 'rainbow':
        for i,c in enumerate([red,'#ffaa52','#fff952',teal,'#40a9ff']):
            y=111+39*i
            d.line([(134,y+102),(256,y),(378,y+102)],c,17)
        disk(256,373,17,white)
    if name == 'keyout':
        for i in range(3):
            for j in range(2):
                rect(139+i*81,155+j*43,71,34,accent if j else white)
        d.line((119,350,355,288),accent,17)
        disk(238,289,20,white)
        for x,y in [(119,350),(355,288)]:
            rect(x-23,y-23,46,46,'#ffb640')
        disk(301,133,30,white)
    if name == 'reef':
        for x,y,c in [(153,170,red),(246,124,white),(359,155,accent)]:
            disk(x,y,26,c)
            disk(x-8,y-9,8,white)
        rect(114,217,283,147,'#ed7747',29)
        for x in (152,331):
            rect(x,217,28,147,'#ffcd62')
        rect(114,275,283,15,ink)
        disk(256,283,43,accent)
        disk(256,283,24,white)
    if name == 'circuit':
        for i in range(2):
            for j in range(7):
                x=75+j*60
                d.line((x,152+i*211,x+30,182+i*211,x+60,152+i*211),red,10)
        d.regular_polygon((256,256,110),6,fill=accent)
        d.regular_polygon((256,256,91),6,fill=ink)
        poly(white,(277,182),(199,266),(248,266),(231,338),(318,242),(268,242))
    return im


# Portraits, square icons and backgrounds are captured directly from the games.
def package_3d():
    from shutil import copyfile
    gallery = {
        'hydro': ('HYDRO RUSH', '3bf6ff', 825, 1780, 'Gate sprint|Waterfall pass|Sunset finish'),
        'neon': ('NEON PURSUIT', 'ff5293', 490, 895, 'Midtown|Skybridge|Nitro pursuit'),
        'wildwood': ('WILDWOOD', 'ffee85', 1900, 2510, 'Sunbud trail|Autumn leap|The keepers'),
        'crystal': ('CRYSTAL DEPTHS', '75fff5', 220, 805, 'First spire|Sentries|Last deposit'),
        'starbreaker': ('STARBREAKER', 'ff9564', 190, 960, 'Orbital patrol|Interceptors|The flagship'),
        'ironworks': ('IRONWORKS', 'ffb633', 338, 754, 'Foundry|Chain reaction|Final furnace'),
    }
    for name, (title, accent, second, third, labels) in gallery.items():
        src = Path('out/gate') / name
        dest = Path('art') / name
        dest.mkdir(parents=True, exist_ok=True)
        spec = {key: key+'.png' for key in ('icon', 'cover', 'background', 'title', 'logo')}
        for key in ('icon', 'cover', 'background', 'title'):
            copyfile(src / spec[key], dest / spec[key])
        spec['screenshots'] = []
        for i, (frame, caption) in enumerate(zip(('action', f'tick-{second}', f'tick-{third}'),
                                                 labels.split('|')), 1):
            filename = f'screenshot-{i}.png'
            copyfile(src / (frame+'.png'), dest / filename)
            spec['screenshots'].append(dict(path=filename, label=caption))
        logo = Image.new('RGBA', (1280, 240))
        draw = ImageDraw.Draw(logo)
        for offset, color in ((10, '#081426'), (5, '#'+accent), (0, '#ffffff')):
            lettering(draw, (640-offset//2, 115+offset), title, 188, color, 1250)
        logo.save(dest / spec['logo'])
        (dest / 'art.json').write_text(json.dumps(spec, indent=2)+'\n')


if __name__ == '__main__':
    import sys
    if sys.argv[1:] == ['--3d']:
        package_3d()
        sys.exit(0)


for name,(title,genre,shade,accent,labels) in catalog.items():
    if name in ('road','keyout','rainbow','rink'):
        continue
    shade,accent='#'+shade,'#'+accent
    dest=Path('art')/name
    dest.mkdir(exist_ok=True,parents=True)
    spec={k:k+'.png' for k in ('icon','logo','title')}
    spec['background']='background.jpg'
    spec['cover']='cover.jpg'
    spec['screenshots']=[]
    alternate={'sunskip':'race','court':'doubles'}.get(name)
    if alternate:
        labels+='|'+{'race':'Four gliders|Checkpoints|The chase','doubles':'Team serve|In the air|Return volley'}[alternate]
    for i in range(7 if alternate else 4):
        capture=alternate if i>3 else name
        shot,=Path('.work',capture+'-shots').glob(str(i-3 if i>3 else i)+'-1920-1080.rgba')
        w,h=map(int,shot.stem.split('-')[1:])
        frame=Image.frombytes('RGBA',(w,h),shot.read_bytes()).transpose(Image.Transpose.FLIP_TOP_BOTTOM)
        file=f'screenshot-{i}.png' if i else 'title.png'
        frame.convert('RGB').save(dest/file)
        if i:
            spec['screenshots'].append(dict(path=file,label=labels.split('|')[i-1]))
    (dest/'art.json').write_text(json.dumps(spec,indent=2)+'\n')
    # The illustrated covers are standalone source assets, separate from the generated icons.
    with Image.open(dest/'cover.jpg') as cover:
        assert cover.width >= 600 and cover.width*3 == cover.height*2
    glyph=symbol(name,accent)
    for key,w,h,x,y,s in [('icon',512,512,0,0,512),
                         ('background',1920,1080,990,91,900)]:
        art=painting(w,h,shade)
        badge=glyph.resize((s,s),Image.Resampling.LANCZOS)
        art.paste(badge,(x,y),badge)
        art.save(dest/spec[key],quality=93)
    logo=Image.new('RGBA',(1280,240))
    lettering(ImageDraw.Draw(logo),(640,120),title,188,white,1260)
    logo.save(dest/spec['logo'])
