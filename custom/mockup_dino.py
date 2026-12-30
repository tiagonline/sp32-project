from PIL import Image, ImageDraw, ImageFont
import math, os
S=466; G=116; CELL=S/G
OUT=os.path.dirname(os.path.abspath(__file__))

def C(hex): return tuple(int(hex[i:i+2],16) for i in (0,2,4))
def q(v): return round(v)

class Px:
    def __init__(self): self.im=Image.new('RGB',(G,G)); self.d=ImageDraw.Draw(self.im)
    def rect(self,x,y,w,h,c): self.d.rectangle([x,y,x+w-1,y+h-1],fill=c)
    def ell(self,x,y,w,h,c): self.d.ellipse([x,y,x+w-1,y+h-1],fill=c)
    def poly(self,pts,c): self.d.polygon(pts,fill=c)
    def line(self,pts,c,w=1): self.d.line(pts,fill=c,width=w)

def scene(p, sky, far, near, ground):
    for y in range(G):
        t=y/G
        c=tuple(int(sky[i]*(1-t)+C('DFF3FF')[i]*t) for i in range(3)) if y<70 else ground
        p.rect(0,y,G,1,c)
    p.ell(88,8,18,18,C('FFD94D')); p.ell(91,11,12,12,C('FFE98A'))
    for x,y,w in [(8,14,24),(42,9,20),(70,20,18)]:
        p.ell(x,y,w,9,C('FFFFFF')); p.ell(x+6,y-4,w-10,9,C('FFFFFF'))
    p.poly([(0,66),(22,42),(44,66)],far); p.poly([(30,66),(58,36),(86,66)],far); p.poly([(72,66),(98,44),(116,66)],far)
    p.poly([(0,78),(28,56),(58,78)],near); p.poly([(48,78),(82,52),(116,78)],near)
    p.rect(0,76,G,40,ground)
    for x in range(2,G,7):
        h=3+(x*7)%5; p.line([(x,108),(x-1,108-h)],C('2E7D32'))
        if x%21==2: p.ell(x,100,3,3,C('FF8AAD'))
    # palmeiras / samambaias
    for x in (10,104):
        p.rect(x,72,3,28,C('7A4A2B'))
        for a in (-2,-1,0,1,2): p.line([(x+1,72),(x+1+a*6,64+abs(a)*2)],C('2F9E44'),2)

def dino(p, body, dark, belly, spike, style):
    # rabo
    p.poly([(72,88),(104,96),(76,102)],dark)
    p.poly([(72,86),(98,94),(74,99)],body)
    # pernas / pezao
    p.ell(36,94,24,12,dark); p.ell(58,94,24,12,dark)
    for x in (40,48,62,70): p.poly([(x,104),(x+3,104),(x+1,108)],C('FFF3D6'))
    # corpo redondo
    p.ell(34,58,50,48,body)
    p.ell(45,68,29,35,belly)
    for y in (76,84,92): p.line([(49,y),(69,y)],C('E8C98F'))
    # bracinhos curtinhos
    p.line([(39,76),(29,84)],dark,5); p.line([(79,76),(89,84)],dark,5)
    p.line([(39,75),(30,83)],body,3); p.line([(79,75),(88,83)],body,3)
    for x,y in [(28,85),(31,86),(90,85),(87,86)]: p.ell(x,y,3,3,C('FFF3D6'))
    # cabecao
    p.ell(28,18,62,50,body)
    # focinho
    p.ell(42,43,42,24,body)
    p.ell(47,50,34,15,belly)
    # espinhos / crista
    if style==0:
        for x,y in [(42,16),(55,12),(68,16)]: p.poly([(x,y+8),(x+5,y-2),(x+10,y+8)],spike)
    elif style==1:
        for x in range(38,82,9): p.poly([(x,22),(x+4,12),(x+8,22)],spike)
    elif style==2:
        p.ell(50,10,20,12,spike); p.ell(58,7,10,10,spike)
    else:
        for x,y in [(36,24),(46,15),(60,12),(74,18)]: p.ell(x,y,9,9,spike)
    # manchas
    if style in (1,3):
        for x,y,w in [(34,32,8),(76,30,7),(38,62,7),(74,64,6)]: p.ell(x,y,w,5,dark)
    # olhos
    for cx in (46,72):
        p.ell(cx-6,29,13,15,C('FFFFFF'))
        p.ell(cx-3,33,7,9,C('20151A'))
        p.ell(cx-2,34,3,3,C('FFFFFF'))
    # sobrancelha simpatica
    p.line([(40,27),(50,25)],dark,2); p.line([(68,25),(78,27)],dark,2)
    # narinas e boca
    p.ell(63,49,4,3,dark); p.ell(73,49,4,3,dark)
    p.line([(50,60),(62,64),(78,60)],dark,2)
    # dentinhos
    teeth=[53,61,69] if style!=2 else [57,68]
    for x in teeth: p.poly([(x,62),(x+5,62),(x+2,68)],C('FFFFFF'))
    if style==3: p.poly([(64,66),(69,66),(66,61)],C('FFFFFF'))
    # bochecha
    p.ell(34,50,9,6,C('FF9E9E')); p.ell(80,50,9,6,C('FF9E9E'))

variants=[
 ('1-verde-classico', C('69B84A'),C('3E7D32'),C('FFF0C2'),C('F2C94C'),0,C('8ED8FF'),C('7FB069'),C('4C956C'),C('8AC926')),
 ('2-verde-jurassico', C('3FA46A'),C('256B4A'),C('EAF7C8'),C('FFD166'),1,C('7FD1F0'),C('588157'),C('386641'),C('6A994E')),
 ('3-laranja-fofo', C('F2994A'),C('C96F2E'),C('FFF1D6'),C('EB5757'),2,C('A8E6FF'),C('B7B327'),C('7F9C3A'),C('A7C957')),
 ('4-azul-bracinho', C('56CCF2'),C('2D7FA8'),C('E8FBFF'),C('BB6BD9'),3,C('BDE0FE'),C('7FB069'),C('4C956C'),C('90BE6D')),
]
imgs=[]
for name,body,dark,belly,spike,style,sky,far,near,ground in variants:
    p=Px(); scene(p,sky,far,near,ground); dino(p,body,dark,belly,spike,style)
    im=p.im.resize((S,S),Image.NEAREST)
    mask=Image.new('L',(S,S),0); ImageDraw.Draw(mask).ellipse([0,0,S-1,S-1],fill=255)
    out=Image.new('RGB',(S,S),(0,0,0)); out.paste(im,(0,0),mask)
    path=os.path.join(OUT,f'mockup-dino-{name}-redonda.png'); out.save(path); imgs.append(out); print(path)
sheet=Image.new('RGB',(S*2,S*2),(18,18,18))
for i,im in enumerate(imgs): sheet.paste(im,((i%2)*S,(i//2)*S))
sheet.save(os.path.join(OUT,'mockup-dino-grade.png'))
print(os.path.join(OUT,'mockup-dino-grade.png'))
