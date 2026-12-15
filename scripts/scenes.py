"""Bake original layered scenery at triple resolution for 1080p output. Run with NumPy and Pillow."""
from pathlib import Path
import math as m
import random
import numpy as np
from PIL import Image, ImageDraw, ImageFilter
from PIL.ImageColor import getrgb

S=3
W,H=800*S,450*S
rng=random.Random(27183)
rand=rng.uniform
pick=rng.choice

def color(c):
    return getrgb('#'+c) if isinstance(c,str) else c

def blend(a,b,k):
    k=max(0,min(1,k))
    return tuple(round(x*(1-k)+y*k) for x,y in zip(color(a),color(b)))

def pos(p):
    return tuple(round(x*S) for x in p)

def sky(stops):
    global canvas,pen
    canvas=Image.new('RGB',(W,H))
    pen=ImageDraw.Draw(canvas)
    for (a,c),(b,d) in zip(stops,stops[1:]):
        for y in range(a*S,b*S):
            pen.line((0,y,W,y),blend(c,d,(y-a*S)/((b-a)*S)))

def disk(x,y,r,c,ry=None):
    h=ry or r
    pen.ellipse(pos((x-r,y-h,x+r,y+h)),color(c))

def poly(points,c):
    pen.polygon([pos(p) for p in points],color(c))

def rect(x,y,w,h,c):
    pen.rectangle(pos((x,y,x+w,y+h)),color(c))

def line(a,b,w,c):
    pen.line((pos(a),pos(b)),color(c),max(1,round(w*S)))

def haze(x,y,rx,ry,c):
    global canvas,pen
    dy,dx=np.ogrid[:H,:W]
    falloff=np.exp(-((dx/S-x)/rx)**2-((dy/S-y)/ry)**2)
    pixels=np.asarray(canvas)+falloff[:,:,None]*np.array(color(c))
    canvas=Image.fromarray(np.clip(pixels,0,255).astype(np.uint8))
    pen=ImageDraw.Draw(canvas)

def mountains(y,amp,col,phase,step=2):
    edge=[]
    for x in range(-5,810,step):
        h=sum(m.sin(x*.009*2**j+phase*j+phase)*amp*.51**j for j in range(6))
        edge.append((x,y+h+rand(-2,2)))
    poly([(0,470)]+edge+[(810,470)],col)
    return edge

def blur(r):
    global canvas,pen
    canvas=canvas.filter(ImageFilter.GaussianBlur(r*S))
    pen=ImageDraw.Draw(canvas)

def save(name):
    pix=np.array(canvas).astype(float)
    grain=np.random.default_rng(74).normal(0,1.7,(H,W,1))
    out=Image.fromarray(np.clip(pix+grain,0,255).astype(np.uint8)).resize((1920,1080),Image.Resampling.LANCZOS)
    out.save(Path('games')/name/'scene.jpg',quality=93,subsampling=0)

def branch(x,y,angle,length,depth,wood,leaves,coral=False):
    angle+=rand(-.21,.21)
    ex=x+m.cos(angle)*length
    ey=y+m.sin(angle)*length
    w=max(.65,length*(.115 if coral else .14))
    line((x,y),(ex,ey),w,wood)
    if depth>0:
        for sign in (-1,1):
            branch(ex,ey,angle+sign*rand(.18,.73),length*rand(.57,.85),depth-1,wood,leaves,coral)
        if depth>3:
            branch(ex,ey,angle+rand(-.4,.4),length*.76,depth-1,wood,leaves,coral)
    else:
        if coral:
            disk(ex,ey,rand(.6,1.6),pick(leaves))
        else:
            for j in range(9):
                a,b=ex+rand(-10,10),ey+rand(-6,6)
                poly([(a-3,b),(a,b-1.5),(a+4,b-3),(a,b+1)],pick(leaves))

def garden():
    sky([(0,'100e32'),(140,'334e7e'),(262,'f5a881'),(340,'245877'),(450,'080e24')])
    for i in range(600):
        disk(rand(0,800),rand(0,202),rand(.22,.85),pick(['82b5e4','e4f2ec','91c4ec']))
    haze(129,127,126,128,'72485d')
    disk(129,127,54,'ffeac2')
    for i in range(40):
        x,y=rand(-40,800),rand(120,220)
        disk(x,y,rand(9,100),'bb88a0',rand(.4,1.4))
    for i,c in enumerate(['856a94','515282','293e66','182f53']):
        edge=mountains(183+i*30,41,c,i*3.13+1)
        if i>=2:
            for x,y in edge:
                ht=rand(3,21)
                poly([(x-4,y+4),(x,y-ht),(x+4,y+4)],c)
    for y in range(268,450):
        k=(y-268)/182
        rect(0,y,800,1,blend('6e80a0','081632',k**.41))
        for j in range(6):
            x=rand(0,800)
            rect(x,y,rand(2,25),.5,blend('617798','0c243f',k**.3))
        rect(rand(85,154),y,rand(2,48),.4,blend('ffce8c','142645',k**.46))
    haze(671,250,134,66,'573460')
    blur(.55)
    for s in [1,-1]:
        origin=0 if s==1 else 800
        branch(origin-s*43,332,-1.25 if s==1 else -1.91,106,6,'10152e',['153e47','0d2a3e','1d4553','101a33'])
        for j in range(17):
            x=origin+s*rand(-10,184)
            branch(x,446,-1.57,rand(12,42),4,'091c2d',['123139','115057','11726a','317466','1e5760'])
        for j in range(28):
            x=origin+s*rand(0,230)
            y=rand(378,450)
            disk(x,y,rand(7,30),'0b1d30',rand(6,17))
            for k in range(6):
                a=x+rand(-12,12)
                b=y-rand(5,17)
                line((a,y),(a,b),1,'286362')
                disk(a,b,rand(1,3),pick(['ffaea8','f9877a','ffe495','a9658a']))
        for j in range(4):
            x=origin+s*(37+j*53)
            y=[133,75,183,105][j]+(28 if s<0 else 0)
            line((x,0),(x,y),.8,'1c2136')
            haze(x,y,22,29,'6c2810')
            disk(x,y,7,'f29245',11)
            disk(x,y,4,'ffdd85',9)
            rect(x-5,y-11,10,3,'3d2432')
            rect(x-5,y+9,10,3,'3d2432')
            line((x,y+10),(x,y+18),1,'f9a044')
    save('moth')

def sea():
    sky([(0,'37d6ce'),(80,'08738e'),(210,'073462'),(340,'0b2049'),(450,'140d2d')])
    haze(368,35,245,125,'329894')
    for i in range(142):
        x=rand(-50,900)
        disk(x,rand(0,48),rand(4,65),'5cddd1',rand(.55,2.4))
    for i in range(4):
        c=['145079','0c3c62','0d2d53','111939'][i]
        for j in range(42):
            x=rand(0,800)
            h=80+i*41+158*m.sin(x*.004)**2+rand(-30,100)
            size=rand(15,83)
            poly([(x-size,460),(x-size*.55,h+12),(x,h),(x+size*.55,h+7),(x+size,460)],c)
            for a in [-1,0,1]:
                branch(x+size*a*.37,h+15,-1.57,rand(7,21),3,c,[c],True)
        blur(1.6-i*.27)
    for i in range(92):
        x=rand(0,800)
        y=440-99*abs(m.cos(x*.007))**4+rand(-10,55)
        for j in range(4):
            c=pick(['14868a','166677','3a5187','114864'])
            length=rand(18,67)
            axis=rand(-2.7,-.5)
            poly([(x-6,y),(x+m.cos(axis)*length,y+m.sin(axis)*length),(x+6,y)],c)
        disk(x,y,rand(12,38),'100f31',26)
        if i%2:
            branch(x,y,-1.57,rand(9,27),4,pick(['b44773','693d7b','0d7289']),['fe9986','e86e9e','71ece2'],True)
    for i in range(460):
        x,y=rand(0,800),rand(40,450)
        disk(x,y,rand(.15,.82),pick(['5ad9e5','1e807e','3a8493']))
    save('brine')

def city():
    sky([(0,'080729'),(100,'241952'),(238,'c53f76'),(330,'47245b'),(450,'06081f')])
    haze(420,187,268,124,'5a1c43')
    for i in range(590):
        disk(rand(0,800),rand(0,240),rand(.12,.82),pick(['8d739a','cbbeef','fff1da']))
    for y in range(-105,106):
        if y> -5 and y%10<1+y*.052:continue
        w=m.sqrt(105**2-y*y)
        rect(413-w,182+y,w*2,1,blend('ffe986','fc427d',(y+105)/210))
    for i,c in enumerate(['6e3675','44255d','221b49']):
        mountains(237+i*26,31,c,i*1.39+9)
    for layer in range(3):
        for i in range(85):
            x=rand(-30,800)
            y=rand(160,240)+layer*44+53*m.sin((x/800)*m.pi)
            w=rand(7,32)
            c=['40235d','201445','100e33'][layer]
            rect(x,y,w,390-y,c)
            rect(x,y,2,390-y,blend(c,'fc6694',.25))
            rect(x+2,y-7,w*.5,8,c)
            if i%3==1:
                rect(x+4,y-27,1,26,c)
                disk(x+4,y-28,1.4,'ff637c')
            for a in range(5,int(w-1),5):
                for b in range(3,int(378-y),6):
                    if rand(0,1)<.52:continue
                    rect(x+a,y+b,2,2,pick(['4c3977','945092','7167b4','bd6392']))
    for x in [101,641]:
        rect(x+7,158,19,227,'101033')
        rect(x+1,188,32,197,'151337')
        rect(x+5,188,2,180,'ef4c91')
        rect(x+26,188,1,180,'52b3df')
        line((x+17,117),(x+17,166),1,'652b68')
        disk(x+17,116,2,'ff7ca8')
        for j in range(3):rect(x-2,189+j*6,37,2,'ff6b95')
    save('court')

def machinery():
    sky([(0,'141738'),(225,'321555'),(450,'090d26')])
    for row in range(6):
        for col in range(10):
            x,y=col*80,row*80
            rect(x,y,76,76,'101025')
            rect(x+2,y+2,72,72,'2a2145')
            for i in range(9):
                rect(x+11,y+8+i*7,41,5,'151332')
                rect(x+11,y+8+i*7,41,1,'3a3760')
            for j in range(4):disk(x+6+j%2*62,y+6+j//2*62,1,'8781a4')
            for j in range(6):rect(x+58,y+14+j*8,8,4,pick(['473469','9052b7','d45285']))
    for i in range(34):
        x,y=rng.randrange(800),rng.randrange(450)
        c=pick(['241b39','391958','1c1640'])
        for k in range(3):
            nx,ny=(x+rand(-160,160),y) if k%2 else (x,y+rand(-140,140))
            line((x,y),(nx,ny),8,'110b26')
            line((x,y),(nx,ny),6,c)
            line((x,y),(nx,ny),1,'885487')
            disk(nx,ny,5,c)
            x,y=nx,ny
    save('circuit')

if __name__=='__main__':
    garden()
    sea()
    city()
    machinery()
